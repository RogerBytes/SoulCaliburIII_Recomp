#include "sc3_prefetch.h"

#include "bozo/render/texture.h"
#include "bozo/render/texture_replace.h"

#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <mutex>
#include <thread>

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
