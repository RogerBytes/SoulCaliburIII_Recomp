// See sc3_log.h.
#include "sc3_log.h"

#include "bozo/render/worker_priority.h"

#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <deque>
#include <mutex>
#include <string>
#include <thread>

namespace sc3::log
{
    namespace
    {
        // Never destroyed: its thread may still be writing when the program ends.
        struct Writer
        {
            std::mutex mutex;
            std::condition_variable wake;
            std::deque<std::string> lines;

            Writer()
            {
                std::thread([this] {
                    bozo::render::lowerWorkerPriority();
                    for (;;)
                    {
                        std::deque<std::string> batch;
                        {
                            std::unique_lock<std::mutex> lock(mutex);
                            wake.wait(lock, [this] { return !lines.empty(); });
                            batch.swap(lines);
                        }
                        // One write for the batch: the pipe's round trips counted in batches, not in lines.
                        std::string all;
                        for (const std::string &line : batch)
                            all += line;
                        std::fwrite(all.data(), 1, all.size(), stderr);
                    }
                }).detach();
            }

            void push(std::string line)
            {
                {
                    std::lock_guard<std::mutex> lock(mutex);
                    lines.push_back(std::move(line));
                }
                wake.notify_one();
            }
        };

        Writer &writer()
        {
            static Writer *w = new Writer();
            return *w;
        }
    }

    void printf(const char *format, ...)
    {
        char small[512];
        va_list args;
        va_start(args, format);
        va_list copy;
        va_copy(copy, args);
        const int size = std::vsnprintf(small, sizeof(small), format, args);
        va_end(args);
        std::string line;
        if (size >= 0 && static_cast<size_t>(size) < sizeof(small))
            line.assign(small, static_cast<size_t>(size));
        else if (size >= 0)
        {
            line.resize(static_cast<size_t>(size) + 1u);
            std::vsnprintf(line.data(), line.size(), format, copy);
            line.resize(static_cast<size_t>(size));
        }
        va_end(copy);
        writer().push(std::move(line));
    }

    void text(const char *data, size_t size) { writer().push(std::string(data, size)); }
}
