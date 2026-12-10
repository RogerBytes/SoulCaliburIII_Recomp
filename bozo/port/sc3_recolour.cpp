// HD textures for the textures SC3 recolours as it plays (sc3_recolour.h).
#include "sc3_log.h"
#include "sc3_recolour.h"

#include "bozo/render/png_read.h"
#include "bozo/render/texture_replace.h"
#include "bozo/render/texture_upscale.h"
#include "bozo/render/worker_priority.h"

#define BCDEC_IMPLEMENTATION
#define BCDEC_STATIC
#include "third_party/bcdec.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>

namespace sc3::recolour
{
    namespace
    {
        using bozo::render::Texture;

        struct Info
        {
            std::weak_ptr<const Texture> source;
            TexturePtr base;
            std::vector<uint32_t> from, to;
            uint64_t identity = 0; // the base's, once worked out (not again at each present while it waits a worker)
            bool identified = false;
        };
        struct Result
        {
            std::weak_ptr<const Texture> source;
            TexturePtr copy;
            bool busy = false, none = false;
            uint64_t used = 0;
            size_t bytes = 0;
        };

        constexpr size_t kBudget = size_t(768) << 20; // recoloured copies kept (least recently used dropped first)
        constexpr unsigned kWorkers = 2u;

        // Never destroyed: a worker may still be finishing when the program exits.
        struct Globals
        {
            std::mutex mutex;
            std::unordered_map<const Texture *, Info> infos;
            std::unordered_map<const Texture *, Result> results;
            std::unordered_map<uint64_t, bool> hasPng; // a base's <identity>.dds or .png in the folder
            size_t bytes = 0;
            uint64_t clock = 0, made = 0;
            unsigned running = 0;
        };
        Globals &globals()
        {
            static Globals *g = new Globals();
            return *g;
        }

        void trim()
        {
            while (globals().bytes > kBudget)
            {
                auto oldest = globals().results.end();
                for (auto it = globals().results.begin(); it != globals().results.end(); ++it)
                    if (it->second.copy && (oldest == globals().results.end() || it->second.used < oldest->second.used))
                        oldest = it;
                if (oldest == globals().results.end())
                    break;
                globals().bytes -= oldest->second.bytes;
                globals().results.erase(oldest);
            }
        }

        // Each way halved, each texel the mean of its four (+2: texture_replace.cpp's).
        std::vector<uint32_t> halve(const std::vector<uint32_t> &rgba, uint32_t width, uint32_t height, uint32_t &outWidth, uint32_t &outHeight)
        {
            outWidth = std::max(1u, width / 2u);
            outHeight = std::max(1u, height / 2u);
            std::vector<uint32_t> out(static_cast<size_t>(outWidth) * outHeight);
            for (uint32_t y = 0; y < outHeight; ++y)
                for (uint32_t x = 0; x < outWidth; ++x)
                {
                    const uint32_t x0 = std::min(width - 1u, x * 2u), x1 = std::min(width - 1u, x * 2u + 1u);
                    const uint32_t y0 = std::min(height - 1u, y * 2u), y1 = std::min(height - 1u, y * 2u + 1u);
                    const uint32_t c[4] = {rgba[y0 * width + x0], rgba[y0 * width + x1], rgba[y1 * width + x0], rgba[y1 * width + x1]};
                    uint32_t texel = 0;
                    for (int shift = 0; shift < 32; shift += 8)
                    {
                        uint32_t sum = 2u;
                        for (uint32_t v : c)
                            sum += (v >> shift) & 0xFFu;
                        texel |= (sum / 4u) << shift;
                    }
                    out[static_cast<size_t>(y) * outWidth + x] = texel;
                }
            return out;
        }

        int channel(uint32_t c, int i) { return static_cast<int>((c >> (i * 8)) & 0xFFu); }

        // The top level of a BC7 .dds as sc3_dds.py writes it (DX10 header, BC7_UNORM or _SRGB), decoded to RGBA (red in the
        // low byte, as readPng gives it): the recolouring works from the .dds, so the pack's .png can go (18 GB of 31).
        bool readDds(const std::string &path, uint32_t &width, uint32_t &height, std::vector<uint32_t> &rgba)
        {
            std::ifstream in(path, std::ios::binary);
            uint8_t header[148] = {};
            if (!in.read(reinterpret_cast<char *>(header), sizeof(header)))
                return false;
            uint32_t h = 0, w = 0, format = 0;
            std::memcpy(&h, header + 12, 4);
            std::memcpy(&w, header + 16, 4);
            std::memcpy(&format, header + 128, 4);
            if (std::memcmp(header, "DDS ", 4) != 0 || std::memcmp(header + 84, "DX10", 4) != 0 || (format != 98u && format != 99u) ||
                w == 0u || h == 0u || w > 16384u || h > 16384u)
                return false;
            const uint32_t bw = (w + 3u) / 4u, bh = (h + 3u) / 4u;
            std::vector<uint8_t> blocks(static_cast<size_t>(bw) * bh * 16u);
            if (!in.read(reinterpret_cast<char *>(blocks.data()), static_cast<std::streamsize>(blocks.size())))
                return false;
            rgba.assign(static_cast<size_t>(w) * h, 0u);
            uint8_t texels[4 * 4 * 4];
            for (uint32_t by = 0; by < bh; ++by)
                for (uint32_t bx = 0; bx < bw; ++bx)
                {
                    bcdec_bc7(blocks.data() + (static_cast<size_t>(by) * bw + bx) * 16u, texels, 16);
                    for (uint32_t y = 0; y < 4u && by * 4u + y < h; ++y)
                        for (uint32_t x = 0; x < 4u && bx * 4u + x < w; ++x)
                            std::memcpy(&rgba[static_cast<size_t>(by * 4u + y) * w + bx * 4u + x], texels + (y * 4u + x) * 4u, 4);
                }
            width = w;
            height = h;
            return true;
        }

        // The base's HD picture in the game's colours, as texture_replace.cpp's load() makes a copy: levels 1..k-1
        // halved from it, level k the recoloured texture as the game decoded it, then its own levels.
        TexturePtr make(const std::string &path, const Info &info, const std::shared_ptr<const Texture> &source)
        {
            uint32_t width = 0, height = 0;
            std::vector<uint32_t> hd;
            std::string why;
            // The .dds first (what the game shows), else the .png; `path` has no extension.
            if (!readDds(path + ".dds", width, height, hd) && !bozo::render::readPng(path + ".png", width, height, hd, &why))
                return nullptr;
            const Texture &base = *info.base;
            const uint32_t factor = base.width ? width / base.width : 0u;
            if (factor < 2u || (factor & (factor - 1u)) != 0u || factor > 8u || width != base.width * factor || height != base.height * factor ||
                width > bozo::render::kUpscaleMaxSide || height > bozo::render::kUpscaleMaxSide)
                return nullptr;
            // The palette entries the base's texels use (their colours as decoded: the first palette's).
            std::vector<uint32_t> entries;
            {
                std::vector<bool> used(info.from.size(), false);
                std::unordered_map<uint32_t, uint32_t> entryOf;
                for (uint32_t e = 0; e < info.from.size(); ++e)
                    entryOf.emplace(info.from[e], e);
                for (uint32_t c : base.rgba)
                    if (const auto it = entryOf.find(c); it != entryOf.end())
                        used[it->second] = true;
                for (uint32_t e = 0; e < used.size(); ++e)
                    if (used[e])
                        entries.push_back(e);
            }
            if (entries.empty())
                return nullptr;
            // Nearest entry by colour, looked up by its quantised colour (5 bits a colour, 4 of alpha).
            std::vector<int16_t> nearest(size_t(1) << 19, int16_t(-1));
            const auto entryFor = [&](uint32_t c)
            {
                const uint32_t q = ((c >> 3) & 0x1Fu) | (((c >> 11) & 0x1Fu) << 5) | (((c >> 19) & 0x1Fu) << 10) | (((c >> 28) & 0xFu) << 15);
                int16_t &e = nearest[q];
                if (e < 0)
                {
                    long best = -1;
                    for (uint32_t i : entries)
                    {
                        const uint32_t p = info.from[i];
                        long d = 0;
                        for (int ch = 0; ch < 4; ++ch)
                        {
                            const long v = channel(c, ch) - channel(p, ch);
                            d += v * v * (ch == 3 ? 2 : 1);
                        }
                        if (best < 0 || d < best)
                            best = d, e = static_cast<int16_t>(i);
                    }
                }
                return static_cast<uint32_t>(e);
            };
            for (uint32_t &c : hd)
            {
                const uint32_t e = entryFor(c), from = info.from[e], to = info.to[e];
                uint32_t out = 0;
                for (int ch = 0; ch < 4; ++ch)
                    out |= static_cast<uint32_t>(std::clamp(channel(to, ch) + channel(c, ch) - channel(from, ch), 0, 255)) << (ch * 8);
                c = out;
            }
            auto copy = std::make_shared<Texture>();
            copy->width = width;
            copy->height = height;
            copy->key = source->key;
            copy->version = source->version;
            copy->pages = source->pages;
            copy->asset = true;
            uint32_t w = width, h = height;
            const std::vector<uint32_t> *last = &hd;
            for (uint32_t f = factor; f > 2u; f >>= 1)
            {
                uint32_t nw = 0, nh = 0;
                copy->levels.push_back(halve(*last, w, h, nw, nh));
                last = &copy->levels.back();
                w = nw;
                h = nh;
            }
            copy->levels.push_back(source->rgba);
            copy->levels.insert(copy->levels.end(), source->levels.begin(), source->levels.end());
            copy->rgba = std::move(hd);
            return copy;
        }

        std::shared_ptr<const Texture> derived(const std::shared_ptr<const Texture> &source, bool &loading)
        {
            loading = false;
            std::unique_lock<std::mutex> lock(globals().mutex);
            const auto info = globals().infos.find(source.get());
            if (info == globals().infos.end() || info->second.source.lock() != source)
                return nullptr;
            Result &r = globals().results[source.get()];
            if (r.source.lock() != source)
            {
                globals().bytes -= r.bytes;
                r = Result{};
                r.source = source;
            }
            r.used = ++globals().clock;
            if (r.copy)
                return r.copy;
            if (r.none)
                return nullptr;
            if (r.busy)
            {
                loading = true;
                return nullptr;
            }
            const std::string folder = bozo::render::TextureReplacements::instance().folder();
            if (!info->second.identified)
            {
                info->second.identity = bozo::render::textureIdentity(*info->second.base);
                info->second.identified = true;
            }
            const uint64_t identity = info->second.identity;
            char name[24];
            std::snprintf(name, sizeof(name), "%016llx", static_cast<unsigned long long>(identity));
            const std::string path = (std::filesystem::path(folder) / name).string(); // + ".dds" or ".png"
            auto has = globals().hasPng.find(identity);
            if (has == globals().hasPng.end())
            {
                std::error_code ec;
                has = globals().hasPng.emplace(identity, !folder.empty() && (std::filesystem::exists(path + ".dds", ec) ||
                                                                             std::filesystem::exists(path + ".png", ec))).first;
            }
            if (!has->second)
            {
                r.none = true;
                return nullptr;
            }
            loading = true;
            if (globals().running >= kWorkers)
                return nullptr; // asked again at a later present
            r.busy = true;
            ++globals().running;
            Info job = info->second;
            std::thread([path, job, source]
                        {
                            bozo::render::lowerWorkerPriority();
                            TexturePtr copy = make(path, job, source);
                            std::lock_guard<std::mutex> hold(globals().mutex);
                            --globals().running;
                            Result &r = globals().results[source.get()];
                            if (r.source.lock() != source)
                                return;
                            r.busy = false;
                            r.copy = copy;
                            r.none = !copy;
                            r.bytes = copy ? bozo::render::textureBytes(*copy) : 0u;
                            globals().bytes += r.bytes;
                            if (copy && ++globals().made <= 20u)
                                sc3::log::printf("[sc3:recolour] %016llx: its HD texture recoloured (%ux%u)\n",
                                             static_cast<unsigned long long>(bozo::render::textureIdentity(*job.base)), copy->width, copy->height);
                            trim();
                        })
                .detach();
            return nullptr;
        }
    }

    void note(const TexturePtr &recoloured, const TexturePtr &base, const uint32_t *from, const uint32_t *to, uint32_t entries)
    {
        if (!recoloured || !base || recoloured->width != base->width || recoloured->height != base->height || entries == 0u)
            return;
        std::lock_guard<std::mutex> lock(globals().mutex);
        if (globals().infos.size() > 20000u)
            for (auto it = globals().infos.begin(); it != globals().infos.end();)
                it = it->second.source.expired() ? globals().infos.erase(it) : std::next(it);
        if (globals().results.size() > 20000u) // the dead ones (their texture gone, no worker on them)
        {
            for (auto it = globals().results.begin(); it != globals().results.end();)
                if (it->second.source.expired() && !it->second.busy)
                {
                    globals().bytes -= it->second.bytes;
                    it = globals().results.erase(it);
                }
                else
                    ++it;
        }
        Info &info = globals().infos[recoloured.get()];
        if (info.source.lock() != recoloured || info.base != base)
            info.identified = false;
        info.source = recoloured;
        info.base = base;
        info.from.assign(from, from + entries);
        info.to.assign(to, to + entries);
    }

    void install()
    {
        bozo::render::TextureReplacements::instance().setDerived(&derived);
    }
}
