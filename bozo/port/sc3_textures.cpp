// SC3's texture pack at the game's per-part hooks: which upload lists the frame being built has CALLed, from the game's own
// command list, and where the game read them from ROOT.OLK. Nothing is uploaded: a part's draw takes its texture from here.
#include "sc3_draw.h"
#include "sc3_meshes.h"
#include "sc3_textures.h"
#include "sc3_texture_dump.h"

#include "bozo/render/texture_replace.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace sc3::textures
{
    namespace
    {
        constexpr uint32_t kModelCopyMin = 0x1000u;
        constexpr uint32_t kSector = 2048u;

        struct Group
        {
            const TextureKeys::Entry *entry = nullptr;
            uint32_t target = 0;
            uint32_t vifList = 0;
            TextureKeys::GameData game;
        };

        struct Read
        {
            uint32_t end = 0;
            uint64_t olk = 0;
        };

        std::optional<TextureKeys> g_packOwner{std::in_place};
        TextureKeys &g_pack = *g_packOwner;
        bool g_ready = false;
        uint8_t *g_rdram = nullptr;
        int64_t g_olkLbn = -1;
        uint32_t g_requestDest = 0, g_requestPos = 0;
        bool g_requestPending = false;
        std::map<uint32_t, Read> g_reads;
        std::vector<Group> g_building;
        uint64_t g_frames = 0;
        uint64_t g_calls = 0, g_packed = 0, g_inModels = 0;
        std::map<uint32_t, uint64_t> g_unknownCalls;

        void io(bozo::state::Archive &a, Read &read) { bozo::state::fields(a, read.end, read.olk); }

        uint32_t peek32(uint32_t address)
        {
            uint32_t value = 0;
            std::memcpy(&value, g_rdram + (address & 0x01FFFFFFu & ~3u), 4);
            return value;
        }

        // A target no read covers, in a model the mesh side found where the game put it (a copy of a loaded leaf's model,
        // made at character select and in creation: the mesh side binds those).
        const TextureKeys::Entry *entryInModel(uint32_t address, TextureKeys::GameData *game)
        {
            uint64_t olk = 0, leaf = 0;
            uint32_t lo = 0, hi = 0;
            if (!meshes::leafBytesAt(address, olk, lo, hi))
                return nullptr;
            const TextureKeys::Entry *entry = g_pack.entryAt(olk, &leaf);
            if (entry && game)
            {
                game->rdram = g_rdram;
                game->leaf = address - static_cast<uint32_t>(olk - leaf);
                game->lo = lo;
                game->hi = hi;
                game->frame = g_frames;
            }
            if (entry)
                ++g_inModels;
            return entry;
        }

        // The pack entry a texture CALL's target is: the ROOT.OLK bytes the game read where it sits, in a packed leaf.
        // `game` gets where the game holds that leaf: the reads around it that continue it in RDRAM and in ROOT.OLK.
        const TextureKeys::Entry *entryAt(uint32_t address, TextureKeys::GameData *game = nullptr)
        {
            auto read = g_reads.upper_bound(address);
            if (read == g_reads.begin() || address >= std::prev(read)->second.end)
                return entryInModel(address, game);
            --read;
            const uint64_t olk = read->second.olk + (address - read->first);
            uint64_t leaf = 0;
            const TextureKeys::Entry *entry = g_pack.entryAt(olk, &leaf);
            if (!entry)
                return entryInModel(address, game); // what was read there may have been overwritten since
            if (game)
            {
                game->rdram = g_rdram;
                game->leaf = address - static_cast<uint32_t>(olk - leaf);
                game->lo = read->first;
                game->hi = read->second.end;
                game->frame = g_frames;
                for (auto before = read; before != g_reads.begin();)
                {
                    const auto prev = std::prev(before);
                    if (prev->second.end != before->first || prev->second.olk + (before->first - prev->first) != before->second.olk)
                        break;
                    game->lo = prev->first;
                    before = prev;
                }
                for (auto after = std::next(read), last = read; after != g_reads.end(); last = after++)
                {
                    if (last->second.end != after->first || last->second.olk + (after->first - last->first) != after->second.olk)
                        break;
                    game->hi = after->second.end;
                }
            }
            return entry;
        }

        void noteRead(uint32_t buffer, uint32_t end, uint64_t olk)
        {
            auto it = g_reads.lower_bound(buffer);
            if (it != g_reads.begin() && std::prev(it)->second.end > buffer)
                --it;
            while (it != g_reads.end() && it->first < end)
                it = g_reads.erase(it);
            g_reads[buffer] = Read{end, olk};
        }

        uint32_t callTarget(R5900Context *ctx, uint32_t ra)
        {
            const uint32_t command = getRegU32(ctx, 20);
            if (ra == addr::TextureCall)
                return peek32(command - 8u);
            if (ra == addr::TextureCallOt)
                return peek32(command - 4u);
            const uint32_t table = peek32(command + 4u);
            const uint32_t frame = peek32(peek32(command + 8u));
            return peek32(table + static_cast<uint32_t>(fp::ps2FpuCvtWS(fp::flt(frame))) * 4u);
        }

        void noteCall(R5900Context *ctx, uint32_t ra)
        {
            const uint32_t target = callTarget(ctx, ra);
            Group group;
            group.target = target;
            group.vifList = ot::selectedVif(g_rdram);
            group.entry = entryAt(target, &group.game);
            g_building.push_back(group);
            ++g_calls;
            if (group.entry)
                ++g_packed;
            else
                ++g_unknownCalls[target];
        }

        // 0x10F808: a texture CALL appended to the GIF list by 0x104AF0's commands 2 and 20.
        void gifPacketClose(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            g_rdram = rdram;
            const uint32_t ra = getRegU32(ctx, 31);
            if (ra == addr::TextureCall || ra == addr::AnimatedTextureCall)
                noteCall(ctx, ra);
            fn::GifPacketClose(rdram, ctx, runtime);
        }
    }

    bool ready() { return g_ready; }

    void noteDepthLink(R5900Context *ctx)
    {
        const uint32_t ra = getRegU32(ctx, 31);
        if (g_ready && (ra == addr::TextureCallOt || ra == addr::AnimatedTextureCallOt))
            noteCall(ctx, ra);
    }

    void noteRequest(R5900Context *ctx)
    {
        if (getRegU32(ctx, 5) == 1u && g_olkLbn < 0)
        {
            g_requestDest = getRegU32(ctx, 8);
            g_requestPos = getRegU32(ctx, 6);
            g_requestPending = true;
        }
    }

    void noteReadBefore(uint8_t *rdram, R5900Context *ctx)
    {
        g_rdram = rdram;
        const uint32_t lbn = getRegU32(ctx, 4), sectors = getRegU32(ctx, 5), buffer = getRegU32(ctx, 6) & kRamMask;
        if (g_olkLbn < 0 && g_requestPending && buffer == (g_requestDest & kRamMask) && (g_requestPos % kSector) == 0u)
            g_olkLbn = static_cast<int64_t>(lbn) - g_requestPos / kSector;
        if (g_olkLbn >= 0 && lbn >= g_olkLbn && sectors != 0u)
            noteRead(buffer, buffer + sectors * kSector, static_cast<uint64_t>(lbn - g_olkLbn) * kSector);
    }

    void noteCopy(uint8_t *rdram, R5900Context *ctx)
    {
        g_rdram = rdram;
        const uint32_t to = getRegU32(ctx, 4) & kRamMask, from = getRegU32(ctx, 5) & kRamMask, size = getRegU32(ctx, 6);
        if (size >= kModelCopyMin && size < 0x2000000u)
        {
            // The copied bytes may span several reads that continue each other in RDRAM and in ROOT.OLK (the game reads a
            // file in pieces), and a model's copy may be rounded up past what was read (character select's and creation's
            // parts, as the mesh side's copies): the copy is the file's bytes from the first read on, as far as they go.
            auto read = g_reads.upper_bound(from);
            if (read == g_reads.begin() || from >= (--read)->second.end)
                return;
            const uint64_t olk = read->second.olk + (from - read->first);
            auto last = read;
            while (from + size > last->second.end)
            {
                const auto next = std::next(last);
                if (next == g_reads.end() || next->first != last->second.end ||
                    next->second.olk != last->second.olk + (last->second.end - last->first))
                    break;
                last = next;
            }
            const uint32_t kept = std::min(size, last->second.end - from);
            noteRead(to, to + kept, olk);
        }
    }

    void frameDone()
    {
        if (!g_ready)
            return;
        g_building.clear();
        if (++g_frames % 250u != 0u)
            return;
        statsLine("[sc3:textures] 250 frames: %llu upload lists called, %llu in the pack (%llu found in models the mesh side bound), %zu not;\n",
                  static_cast<unsigned long long>(g_calls), static_cast<unsigned long long>(g_packed), static_cast<unsigned long long>(g_inModels),
                  g_unknownCalls.size());
        // Each list not in the pack: its address, calls, and where the reads put it (the ROOT.OLK byte the game read there
        // and the pack's nearest leaf), or that no read covers it.
        for (const auto &[target, calls] : g_unknownCalls)
        {
            auto read = g_reads.upper_bound(target);
            if (read != g_reads.begin() && target < (--read)->second.end)
            {
                const uint64_t olk = read->second.olk + (target - read->first);
                uint64_t leaf = 0;
                const bool packed = g_pack.entryAt(olk, &leaf) != nullptr;
                statsLine("[sc3:textures]   not in the pack: list %#x x%llu, read from ROOT.OLK %#llx (read %#x..%#x from %#llx)%s\n", target,
                          static_cast<unsigned long long>(calls), static_cast<unsigned long long>(olk), read->first, read->second.end,
                          static_cast<unsigned long long>(read->second.olk), packed ? " in a packed leaf" : "");
            }
            else
            {
                // Where its first 64 bytes also are in a buffer the game read from ROOT.OLK (copied by a way the reads above
                // do not follow), and the bytes themselves, once a list.
                static std::map<uint32_t, bool> told;
                std::string where;
                if (g_rdram && !told[target])
                {
                    told[target] = true;
                    const uint8_t *probe = g_rdram + (target & 0x01FFFFFFu);
                    for (const auto &[begin, r] : g_reads)
                    {
                        const uint8_t *from = g_rdram + (begin & 0x01FFFFFFu);
                        const size_t bytes = r.end > begin ? r.end - begin : 0u;
                        for (size_t at = 0; bytes >= 64u && at + 64u <= bytes; at += 16u)
                            if (std::memcmp(from + at, probe, 64) == 0 && (begin + at) != target)
                            {
                                char item[96];
                                std::snprintf(item, sizeof(item), " also at %#x = ROOT.OLK %#llx;", static_cast<unsigned>(begin + at),
                                              static_cast<unsigned long long>(r.olk + at));
                                where += item;
                                break;
                            }
                    }
                    where += " bytes";
                    for (int i = 0; i < 64; i += 4)
                    {
                        char word[12];
                        uint32_t w = 0;
                        std::memcpy(&w, probe + i, 4);
                        std::snprintf(word, sizeof(word), " %08x", w);
                        where += word;
                    }
                }
                statsLine("[sc3:textures]   not in the pack: list %#x x%llu, no disc read there%s\n", target, static_cast<unsigned long long>(calls),
                          where.c_str());
            }
        }
        g_calls = g_packed = g_inModels = 0;
        g_unknownCalls.clear();
    }

    // Two CALLed lists can fill the same GS pages, one for the parts of each VIF1 list.
    TexturePtr atHook(uint64_t tex0, uint32_t width, uint32_t height, uint32_t part)
    {
        const uint32_t list = g_rdram ? ot::selectedVif(g_rdram) : 0u;
        for (const bool ownOnly : {true, false})
        {
            if (ownOnly && part == 0u)
                continue;
            for (const bool sameList : {true, false})
                for (size_t g = g_building.size(); g-- > 0;)
                {
                    Group &group = g_building[g];
                    if (!group.entry || (ownOnly && (part < group.game.lo || part >= group.game.hi)) || (sameList && group.vifList != list))
                        continue;
                    if (TexturePtr texture = g_pack.texture(*group.entry, tex0, width, height, &group.game))
                        return texture;
                }
        }
        return nullptr;
    }

    void state(bozo::state::Archive &a, uint8_t *rdram)
    {
        bozo::state::fields(a, g_olkLbn, g_requestDest, g_requestPos, g_requestPending, g_reads, g_frames);
        if (!a.loading())
            return;
        g_rdram = rdram;
        g_building.clear();
        if (g_packOwner)
            g_pack.forgetLive();
    }

    void install(Registry &runtime)
    {
        if (g_ready)
            return;
        // SC3_TEXTURE_CACHE_GB=<n>: the texture replacements kept decoded in memory, up to n GB (BozoEngine keeps 512 MB and
        // reads again from the disk a replacement it dropped). Taken only as replacements are loaded.
        if (const char *cache = std::getenv("SC3_TEXTURE_CACHE_GB"); cache && *cache)
        {
            const double gb = std::atof(cache);
            if (gb > 0.0)
            {
                bozo::render::TextureReplacements::instance().setBudget(static_cast<size_t>(gb * 1024.0 * 1024.0 * 1024.0));
                std::fprintf(stderr, "[sc3:textures] texture replacements kept in memory up to %.1f GB\n", gb);
            }
        }
        const char *path = std::getenv("SC3_TEXTURE_PACK");
        if (!path || !*path)
        {
            std::fprintf(stderr, "[sc3:textures] no SC3_TEXTURE_PACK\n");
            return;
        }
        if (!g_pack.open(path))
            return;
        std::fprintf(stderr, "[sc3:textures] %s, %zu upload lists, %zu entries, %zu records\n", path, g_pack.lists(), g_pack.entries(), g_pack.records());
        g_ready = true;
        runtime.registerFunction(addr::GifPacketClose, &gifPacketClose);
        texture_dump::startExport("the 3D texture pack", "3d", [] { g_pack.exportAll(); });
    }

    void shutdown()
    {
        texture_dump::stopExports();
        g_ready = false;
        g_building.clear();
        g_packOwner.reset();
    }
}
