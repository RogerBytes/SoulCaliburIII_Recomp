// SC3's texture pack at the game's per-part hooks: which upload lists the frame being built has CALLed, from the game's own
// command list, and where the game read them from ROOT.OLK. Nothing is uploaded: a part's draw takes its texture from here.
#include "sc3_draw.h"
#include "sc3_meshes.h"
#include "sc3_textures.h"
#include "sc3_texture_dump.h"

#include "bozo/render/texture_replace.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <map>
#include <optional>
#include <string>
#include <tuple>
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

        // ---- a texture no pack key selects, read from the game's own upload list in RDRAM

        // An image transfer of a CALLed list: where it went in GS memory and its texels where the list has them in RDRAM.
        struct Transfer
        {
            uint32_t dbp = 0, dbw = 0, dpsm = 0, dsx = 0, dsy = 0, w = 0, h = 0;
            uint32_t address = 0, bytes = 0;
        };
        struct Uploads
        {
            uint64_t frame = ~0ull;
            std::vector<Transfer> transfers;
        };
        std::map<uint32_t, Uploads> g_uploads;
        struct FromRam
        {
            uint32_t crc = 0;
            uint64_t failed = ~0ull, seen = ~0ull;
            TexturePtr texture;
        };
        std::map<std::tuple<uint64_t, uint32_t, uint32_t>, FromRam> g_fromRam;

        uint32_t crc32(uint32_t crc, const uint8_t *data, size_t size)
        {
            crc = ~crc;
            for (size_t i = 0; i < size; ++i)
            {
                crc ^= data[i];
                for (int k = 0; k < 8; ++k)
                    crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
            }
            return ~crc;
        }

        bool inRam(uint32_t address, uint32_t bytes) { return (address & 0xF0000000u) == 0u && (address & 0x01FFFFFFu) + bytes <= 0x02000000u; }

        // The list's image transfers, its GIF data followed as the DMA channel sends it from `start` (CALLed: its RET with
        // nothing on the stack ends it; CNT, REF, NEXT, CALL, RET, END as the channel). Read once a frame, nothing copied.
        const Uploads &uploadsAt(uint32_t start)
        {
            Uploads &u = g_uploads[start];
            if (u.frame == g_frames)
                return u;
            u.frame = g_frames;
            u.transfers.clear();
            // The GIF data's pieces in RDRAM, in order.
            struct Piece
            {
                uint32_t address, bytes;
            };
            std::vector<Piece> pieces;
            const auto take = [&](uint32_t address, uint32_t qwc)
            {
                if (!inRam(address, qwc * 16u))
                    return false;
                if (qwc)
                    pieces.push_back({address & 0x01FFFFF0u, qwc * 16u});
                return true;
            };
            uint32_t q = start & 0x01FFFFF0u, stack[2] = {}, depth = 0;
            bool ended = false;
            for (uint32_t n = 0; n < 4096u && !ended; ++n)
            {
                if (!inRam(q, 16u))
                    break;
                const uint32_t lo = peek32(q), hi = peek32(q + 4u);
                const uint32_t qwc = lo & 0xFFFFu, id = (lo >> 28) & 7u, address = hi & 0x7FFFFFF0u;
                bool ok = true;
                switch (id)
                {
                case 1: ok = take(q + 16u, qwc), q += 16u + qwc * 16u; break; // CNT
                case 3:
                case 4: ok = take(address, qwc), q += 16u; break;             // REF, REFS
                case 0: ok = take(address, qwc), ended = true; break;         // REFE
                case 2: ok = take(q + 16u, qwc), q = address; break;          // NEXT
                case 5:                                                       // CALL
                    ok = take(q + 16u, qwc) && depth < 2u;
                    if (ok)
                        stack[depth++] = q + 16u + qwc * 16u, q = address;
                    break;
                case 6:                                                       // RET
                    ok = take(q + 16u, qwc);
                    if (depth == 0u)
                        ended = true;
                    else
                        q = stack[--depth];
                    break;
                default: ok = take(q + 16u, qwc), ended = true; break;       // END
                }
                if (!ok)
                    break;
            }
            // The GIF tags across the pieces: A+D for BITBLTBUF..TRXDIR, IMAGE for the texels (kept where one piece holds
            // them whole).
            uint64_t regs[4] = {};
            size_t piece = 0;
            uint32_t at = 0; // in pieces[piece]
            const auto next = [&](uint64_t &a, uint64_t &b)
            {
                while (piece < pieces.size() && at >= pieces[piece].bytes)
                    ++piece, at = 0;
                if (piece >= pieces.size())
                    return false;
                std::memcpy(&a, g_rdram + pieces[piece].address + at, 8);
                std::memcpy(&b, g_rdram + pieces[piece].address + at + 8u, 8);
                at += 16u;
                return true;
            };
            uint64_t tag, tagHi;
            while (next(tag, tagHi))
            {
                const uint32_t nloop = static_cast<uint32_t>(tag & 0x7FFFu), flg = static_cast<uint32_t>((tag >> 58) & 3u);
                const uint32_t nreg = static_cast<uint32_t>((tag >> 60) & 0xFu);
                if (flg == 0u && nreg == 1u && (tagHi & 0xFu) == 0xEu)
                {
                    uint64_t value, reg;
                    for (uint32_t i = 0; i < nloop && next(value, reg); ++i)
                        if ((reg & 0xFFu) >= 0x50u && (reg & 0xFFu) <= 0x53u)
                            regs[(reg & 0xFFu) - 0x50u] = value;
                }
                else if (flg == 2u)
                {
                    while (piece < pieces.size() && at >= pieces[piece].bytes)
                        ++piece, at = 0;
                    Transfer t;
                    t.dbp = static_cast<uint32_t>((regs[0] >> 32) & 0x3FFFu), t.dbw = static_cast<uint32_t>((regs[0] >> 48) & 0x3Fu);
                    t.dpsm = static_cast<uint32_t>((regs[0] >> 56) & 0x3Fu);
                    t.dsx = static_cast<uint32_t>((regs[1] >> 32) & 0x7FFu), t.dsy = static_cast<uint32_t>((regs[1] >> 48) & 0x7FFu);
                    t.w = static_cast<uint32_t>(regs[2] & 0xFFFu), t.h = static_cast<uint32_t>((regs[2] >> 32) & 0xFFFu);
                    if (piece < pieces.size() && (regs[3] & 3u) == 0u && pieces[piece].bytes - at >= nloop * 16u)
                    {
                        t.address = pieces[piece].address + at;
                        t.bytes = nloop * 16u;
                        u.transfers.push_back(t);
                    }
                    // Past the texels.
                    for (uint32_t left = nloop * 16u; left > 0u && piece < pieces.size();)
                    {
                        const uint32_t step = std::min(left, pieces[piece].bytes - at);
                        at += step, left -= step;
                        while (piece < pieces.size() && at >= pieces[piece].bytes)
                            ++piece, at = 0;
                    }
                }
                else
                    break; // PACKED other than A+D, REGLIST: not an upload list
            }
            return u;
        }

        // The texture TEX0 selects where one transfer wrote it whole from its corner (same base, width and format: the
        // GS's own arrangement undone by reading it back the way it was written) and its CLUT another (CT32, from its
        // corner). T4, T8 and CT32 only; anything else: null.
        TexturePtr fromUploads(uint32_t target, uint64_t tex0, uint32_t width, uint32_t height)
        {
            const uint32_t tbp = static_cast<uint32_t>(tex0 & 0x3FFFu), tbw = static_cast<uint32_t>((tex0 >> 14) & 0x3Fu);
            const uint32_t psm = static_cast<uint32_t>((tex0 >> 20) & 0x3Fu), cbp = static_cast<uint32_t>((tex0 >> 37) & 0x3FFFu);
            const uint32_t cpsm = static_cast<uint32_t>((tex0 >> 51) & 0xFu);
            if ((psm != 0x00u && psm != 0x13u && psm != 0x14u) || width == 0u || height == 0u || width > 1024u || height > 1024u)
                return nullptr;
            const Uploads &u = uploadsAt(target);
            const Transfer *texels = nullptr, *clut = nullptr;
            for (const Transfer &t : u.transfers)
            {
                if (t.dbp == tbp && t.dpsm == psm && t.dbw == tbw && t.dsx == 0u && t.dsy == 0u && t.w >= width && t.h >= height)
                    texels = &t;
                if (psm != 0x00u && t.dbp == cbp && t.dpsm == 0x00u && t.dsx == 0u && t.dsy == 0u)
                    clut = &t;
            }
            if (!texels || (psm != 0x00u && (!clut || cpsm != 0x00u)))
                return nullptr;
            const uint32_t bits = psm == 0x00u ? 32u : psm == 0x13u ? 8u : 4u;
            if (static_cast<size_t>(texels->w) * height * bits / 8u > texels->bytes)
                return nullptr;
            const uint8_t *data = g_rdram + texels->address;
            const size_t texelBytes = (static_cast<size_t>(texels->w) * height * bits + 7u) / 8u;
            uint32_t crc = crc32(0u, data, texelBytes);
            if (clut)
                crc = crc32(crc, g_rdram + clut->address, clut->bytes);
            FromRam &kept = g_fromRam[{tex0, width, height}];
            if (kept.texture && kept.crc == crc)
                return kept.texture;
            uint32_t palette[256] = {};
            if (clut)
            {
                const uint8_t *colours = g_rdram + clut->address;
                for (uint32_t e = 0; e < (bits == 4u ? 16u : 256u); ++e)
                {
                    // CSM1: T4's 16 colours two rows of 8, T8's 256 sixteen rows of 16 with index bits 3 and 4 swapped.
                    const uint32_t s = bits == 4u ? e : (e & ~0x18u) | ((e & 0x08u) << 1) | ((e & 0x10u) >> 1);
                    const uint32_t x = bits == 4u ? (s & 7u) : (s & 15u), y = bits == 4u ? (s >> 3) : (s >> 4);
                    const size_t at = (static_cast<size_t>(y) * clut->w + x) * 4u;
                    if (x < clut->w && y < clut->h && at + 4u <= clut->bytes)
                        std::memcpy(&palette[e], colours + at, 4);
                }
            }
            auto image = std::make_shared<bozo::render::Texture>();
            image->width = width;
            image->height = height;
            image->asset = true;
            image->rgba.resize(static_cast<size_t>(width) * height);
            for (uint32_t y = 0; y < height; ++y)
                for (uint32_t x = 0; x < width; ++x)
                {
                    const size_t i = static_cast<size_t>(y) * texels->w + x;
                    uint32_t c;
                    if (bits == 32u)
                        std::memcpy(&c, data + i * 4u, 4);
                    else if (bits == 8u)
                        c = palette[data[i]];
                    else
                        c = palette[(data[i >> 1] >> ((i & 1u) * 4u)) & 0xFu];
                    image->rgba[static_cast<size_t>(y) * width + x] = c;
                }
            uint64_t id = (static_cast<uint64_t>(crc) << 32) ^ (tex0 & 0xFFFFFFFFull) ^ (static_cast<uint64_t>(width) << 20) ^ height;
            id = (id ^ (id >> 30)) * 0xBF58476D1CE4E5B9ull;
            id = (id ^ (id >> 27)) * 0x94D049BB133111EBull;
            image->key = (id ^ (id >> 31)) | (1ull << 63) | (1ull << 61);
            texture_dump::write(*image);
            texture_dump::checkHd(*image, "3d");
            if (!kept.texture)
            {
                std::fprintf(stderr, "[sc3:textures] tex0 %#llx %ux%u not in the pack: read from the game's upload list %#x in RAM\n",
                             static_cast<unsigned long long>(tex0), width, height, target);
            }
            kept.crc = crc;
            kept.texture = image;
            return image;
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
            auto read = g_reads.upper_bound(from);
            if (read != g_reads.begin() && from + size <= (--read)->second.end)
                noteRead(to, to + size, read->second.olk + (from - read->first));
        }
    }

    void frameDone()
    {
        if (!g_ready)
            return;
        g_building.clear();
        if ((g_frames + 1u) % 600u == 0u)
            g_uploads.clear();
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
                    const auto began = std::chrono::steady_clock::now();
                    TexturePtr texture = g_pack.texture(*group.entry, tex0, width, height, &group.game);
                    const double took = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - began).count();
                    loads::addTime(loads::Work::TextureDecode, took);
                    if (took >= 15.0) // diagnostic: a slow texture decode on the game's thread is a hitch
                        std::fprintf(stderr, "[sc3:slow] texture %#llx %ux%u from the pack: %.1f ms\n", static_cast<unsigned long long>(tex0), width, height, took);
                    if (texture)
                        return texture;
                }
        }
        // No pack key selects it (a list the pack does not have, or a texture its list feeds that no material of the
        // list's own model selects): read from the game's upload data, the latest group of the part's VIF1 list first.
        // Not found there either: not looked for again for a second.
        if (!g_rdram)
            return nullptr;
        FromRam &kept = g_fromRam[{tex0, width, height}];
        if (kept.failed != ~0ull && g_frames - kept.failed < 60u)
            return nullptr;
        if (kept.texture && kept.seen == g_frames)
            return kept.texture;
        for (const bool sameList : {true, false})
            for (size_t g = g_building.size(); g-- > 0;)
            {
                const Group &group = g_building[g];
                if (sameList && group.vifList != list)
                    continue;
                if (TexturePtr texture = fromUploads(group.target, tex0, width, height))
                {
                    kept.failed = ~0ull;
                    kept.seen = g_frames;
                    return texture;
                }
            }
        kept.failed = g_frames;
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
