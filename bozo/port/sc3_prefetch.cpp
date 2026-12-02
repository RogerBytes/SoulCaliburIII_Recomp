#include "sc3_prefetch.h"

#include "bozo/render/texture.h"
#include "bozo/render/texture_replace.h"

#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <mutex>
#include <chrono>
#include <thread>
#include <unordered_set>

namespace sc3::prefetch
{
    namespace
    {
        struct Worker
        {
            std::mutex mutex;
            std::condition_variable wake;
            std::condition_variable done;
            std::deque<std::function<void()>> jobs;
            bool busy = false, stopped = false;

            Worker()
            {
                std::thread([this] { run(); }).detach();
            }

            void run()
            {
                for (;;)
                {
                    std::function<void()> job;
                    {
                        std::unique_lock<std::mutex> lock(mutex);
                        wake.wait(lock, [this] { return !jobs.empty(); });
                        job = std::move(jobs.front());
                        jobs.pop_front();
                        busy = true;
                    }
                    job();
                    {
                        std::lock_guard<std::mutex> lock(mutex);
                        busy = false;
                    }
                    done.notify_all();
                }
            }
        };

        // Never destroyed: its thread may be decoding when the program ends.
        Worker &worker()
        {
            static Worker *w = new Worker();
            return *w;
        }
    }

    bool on()
    {
        static const bool enabled = []
        {
            const char *v = std::getenv("SC3_TEXTURE_PRELOAD");
            const bool yes = v != nullptr && *v != '\0' && *v != '0';
            if (yes)
                std::fprintf(stderr, "[sc3:preload] texture replacements asked for as the game reads its files\n");
            return yes;
        }();
        return enabled;
    }

    void post(std::function<void()> job)
    {
        if (!on())
            return;
        Worker &w = worker();
        {
            std::lock_guard<std::mutex> lock(w.mutex);
            if (w.stopped)
                return;
            w.jobs.push_back(std::move(job));
        }
        w.wake.notify_one();
    }

    void noteDraw(const std::shared_ptr<const bozo::render::Texture> &texture)
    {
        static const bool stats = []
        {
            const char *v = std::getenv("SC3_STATS");
            return v != nullptr && *v != '\0' && *v != '0';
        }();
        if (!stats || !texture || texture->rgba.empty())
            return;
        static std::mutex mutex;
        static std::unordered_set<const bozo::render::Texture *> seen;
        static uint64_t ready = 0, late = 0, none = 0, readyAll = 0, lateAll = 0;
        static auto last = std::chrono::steady_clock::now();
        std::lock_guard<std::mutex> lock(mutex);
        if (!seen.insert(texture.get()).second)
            return;
        bool loading = false;
        if (bozo::render::TextureReplacements::instance().find(texture, loading))
            ++ready, ++readyAll;
        else if (loading)
            ++late, ++lateAll;
        else
            ++none;
        const auto now = std::chrono::steady_clock::now();
        if (now - last >= std::chrono::seconds(10))
        {
            last = now;
            std::fprintf(stderr, "[sc3:preload] first draws, last 10 s: %llu HD ready, %llu HD still loading (pop-in), %llu without HD; "
                                 "since start: %llu ready, %llu pop-in\n",
                         static_cast<unsigned long long>(ready), static_cast<unsigned long long>(late), static_cast<unsigned long long>(none),
                         static_cast<unsigned long long>(readyAll), static_cast<unsigned long long>(lateAll));
            ready = late = none = 0;
        }
    }

    void stop()
    {
        if (!on())
            return;
        Worker &w = worker();
        std::unique_lock<std::mutex> lock(w.mutex);
        w.stopped = true;
        w.jobs.clear();
        w.done.wait(lock, [&] { return !w.busy; });
    }

    void ask(const std::shared_ptr<const bozo::render::Texture> &texture)
    {
        if (!texture || texture->rgba.empty())
            return;
        bool loading = false;
        bozo::render::TextureReplacements::instance().find(texture, loading);
    }
}
