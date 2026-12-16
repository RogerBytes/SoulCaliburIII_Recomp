// HD textures for the textures SC3 recolours as it plays (sc3_recolour.h).
#include "sc3_recolour.h"
#include "sc3_recolour_texels.h"

#include "bozo/render/texture_replace.h"
#include "bozo/render/worker_priority.h"

#define BCDEC_IMPLEMENTATION
#define BCDEC_STATIC
#include "third_party/bcdec.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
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
            size_t bytes = 0;
            uint64_t generation = 0;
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

        std::vector<uint32_t> decodeBc7(const Texture &replacement)
        {
            const uint32_t w = replacement.width, h = replacement.height;
            const uint32_t bw = (w + 3u) / 4u, bh = (h + 3u) / 4u;
            const auto &blocks = replacement.blocks.front();
            std::vector<uint32_t> rgba(static_cast<size_t>(w) * h);
            uint8_t texels[4 * 4 * 4];
            for (uint32_t by = 0; by < bh; ++by)
                for (uint32_t bx = 0; bx < bw; ++bx)
                {
                    bcdec_bc7(blocks.data() + (static_cast<size_t>(by) * bw + bx) * 16u, texels, 16);
                    for (uint32_t y = 0; y < 4u && by * 4u + y < h; ++y)
                        for (uint32_t x = 0; x < 4u && bx * 4u + x < w; ++x)
                            std::memcpy(&rgba[static_cast<size_t>(by * 4u + y) * w + bx * 4u + x], texels + (y * 4u + x) * 4u, 4);
                }
            return rgba;
        }

        // The base's HD picture in the game's colours, as texture_replace.cpp's load() makes a copy: levels 1..k-1
        // halved from it, level k the recoloured texture as the game decoded it, then its own levels.
        TexturePtr make(const Texture &replacement, const Info &info, const TexturePtr &source)
        {
            const uint32_t width = replacement.width, height = replacement.height;
            const Texture &base = *info.base;
            const uint32_t factor = width / base.width;
            if (factor < 2u)
                return nullptr;
            const std::vector<uint32_t> entries = usedEntries(base.rgba, info.from);
            if (entries.empty())
                return nullptr;
            auto hd = replacement.blocks.empty() ? replacement.rgba : decodeBc7(replacement);
            recolourTexels(hd, info.from, info.to, entries);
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
            auto &replacements = bozo::render::TextureReplacements::instance();
            const uint64_t generation = replacements.generation();
            if (globals().generation != generation)
            {
                globals().results.clear();
                globals().bytes = 0;
                globals().generation = generation;
            }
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
            const auto base = info->second.base;
            r.busy = true;
            lock.unlock(); // A missing base file calls derived() again.
            const auto replacement = replacements.find(base, loading);
            lock.lock();
            if (globals().generation != generation)
            {
                loading = true;
                return nullptr;
            }
            if (!replacement)
            {
                r.busy = false;
                r.none = !loading;
                return nullptr;
            }
            loading = true;
            if (globals().running >= kWorkers)
            {
                r.busy = false;
                return nullptr;
            }
            ++globals().running;
            std::thread([replacement, job = globals().infos.at(source.get()), source, generation]
                        {
                            bozo::render::lowerWorkerPriority();
                            TexturePtr copy = make(*replacement, job, source);
                            std::lock_guard<std::mutex> hold(globals().mutex);
                            --globals().running;
                            if (generation != globals().generation)
                                return;
                            Result &r = globals().results[source.get()];
                            if (r.source.lock() != source)
                                return;
                            r.busy = false;
                            r.copy = copy;
                            r.none = !copy;
                            r.bytes = copy ? bozo::render::textureBytes(*copy) : 0u;
                            globals().bytes += r.bytes;
                            if (copy && ++globals().made <= 20u)
                                std::fprintf(stderr, "[sc3:recolour] %016llx: its HD texture recoloured (%ux%u)\n",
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
