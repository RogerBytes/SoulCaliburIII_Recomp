#pragma once

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <memory>
#include <mutex>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

namespace sc3::meshes
{
    // The threads that make the jobs' vertices. A job not taken yet when the game's thread needs it is made there.
    // The game's thread hands parts over a few at a time, when the lock is free,
    // and wakes a worker only when they all sleep (a worker that takes parts and leaves some wakes the next). The rare
    // wait for a part a worker is making (meshes::frameStart) spins.
    template <class PartJob, class Thread = std::thread>
    class MeshWorkers
    {
        using Job = std::shared_ptr<PartJob>;

    public:
        MeshWorkers() = default;
        static std::unique_ptr<MeshWorkers> start(unsigned count)
        {
            if (!count)
                return {};
            auto pool = std::make_unique<MeshWorkers>();
            try
            {
                for (unsigned i = 0; i < count; ++i)
                    pool->m_threads.emplace_back([self = pool.get()] { self->run(); });
            }
            catch (const std::system_error &)
            {
                return {};
            }
            return pool;
        }
        MeshWorkers(const MeshWorkers &) = delete;
        MeshWorkers &operator=(const MeshWorkers &) = delete;
        ~MeshWorkers()
        {
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                m_stopping = true;
            }
            m_work.notify_all();
            for (Thread &thread : m_threads)
                thread.join();
        }
        size_t count() const { return m_threads.size(); }

        void submit(Job job)
        {
            m_held.push_back(std::move(job));
            if (m_held.size() < kHandOver)
                return;
            std::unique_lock<std::mutex> lock(m_mutex, std::try_to_lock);
            if (!lock)
                return;
            for (Job &job : m_held)
                m_queue.push_back(std::move(job));
            m_held.clear();
            const bool allAsleep = m_sleeping == m_threads.size();
            lock.unlock();
            if (allAsleep)
                m_work.notify_one();
        }

        size_t helpRemaining(const std::deque<Job> &jobs)
        {
            size_t made = 0;
            for (auto job = jobs.rbegin(); job != jobs.rend(); ++job)
                made += help(**job) ? 1u : 0u;

            // All jobs are claimed. A delayed worker must not retain completed frames in its queue.
            m_held.clear();
            std::lock_guard<std::mutex> lock(m_mutex);
            m_queue.clear();
            return made;
        }

        static bool wait(const PartJob &job)
        {
            if (job.computed.load(std::memory_order_acquire))
                return false;
            while (!job.computed.load(std::memory_order_acquire))
                std::this_thread::yield();
            return true;
        }

    private:
        // The job's vertices made here if no worker has taken it (true).
        static bool help(PartJob &job)
        {
            if (job.claimed.exchange(true, std::memory_order_acq_rel))
                return false;
            computePart(job, false);
            job.computed.store(true, std::memory_order_release);
            return true;
        }

        static constexpr size_t kHandOver = 8; // parts handed over at once
        static constexpr size_t kTake = 8;     // parts a worker takes at once

        void run()
        {
            std::vector<Job> taken;
            for (;;)
            {
                bool more = false;
                {
                    std::unique_lock<std::mutex> lock(m_mutex);
                    while (!m_stopping && m_queue.empty())
                    {
                        ++m_sleeping;
                        m_work.wait(lock);
                        --m_sleeping;
                    }
                    if (m_queue.empty())
                        return;
                    const size_t take = std::min(m_queue.size(), kTake);
                    for (size_t i = 0; i < take; ++i)
                    {
                        taken.push_back(std::move(m_queue.front()));
                        m_queue.pop_front();
                    }
                    more = !m_queue.empty() && m_sleeping != 0u;
                }
                if (more)
                    m_work.notify_one();
                for (Job &job : taken)
                    help(*job);
                taken.clear();
            }
        }

        std::vector<Job> m_held; // the game's thread's, not handed over yet
        std::mutex m_mutex;
        std::condition_variable m_work;
        std::deque<Job> m_queue;
        size_t m_sleeping = 0;
        bool m_stopping = false;
        std::vector<Thread> m_threads;
    };
}
