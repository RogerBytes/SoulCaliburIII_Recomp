// The renderer's scratchpad packets: begin 0x10F4B8 and the closes that move a finished packet to the chain area in RAM
// and link it into the ordering table. The game reads those bytes back, so the move stays, as a plain copy.
#include "sc3_port.h"
#include "sc3_scratchpad.h"
#include "sc3_renderer.h"
#include "sc3_packet_buffer.h"

namespace sc3::packet
{
    namespace
    {
        constexpr uint32_t kRefTag = 0x20000000u;
        constexpr uint32_t kOtBuckets = 0x2000u;
        constexpr uint32_t kOne = 0x3F800000u;
        constexpr uint32_t kDepthToOt = 0x3DF5C28Fu;
        constexpr uint32_t kDepthMax = 0x41480000u;

        struct Guest
        {
            uint8_t *rdram;
            R5900Context *ctx;
            PS2Runtime *rt;

            PacketBuffer &packet() const { return buffer(rt->memory.scratchpad()); }
            uint32_t lw(uint32_t address) const { return bozo::load<uint32_t>(rdram, ctx, rt, address); }
            void sw(uint32_t address, uint32_t value) const { bozo::store<uint32_t>(rdram, ctx, rt, address, value); }
        };

        void flipHalf(const Guest &g)
        {
            g.packet().flip([&g](uint32_t offset) { return g.lw(bozo::kScratchpadBase + offset); });
        }

        void linkIntoBucket(const Guest &g, uint32_t bucket, uint32_t tagAt, uint32_t tagWord, uint32_t from,
                            uint32_t quadwords, bool clearTag)
        {
            const uint32_t entry = memory::rendererState(g.rdram).layerBuckets + bucket * 16u;
            memory::frameLists(g.rdram).markBucket(bucket);
            const uint32_t destination = memory::rendererState(g.rdram).reserveChain(quadwords);
            const uint32_t next = g.lw(entry + 4u);
            if (clearTag)
            {
                const uint8_t zero[16] = {};
                bozo::store128(g.rdram, g.ctx, g.rt, tagAt, zero);
            }
            g.sw(tagAt + 4u, next);
            g.sw(tagAt, tagWord | kRefTag);
            g.sw(entry + 4u, destination);
            copyScratchpad(g.rt, destination, from, quadwords, false);
        }

        void returnToCaller(R5900Context *ctx) { ctx->pc = getRegU32(ctx, 31); }

        void begin(uint8_t *, R5900Context *ctx, PS2Runtime *rt)
        {
            setReturnS32(ctx, buffer(rt->memory.scratchpad()).begin(getRegU32(ctx, 4)));
            returnToCaller(ctx);
        }

        void closeAtEnd(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
        {
            const Guest g{rdram, ctx, rt};
            uint32_t destination = 0;
            if (memory::rendererState(g.rdram).off == 0u)
            {
                const uint32_t start = g.packet().writeAt;
                const uint32_t quadwords = (getRegU32(ctx, 4) - start) >> 4;
                destination = memory::rendererState(g.rdram).reserveChain(quadwords);
                copyScratchpad(rt, destination, start, quadwords, false);
                flipHalf(g);
            }
            setReturnU32(ctx, destination);
            returnToCaller(ctx);
        }

        void criFromScratchpad(uint8_t *, R5900Context *ctx, PS2Runtime *rt)
        {
            const int32_t size = getRegS32(ctx, 5);
            copyScratchpad(rt, getRegU32(ctx, 6), getRegU32(ctx, 4), static_cast<uint32_t>((size < 0 ? size + 15 : size) >> 4), false);
            setReturnS32(ctx, 0);
            returnToCaller(ctx);
        }

        void criToScratchpad(uint8_t *, R5900Context *ctx, PS2Runtime *rt)
        {
            const int32_t size = getRegS32(ctx, 5);
            copyScratchpad(rt, getRegU32(ctx, 4), getRegU32(ctx, 6), static_cast<uint32_t>((size < 0 ? size + 15 : size) >> 4), true);
            setReturnS32(ctx, 0);
            returnToCaller(ctx);
        }
    }

    void copyScratchpad(PS2Runtime *runtime, uint32_t ram, uint32_t scratchpad, uint32_t quadwords, bool toScratchpad)
    {
        copyScratchpad(runtime->memory, ram, scratchpad, quadwords, toScratchpad);
    }

    void closeDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const Guest g{rdram, ctx, rt};
        const uint32_t depth = ctx->fu[12];
        returnToCaller(ctx);
        if (memory::rendererState(g.rdram).off != 0u || bozo::ps2f::lt(depth, 0u) || bozo::ps2f::lt(kDepthMax, depth))
            return;
        uint32_t z = bozo::fmul(ctx, depth, kDepthToOt);
        if (bozo::ps2f::lt(kOne, z))
            z = kOne;
        const uint32_t bucket = bozo::ps2f::toInt(bozo::fmul(ctx, z, memory::rendererState(g.rdram).scaleBits));
        if (bucket >= kOtBuckets)
            return;
        const uint32_t start = g.packet().writeAt;
        linkIntoBucket(g, bucket, getRegU32(ctx, 5), getRegU32(ctx, 6), start, (getRegU32(ctx, 4) - start) >> 4, true);
        flipHalf(g);
    }

    void closeFixed(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const Guest g{rdram, ctx, rt};
        returnToCaller(ctx);
        if (memory::rendererState(g.rdram).off != 0u)
            return;
        const uint32_t z = bozo::fmul(ctx, ctx->fu[12], kDepthToOt);
        const uint32_t scale = memory::rendererState(g.rdram).scaleBits;
        const uint32_t bucket = bozo::ps2f::toInt(bozo::ps2f::lt(z, kOne) ? bozo::fmul(ctx, z, scale) : scale);
        const uint32_t start = getRegU32(ctx, 4);
        linkIntoBucket(g, bucket, getRegU32(ctx, 6), getRegU32(ctx, 7), start, (getRegU32(ctx, 5) - start) >> 4, false);
    }

    void closeLayerEnd(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const Guest g{rdram, ctx, rt};
        returnToCaller(ctx);
        if (memory::rendererState(g.rdram).off != 0u)
            return;
        const uint32_t start = g.packet().writeAt;
        linkIntoBucket(g, memory::rendererState(g.rdram).bucketsPerLayer - 1u, getRegU32(ctx, 5), getRegU32(ctx, 6), start, (getRegU32(ctx, 4) - start) >> 4, true);
        flipHalf(g);
    }

    void install(Registry &runtime)
    {
        runtime.registerFunction(addr::Begin, &begin);
        runtime.registerFunction(addr::CloseAtEnd, &closeAtEnd);
        runtime.registerFunction(addr::CloseDepth, &closeDepth);
        runtime.registerFunction(addr::CloseFixed, &closeFixed);
        runtime.registerFunction(addr::CloseLayerEnd, &closeLayerEnd);
        runtime.registerFunction(addr::CriFromScratchpad, &criFromScratchpad);
        runtime.registerFunction(addr::CriToScratchpad, &criToScratchpad);
    }
}
