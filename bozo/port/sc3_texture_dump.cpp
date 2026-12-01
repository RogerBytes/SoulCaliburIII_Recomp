#include "sc3_texture_dump.h"

#include "bozo/render/texture.h"
#include "bozo/render/texture_replace.h"

#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <filesystem>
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

        // An 8-bit RGBA PNG, its image data in stored deflate blocks (no compression: a dump, read once by the player's tools).
        std::vector<uint8_t> encode(const Job &job)
        {
            std::vector<uint8_t> raw;
            raw.reserve(static_cast<size_t>(job.height) * (1u + job.width * 4u));
            for (uint32_t y = 0; y < job.height; ++y)
            {
                raw.push_back(0); // filter: none
                for (uint32_t x = 0; x < job.width; ++x)
                {
                    const uint32_t c = job.rgba[static_cast<size_t>(y) * job.width + x];
                    raw.push_back(static_cast<uint8_t>(c));
                    raw.push_back(static_cast<uint8_t>(c >> 8));
                    raw.push_back(static_cast<uint8_t>(c >> 16));
                    raw.push_back(static_cast<uint8_t>(c >> 24));
                }
            }
            std::vector<uint8_t> z{0x78, 0x01};
            uint32_t a = 1, b = 0;
            for (uint8_t v : raw)
            {
                a = (a + v) % 65521u;
                b = (b + a) % 65521u;
            }
            for (size_t at = 0; at < raw.size() || at == 0; at += 65535u)
            {
                const size_t n = std::min<size_t>(65535u, raw.size() - at);
                z.push_back(at + n >= raw.size() ? 1 : 0);
                z.push_back(static_cast<uint8_t>(n));
                z.push_back(static_cast<uint8_t>(n >> 8));
                z.push_back(static_cast<uint8_t>(~n));
                z.push_back(static_cast<uint8_t>(~n >> 8));
                z.insert(z.end(), raw.begin() + static_cast<std::ptrdiff_t>(at), raw.begin() + static_cast<std::ptrdiff_t>(at + n));
                if (raw.empty())
                    break;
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

        struct Dumper
        {
            std::string folder;
            std::mutex mutex;
            std::condition_variable wake;
            std::deque<Job> jobs;
            std::unordered_set<uint64_t> seen;
            uint64_t written = 0;

            Dumper()
            {
                const char *env = std::getenv("SC3_TEXTURE_DUMP");
                if (!env || !*env)
                    return;
                folder = env;
                std::error_code error;
                std::filesystem::create_directories(std::filesystem::path(folder), error);
                // What is already in the folder is not written again (a dump grows over several sessions).
                for (const auto &entry : std::filesystem::directory_iterator(std::filesystem::path(folder), error))
                {
                    const std::string name = entry.path().filename().string();
                    if (name.size() == 20 && name.compare(16, 4, ".png") == 0)
                        seen.insert(std::strtoull(name.substr(0, 16).c_str(), nullptr, 16));
                }
                std::fprintf(stderr, "[sc3:dump] textures to %s (%zu already there)\n", folder.c_str(), seen.size());
                std::thread([this] { run(); }).detach();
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
                    const std::string tmp = job.path + ".tmp";
                    if (FILE *f = std::fopen(tmp.c_str(), "wb"))
                    {
                        const bool ok = std::fwrite(png.data(), 1, png.size(), f) == png.size();
                        std::fclose(f);
                        std::error_code error;
                        if (ok)
                            std::filesystem::rename(std::filesystem::path(tmp), std::filesystem::path(job.path), error);
                        if (ok && !error && (++written % 200u) == 0u)
                            std::fprintf(stderr, "[sc3:dump] %llu textures written\n", static_cast<unsigned long long>(written));
                    }
                }
            }
        };

        // Never destroyed: its worker may still be writing when the program ends.
        Dumper &dumper()
        {
            static Dumper *d = new Dumper();
            return *d;
        }
    }

    void write(const bozo::render::Texture &texture)
    {
        Dumper &d = dumper();
        if (d.folder.empty() || !texture.asset || texture.width == 0u || texture.height == 0u ||
            texture.rgba.size() != static_cast<size_t>(texture.width) * texture.height)
            return;
        const uint64_t identity = bozo::render::textureIdentity(texture);
        std::lock_guard<std::mutex> lock(d.mutex);
        if (!d.seen.insert(identity).second)
            return;
        char name[24];
        std::snprintf(name, sizeof(name), "%016llx.png", static_cast<unsigned long long>(identity));
        d.jobs.push_back({(std::filesystem::path(d.folder) / name).string(), texture.width, texture.height, texture.rgba});
        d.wake.notify_one();
    }
}
