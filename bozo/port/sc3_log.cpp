// See sc3_log.h.
#include "sc3_log.h"

#include "bozo/render/worker_priority.h"

#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <cstdarg>
#include <cstdio>
#include <deque>
#include <mutex>
#include <string>
#include <thread>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace sc3::log
{
    namespace
    {
        // Straight to the error output's handle, never through stderr's FILE: this thread runs at a low priority, and holding
        // the C runtime's lock on stderr while the system lets it wait (one scheduler tick, about 16 ms under Windows), it
        // held up every other thread's fprintf(stderr) as long: the engine's measures lines, every 2 s, on the game and the
        // window's threads (a frame of 30 to 35 ms every 2 s, 10/12). In pieces of 64 KB, a short pause between them: a big
        // batch (a fight's trace) never fills the log's pipe, which the engine's own lines need too.
        void writeOut(const char *data, size_t size)
        {
            constexpr size_t kPiece = 64u * 1024u;
            while (size > 0u)
            {
                const size_t n = size < kPiece ? size : kPiece;
#if defined(_WIN32)
                DWORD written = 0;
                const HANDLE out = GetStdHandle(STD_ERROR_HANDLE);
                if (out == nullptr || out == INVALID_HANDLE_VALUE || !WriteFile(out, data, static_cast<DWORD>(n), &written, nullptr) || written == 0)
                    return;
#else
                const ssize_t w = ::write(2, data, n);
                if (w <= 0)
                    return;
                const size_t written = static_cast<size_t>(w);
#endif
                data += written, size -= written;
                if (size > 0u)
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }

        // Never destroyed: its thread may still be writing when the program ends.
        struct Writer
        {
            std::mutex mutex;
            std::condition_variable wake;
            std::deque<std::string> lines;
            bool writing = false;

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
                            writing = true;
                        }
                        // One write for the batch: the pipe's round trips counted in batches, not in lines.
                        std::string all;
                        for (const std::string &line : batch)
                            all += line;
                        writeOut(all.data(), all.size());
                        {
                            std::lock_guard<std::mutex> lock(mutex);
                            writing = false;
                        }
                        wake.notify_all();
                    }
                }).detach();
            }

            void push(std::string line)
            {
                {
                    std::lock_guard<std::mutex> lock(mutex);
                    lines.push_back(std::move(line));
                }
                wake.notify_all();
            }
        };

        Writer &writer()
        {
            static Writer *w = [] {
                Writer *made = new Writer();
                std::atexit(flush);
                return made;
            }();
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

    void flush()
    {
        Writer &w = writer();
        std::unique_lock<std::mutex> lock(w.mutex);
        w.wake.wait_for(lock, std::chrono::seconds(1), [&w] { return w.lines.empty() && !w.writing; });
    }
}
