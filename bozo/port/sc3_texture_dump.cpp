#include "sc3_texture_dump.h"

#include "bozo/render/worker_priority.h"

#include "sc3_port.h"

#include "bozo/render/texture.h"
#include "bozo/render/texture_replace.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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
            uint32_t width, height;
            std::vector<uint32_t> rgba;
        };

        uint32_t crc32(uint32_t crc, const uint8_t *data, size_t size)
        {
            static uint32_t table[256];
            static const bool ready = []
            {
                for (uint32_t i = 0; i < 256u; ++i)
                {
                    uint32_t c = i;
                    for (int k = 0; k < 8; ++k)
                        c = (c & 1u) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
                    table[i] = c;
                }
                return true;
            }();
            (void)ready;
            crc = ~crc;
            for (size_t i = 0; i < size; ++i)
                crc = table[(crc ^ data[i]) & 0xFFu] ^ (crc >> 8);
            return ~crc;
        }

        void put32(std::vector<uint8_t> &out, uint32_t v)
        {
            out.push_back(static_cast<uint8_t>(v >> 24));
            out.push_back(static_cast<uint8_t>(v >> 16));
            out.push_back(static_cast<uint8_t>(v >> 8));
            out.push_back(static_cast<uint8_t>(v));
        }

        void chunk(std::vector<uint8_t> &png, const char *type, const std::vector<uint8_t> &data)
        {
            put32(png, static_cast<uint32_t>(data.size()));
            const size_t start = png.size();
            png.insert(png.end(), type, type + 4);
            png.insert(png.end(), data.begin(), data.end());
            put32(png, crc32(0, png.data() + start, png.size() - start));
        }

        // Deflate (RFC 1951) in one block of fixed Huffman codes, LZ77 matches found through a hash of three bytes
        // (the last position per hash and a chain of earlier ones, a few steps deep).
        class Deflate
        {
        public:
            std::vector<uint8_t> out;

            void compress(const std::vector<uint8_t> &in)
            {
                bits(1, 1); // last block
                bits(1, 2); // fixed Huffman codes
                constexpr uint32_t kWindow = 32768u, kHashSize = 1u << 15, kDepth = 16;
                std::vector<int32_t> head(kHashSize, -1), prev(in.size(), -1);
                const auto hash = [&](size_t i) { return ((in[i] << 10) ^ (in[i + 1] << 5) ^ in[i + 2]) & (kHashSize - 1u); };
                size_t i = 0;
                while (i < in.size())
                {
                    uint32_t bestLength = 0, bestDistance = 0;
                    if (i + 2 < in.size())
                    {
                        const uint32_t h = hash(i);
                        int32_t candidate = head[h];
                        const size_t limit = std::min<size_t>(258u, in.size() - i);
                        for (uint32_t depth = 0; candidate >= 0 && depth < kDepth && i - static_cast<size_t>(candidate) <= kWindow; ++depth)
                        {
                            const uint8_t *a = in.data() + candidate, *b = in.data() + i;
                            uint32_t length = 0;
                            while (length < limit && a[length] == b[length])
                                ++length;
                            if (length > bestLength)
                            {
                                bestLength = length;
                                bestDistance = static_cast<uint32_t>(i - static_cast<size_t>(candidate));
                                if (length == limit)
                                    break;
                            }
                            candidate = prev[static_cast<size_t>(candidate)];
                        }
                    }
                    const size_t step = bestLength >= 3u ? bestLength : 1u;
                    for (size_t k = 0; k < step; ++k)
                        if (i + k + 2 < in.size())
                        {
                            const uint32_t h = hash(i + k);
                            prev[i + k] = head[h];
                            head[h] = static_cast<int32_t>(i + k);
                        }
                    if (bestLength >= 3u)
                        match(bestLength, bestDistance);
                    else
                        literal(in[i]);
                    i += step;
                }
                symbol(256);
                if (m_count)
                    out.push_back(static_cast<uint8_t>(m_bits));
            }

        private:
            uint32_t m_bits = 0, m_count = 0;

            void bits(uint32_t value, uint32_t count)
            {
                m_bits |= value << m_count;
                m_count += count;
                while (m_count >= 8u)
                {
                    out.push_back(static_cast<uint8_t>(m_bits));
                    m_bits >>= 8;
                    m_count -= 8;
                }
            }
            // A Huffman code goes out most significant bit first.
            void code(uint32_t value, uint32_t length)
            {
                uint32_t reversed = 0;
                for (uint32_t k = 0; k < length; ++k)
                    reversed |= ((value >> k) & 1u) << (length - 1u - k);
                bits(reversed, length);
            }
            void symbol(uint32_t s)
            {
                if (s < 144u)
                    code(0x30u + s, 8);
                else if (s < 256u)
                    code(0x190u + s - 144u, 9);
                else if (s < 280u)
                    code(s - 256u, 7);
                else
                    code(0xC0u + s - 280u, 8);
            }
            void literal(uint8_t v) { symbol(v); }
            void match(uint32_t length, uint32_t distance)
            {
                static constexpr uint16_t kLengthBase[29] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
                                                             35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
                static constexpr uint8_t kLengthExtra[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
                static constexpr uint16_t kDistBase[30] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
                                                           257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
                static constexpr uint8_t kDistExtra[30] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
                uint32_t l = 28;
                while (kLengthBase[l] > length)
                    --l;
                symbol(257u + l);
                bits(length - kLengthBase[l], kLengthExtra[l]);
                uint32_t d = 29;
                while (kDistBase[d] > distance)
                    --d;
                code(d, 5);
                bits(distance - kDistBase[d], kDistExtra[d]);
            }
        };

        uint8_t paeth(int a, int b, int c)
        {
            const int p = a + b - c, pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
            return static_cast<uint8_t>(pa <= pb && pa <= pc ? a : pb <= pc ? b : c);
        }

        // An 8-bit RGBA PNG: each row with the filter whose bytes sum smallest (as signed), deflated.
        std::vector<uint8_t> encode(const Job &job)
        {
            const size_t stride = static_cast<size_t>(job.width) * 4u;
            std::vector<uint8_t> rows(static_cast<size_t>(job.height) * stride);
            for (size_t i = 0; i < job.rgba.size(); ++i)
            {
                const uint32_t c = job.rgba[i];
                rows[i * 4u] = static_cast<uint8_t>(c);
                rows[i * 4u + 1u] = static_cast<uint8_t>(c >> 8);
                rows[i * 4u + 2u] = static_cast<uint8_t>(c >> 16);
                rows[i * 4u + 3u] = static_cast<uint8_t>(c >> 24);
            }
            std::vector<uint8_t> raw;
            raw.reserve(static_cast<size_t>(job.height) * (1u + stride));
            std::vector<uint8_t> line(stride), best(stride);
            for (uint32_t y = 0; y < job.height; ++y)
            {
                const uint8_t *cur = rows.data() + y * stride, *up = y ? cur - stride : nullptr;
                uint64_t bestSum = ~0ull;
                uint8_t bestType = 0;
                for (uint8_t type = 0; type < 5u; ++type)
                {
                    uint64_t sum = 0;
                    for (size_t x = 0; x < stride; ++x)
                    {
                        const int a = x >= 4u ? cur[x - 4u] : 0, b = up ? up[x] : 0, c = (up && x >= 4u) ? up[x - 4u] : 0;
                        const int predicted = type == 0 ? 0 : type == 1 ? a : type == 2 ? b : type == 3 ? (a + b) / 2 : paeth(a, b, c);
                        line[x] = static_cast<uint8_t>(cur[x] - predicted);
                        sum += static_cast<uint64_t>(std::abs(static_cast<int8_t>(line[x])));
                    }
                    if (sum < bestSum)
                    {
                        bestSum = sum;
                        bestType = type;
                        best.swap(line);
                    }
                }
                raw.push_back(bestType);
                raw.insert(raw.end(), best.begin(), best.end());
            }
            std::vector<uint8_t> z{0x78, 0x01};
            Deflate deflate;
            deflate.compress(raw);
            z.insert(z.end(), deflate.out.begin(), deflate.out.end());
            uint32_t a = 1, b = 0;
            for (uint8_t v : raw)
            {
                a = (a + v) % 65521u;
                b = (b + a) % 65521u;
            }
            put32(z, (b << 16) | a);
            std::vector<uint8_t> png{0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
            std::vector<uint8_t> ihdr;
            put32(ihdr, job.width);
            put32(ihdr, job.height);
            ihdr.insert(ihdr.end(), {8, 6, 0, 0, 0}); // 8 bits, RGBA, deflate, adaptive filter, not interlaced
            chunk(png, "IHDR", ihdr);
            chunk(png, "IDAT", z);
            chunk(png, "IEND", {});
            return png;
        }

        thread_local bool t_exporting = false;
        thread_local std::string t_subfolder;
        std::atomic<bool> g_stopping{false};

        struct Dumper
        {
            static constexpr size_t kExportQueue = 256;
            std::string folder;
            bool exportAll = false;
            std::mutex mutex;
            std::condition_variable wake, room;
            std::deque<Job> jobs;
            std::unordered_set<uint64_t> seen;
            uint64_t written = 0;
            std::vector<std::thread> exports;

            std::atomic<bool> active{false};

            Dumper()
            {
                const char *env = std::getenv("SC3_TEXTURE_DUMP");
                if (!env || !*env)
                    return;
                const char *all = std::getenv("SC3_TEXTURE_EXPORT");
                exportAll = all != nullptr && *all != '\0' && *all != '0';
                start(env);
            }

            // Its folder and its writer(s), once (the Debug tab may turn it off and on again: the same folder kept).
            void start(const std::string &where)
            {
                if (!folder.empty())
                {
                    active.store(true, std::memory_order_release);
                    return;
                }
                folder = where;
                std::error_code error;
                std::filesystem::create_directories(std::filesystem::path(folder), error);
                // What is already in the folder is not written again (a dump grows over several sessions).
                for (const char *sub : {"", "2d", "3d"})
                    for (const auto &entry : std::filesystem::directory_iterator(std::filesystem::path(folder) / sub, error))
                    {
                        const std::string name = entry.path().filename().string();
                        if (name.size() == 20 && name.compare(16, 4, ".png") == 0)
                            seen.insert(std::strtoull(name.substr(0, 16).c_str(), nullptr, 16));
                    }
                std::fprintf(stderr, "[sc3:dump] textures to %s (%zu already there)%s\n", folder.c_str(), seen.size(),
                             exportAll ? ", every texture of the packs exported" : "");
                // A worker per core but one (at least one): the export decodes faster than one thread compresses.
                const unsigned workers = std::max(1u, std::thread::hardware_concurrency() > 1u ? std::thread::hardware_concurrency() - 1u : 1u);
                for (unsigned w = 0; w < (exportAll ? workers : 1u); ++w)
                    std::thread([this] { run(); }).detach();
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
                    const std::vector<uint8_t> png = encode(job);
                    const std::string tmp = job.path + ".tmp";
                    if (FILE *f = std::fopen(tmp.c_str(), "wb"))
                    {
                        const bool ok = std::fwrite(png.data(), 1, png.size(), f) == png.size();
                        std::fclose(f);
                        std::error_code error;
                        if (ok)
                            std::filesystem::rename(std::filesystem::path(tmp), std::filesystem::path(job.path), error);
                        uint64_t count = 0;
                        {
                            std::lock_guard<std::mutex> lock(mutex);
                            count = ok && !error ? ++written : 0u;
                        }
                        if (count && count % 1000u == 0u)
                            std::fprintf(stderr, "[sc3:dump] %llu textures written\n", static_cast<unsigned long long>(count));
                    }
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
        if (!d.seen.insert(identity).second)
            return;
        if (t_exporting)
            d.room.wait(lock, [&] { return d.jobs.size() < Dumper::kExportQueue || g_stopping.load(); });
        char name[24];
        std::snprintf(name, sizeof(name), "%016llx.png", static_cast<unsigned long long>(identity));
        d.jobs.push_back({(std::filesystem::path(d.folder) / t_subfolder / name).string(), texture.width, texture.height, texture.rgba});
        d.wake.notify_one();
    }

    std::string folder() { return dumper().active.load(std::memory_order_acquire) ? dumper().folder : std::string(); }

    bool dumping() { return dumper().active.load(std::memory_order_acquire); }

    void setDumping(bool on, const std::string &folder)
    {
        Dumper &d = dumper();
        if (!on)
        {
            d.active.store(false, std::memory_order_release);
            std::fprintf(stderr, "[sc3:dump] off (the Debug tab)\n");
            return;
        }
        std::lock_guard<std::mutex> lock(d.mutex);
        d.start(folder);
    }

    bool exportWanted()
    {
        const Dumper &d = dumper();
        return !d.folder.empty() && d.exportAll;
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
    }

    namespace
    {
        // The detectors (SC3_DETECT): textures with no replacement, written to their own folder by one thread.
        struct Detector
        {
            std::string folder;
            std::mutex mutex;
            std::condition_variable wake;
            std::deque<Job> jobs;
            std::unordered_set<uint64_t> seen, replaced;
            std::string listed; // the replacement folder `replaced` was listed from
            uint64_t found[3] = {0, 0, 0};

            std::atomic<bool> active{false};

            Detector()
            {
                const char *env = std::getenv("SC3_DETECT");
                if (env && *env)
                    start(env);
            }

            // Its folder and its writer, once (the Debug tab may turn it off and on again: the same folder kept).
            void start(const std::string &where)
            {
                if (!folder.empty())
                {
                    active.store(true, std::memory_order_release);
                    return;
                }
                folder = where;
                std::error_code error;
                // The textures earlier sessions found (their images already in the folder): not written again, so each
                // journal lists only what its session found new.
                size_t earlier = 0u;
                for (const char *sub : {"2d", "3d", "autres"})
                {
                    std::filesystem::create_directories(std::filesystem::path(folder) / sub, error);
                    for (const auto &entry : std::filesystem::directory_iterator(std::filesystem::path(folder) / sub, error))
                    {
                        const std::string name = entry.path().filename().string();
                        if (name.size() == 20 && name.compare(16, 4, ".png") == 0)
                        {
                            seen.insert(std::strtoull(name.substr(0, 16).c_str(), nullptr, 16));
                            ++earlier;
                        }
                    }
                }
                std::fprintf(stderr, "[sc3:detect] %zu textures found by earlier sessions (in %s): only new ones written\n", earlier, folder.c_str());
                std::fprintf(stderr, "[sc3:detect] on: pages not found ([sc3:missing]), 2D and 3D textures with no HD replacement ([sc3:nohd], in %s)\n",
                             folder.c_str());
                // Its writer at a low priority: the PNGs never take a core from the game's threads (the micro-freezes
                // of Detection.bat).
                std::thread([this] { bozo::render::lowerWorkerPriority(); run(); }).detach();
                active.store(true, std::memory_order_release);
            }

            // The texture pack folder's <identity>.png and .dds, listed again when the folder changes.
            void list()
            {
                const std::string now = bozo::render::TextureReplacements::instance().folder();
                if (now == listed)
                    return;
                listed = now;
                replaced.clear();
                std::error_code error;
                if (!now.empty())
                    for (const auto &entry : std::filesystem::recursive_directory_iterator(std::filesystem::path(now), error))
                    {
                        const std::string name = entry.path().filename().string();
                        if (name.size() == 20 && (name.compare(16, 4, ".png") == 0 || name.compare(16, 4, ".dds") == 0))
                            replaced.insert(std::strtoull(name.substr(0, 16).c_str(), nullptr, 16));
                    }
                std::fprintf(stderr, "[sc3:detect] texture pack folder %s: %zu replacements\n", now.empty() ? "(none)" : now.c_str(),
                             replaced.size());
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
                    const std::vector<uint8_t> png = encode(job);
                    if (FILE *f = std::fopen(job.path.c_str(), "wb"))
                    {
                        std::fwrite(png.data(), 1, png.size(), f);
                        std::fclose(f);
                    }
                }
            }
        };

        Detector &detector()
        {
            static Detector *d = new Detector();
            return *d;
        }
    }

    bool detecting() { return detector().active.load(std::memory_order_acquire); }

    void setDetecting(bool on, const std::string &folder)
    {
        Detector &d = detector();
        if (!on)
        {
            d.active.store(false, std::memory_order_release);
            std::fprintf(stderr, "[sc3:detect] off (the Debug tab)\n");
            return;
        }
        std::lock_guard<std::mutex> lock(d.mutex);
        d.start(folder);
    }

    namespace
    {
        std::atomic<unsigned long long> g_missing[2] = {0, 0};
    }

    void noteMissing(bool threeD) { ++g_missing[threeD ? 1 : 0]; }

    Counts counts()
    {
        Counts c;
        Detector &d = detector();
        {
            std::lock_guard<std::mutex> lock(d.mutex);
            for (int i = 0; i < 3; ++i)
                c.noHd[i] = d.found[i];
        }
        c.missing[0] = g_missing[0].load();
        c.missing[1] = g_missing[1].load();
        return c;
    }

    void checkHd(const bozo::render::Texture &texture, const char *kind)
    {
        Detector &d = detector();
        if (!d.active.load(std::memory_order_acquire) || t_exporting || !texture.asset || texture.width == 0u || texture.height == 0u ||
            texture.rgba.size() != static_cast<size_t>(texture.width) * texture.height)
            return;
        const uint64_t identity = bozo::render::textureIdentity(texture);
        std::lock_guard<std::mutex> lock(d.mutex);
        d.list();
        // No texture pack folder (the option off, or not set yet at start): nothing to compare with, nothing noted.
        if (d.listed.empty())
            return;
        if (d.replaced.count(identity) != 0u || !d.seen.insert(identity).second)
            return;
        const int which = kind[0] == '3' ? 1 : kind[0] == '2' ? 0 : 2;
        ++d.found[which];
        std::fprintf(stderr, "[sc3:nohd] %s %016llx %ux%u scene 0x%x (%llu %s so far)\n", kind, static_cast<unsigned long long>(identity),
                     texture.width, texture.height, sc3::twoD::scene(), static_cast<unsigned long long>(d.found[which]), kind);
        char name[24];
        std::snprintf(name, sizeof(name), "%016llx.png", static_cast<unsigned long long>(identity));
        d.jobs.push_back({(std::filesystem::path(d.folder) / kind / name).string(), texture.width, texture.height, texture.rgba});
        d.wake.notify_one();
    }
}
