#include "sc3_texture_dump.h"
#include "sc3_texture_dump_names.h"

#include "bozo/app/png.h"
#include "bozo/render/texture.h"
#include "bozo/render/texture_replace.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <filesystem>
#include <initializer_list>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

namespace sc3::texture_dump
{
    namespace
    {
        struct Job
        {
            std::string path;
            uint64_t identity;
            uint32_t width, height;
            std::vector<uint32_t> rgba;
        };

        thread_local bool t_exporting = false;
        thread_local std::string t_subfolder;
        std::atomic<bool> g_stopping{false};

        struct Dumper
        {
            static constexpr size_t kExportQueue = 256, kGameQueue = 1024;
            std::string folder;
            bool exportAll = false;
            std::atomic<bool> active{false};
            std::mutex mutex;
            std::condition_variable wake, room;
            std::deque<Job> jobs;
            std::unordered_set<uint64_t> seen;
            uint64_t written = 0;
            std::vector<std::thread> exports;

            Dumper()
            {
                const char *env = std::getenv("SC3_TEXTURE_DUMP");
                if (!env || !*env)
                    return;
                const char *all = std::getenv("SC3_TEXTURE_EXPORT");
                exportAll = all != nullptr && *all != '\0' && *all != '0';
                open(env);
            }

            // The dump on in `to` (SC3_TEXTURE_DUMP's folder, or the Debug tab's): the folder's names read once, the
            // writer started once. A later start keeps the first folder.
            void open(const std::string &to)
            {
                {
                    std::lock_guard<std::mutex> lock(mutex);
                    const auto &path = folder.empty() ? to : folder;
                    std::error_code error;
                    std::filesystem::create_directories(path, error);
                    if (error)
                    {
                        std::fprintf(stderr, "[sc3:dump] cannot create %s: %s\n", path.c_str(), error.message().c_str());
                        return;
                    }
                    if (folder.empty())
                    {
                        folder = to;
                        // What is already in the folder is not written again (a dump grows over several sessions); a
                        // .tmp is a write the last session's quit cut short.
                        std::vector<std::filesystem::path> unfinished;
                        for (const char *sub : {"", "2d", "3d"})
                            for (std::filesystem::directory_iterator it(std::filesystem::path(folder) / sub, error), end;
                                 it != end; it.increment(error))
                            {
                                if (!it->is_regular_file(error))
                                    continue;
                                const std::string name = it->path().filename().string();
                                uint64_t identity = 0;
                                if (names::finished(name, identity))
                                    seen.insert(identity);
                                else if (names::unfinished(name))
                                    unfinished.push_back(it->path());
                            }
                        for (const std::filesystem::path &path : unfinished)
                            std::filesystem::remove(path, error);
                        std::fprintf(stderr, "[sc3:dump] textures to %s (%zu already there)%s\n", folder.c_str(), seen.size(),
                                     exportAll ? ", every texture of the packs exported" : "");
                        // A worker per core but one (at least one): the export decodes faster than one thread compresses.
                        const unsigned workers = std::max(1u, std::thread::hardware_concurrency() > 1u ? std::thread::hardware_concurrency() - 1u : 1u);
                        for (unsigned w = 0; w < (exportAll ? workers : 1u); ++w)
                            std::thread([this] { run(); }).detach();
                    }
                }
                active.store(true, std::memory_order_release);
            }

            void run()
            {
                for (;;)
                {
                    Job job;
                    {
                        std::unique_lock<std::mutex> lock(mutex);
                        wake.wait(lock, [this] { return !jobs.empty(); });
                        job = std::move(jobs.front());
                        jobs.pop_front();
                    }
                    room.notify_all();
                    const std::string tmp = job.path + ".tmp";
                    std::error_code error;
                    const bool ok = bozo::app::writePng(tmp, reinterpret_cast<const uint8_t *>(job.rgba.data()), job.width, job.height, true);
                    if (ok)
                        std::filesystem::rename(std::filesystem::path(tmp), std::filesystem::path(job.path), error);
                    if (!ok || error)
                    {
                        std::error_code ignored;
                        if (std::filesystem::is_regular_file(tmp, ignored))
                            std::filesystem::remove(tmp, ignored);
                    }
                    uint64_t count = 0;
                    {
                        std::lock_guard<std::mutex> lock(mutex);
                        if (ok && !error)
                            count = ++written;
                        else
                            seen.erase(job.identity);
                    }
                    if (count && count % 1000u == 0u)
                        std::fprintf(stderr, "[sc3:dump] %llu textures written\n", static_cast<unsigned long long>(count));
                }
            }
        };

        // Never destroyed: its workers may still be writing when the program ends.
        Dumper &dumper()
        {
            static Dumper *d = new Dumper();
            return *d;
        }
    }

    void write(const bozo::render::Texture &texture)
    {
        Dumper &d = dumper();
        if (!d.active.load(std::memory_order_acquire) || !texture.asset || texture.width == 0u || texture.height == 0u ||
            texture.rgba.size() != static_cast<size_t>(texture.width) * texture.height)
            return;
        const uint64_t identity = bozo::render::textureIdentity(texture);
        std::unique_lock<std::mutex> lock(d.mutex);
        if (!d.active.load(std::memory_order_relaxed) || !d.seen.insert(identity).second)
            return;
        const size_t limit = t_exporting ? Dumper::kExportQueue : Dumper::kGameQueue;
        d.room.wait(lock, [&] { return d.jobs.size() < limit || g_stopping.load(); });
        char name[24];
        std::snprintf(name, sizeof(name), "%016llx.png", static_cast<unsigned long long>(identity));
        d.jobs.push_back({(std::filesystem::path(d.folder) / t_subfolder / name).string(), identity, texture.width, texture.height, texture.rgba});
        d.wake.notify_one();
    }

    bool exportWanted()
    {
        const Dumper &d = dumper();
        return d.active.load(std::memory_order_acquire) && d.exportAll;
    }

    void startExport(const char *what, const char *subfolder, std::function<void()> work)
    {
        if (!exportWanted())
            return;
        Dumper &d = dumper();
        const std::string name = what, sub = subfolder;
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(d.folder) / sub, error);
        std::lock_guard<std::mutex> lock(d.mutex);
        d.exports.emplace_back([name, sub, work = std::move(work)]
        {
            t_exporting = true;
            t_subfolder = sub;
            std::fprintf(stderr, "[sc3:dump] export of %s started\n", name.c_str());
            work();
            std::fprintf(stderr, "[sc3:dump] export of %s %s\n", name.c_str(), g_stopping.load() ? "stopped" : "done");
        });
    }

    bool exportStopping() { return g_stopping.load(); }

    void stopExports()
    {
        Dumper &d = dumper();
        std::vector<std::thread> threads;
        {
            std::lock_guard<std::mutex> lock(d.mutex);
            g_stopping = true;
            threads.swap(d.exports);
        }
        d.room.notify_all();
        for (std::thread &t : threads)
            if (t.joinable())
                t.join();
        g_stopping = false;
    }

    void start(const std::string &folder)
    {
        if (!folder.empty())
            dumper().open(folder);
    }

    void stop() { dumper().active.store(false, std::memory_order_release); }

    bool on() { return dumper().active.load(std::memory_order_acquire); }

    std::string folder()
    {
        Dumper &d = dumper();
        std::lock_guard<std::mutex> lock(d.mutex);
        return d.folder;
    }

    uint64_t written()
    {
        Dumper &d = dumper();
        std::lock_guard<std::mutex> lock(d.mutex);
        return d.written;
    }
}
