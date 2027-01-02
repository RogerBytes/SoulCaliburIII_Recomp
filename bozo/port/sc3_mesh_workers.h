#pragma once

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <exception>
#include <memory>
#include <mutex>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

namespace sc3::meshes
{
    struct MeshJob
    {
        std::atomic<bool> claimed{false}, computed{false};
        std::exception_ptr failure;
    };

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
            const bool wake = m_sleeping != 0;
            lock.unlock();
            if (wake)
                m_work.notify_one();
        }

        template <class Finish>
        std::pair<size_t, size_t> drain(std::deque<Job> &jobs, Finish finish)
        {
            const size_t made = helpRemaining(jobs);
            size_t waited = 0;
            std::exception_ptr failure;
            for (const Job &job : jobs)
            {
                waited += wait(*job) ? 1u : 0u;
                if (!failure && job->failure)
                    failure = job->failure;
            }
            if (failure)
            {
                jobs.clear();
                std::rethrow_exception(failure);
            }
            for (const Job &job : jobs)
                finish(*job);
            jobs.clear();
            return {made, waited};
        }

    private:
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

        static bool help(PartJob &job)
        {
            if (job.claimed.exchange(true, std::memory_order_acq_rel))
                return false;
            try
            {
                computePart(job, false);
            }
            catch (...)
            {
                job.failure = std::current_exception();
            }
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
