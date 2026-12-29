#pragma once

#include "sc3_global_record.h"
#include "sc3_region.h"

#include <bit>

namespace sc3::memory
{
    struct FrameLists
    {
        uint64_t groups;
        uint32_t layerBase, signals;
        uint8_t reserved1[0x60 - 0x10];
        uint32_t limits[4];
        uint8_t reserved2[6];
        uint16_t overflow;

        void markBucket(uint32_t bucket)
        {
            const uint32_t group = (layerBase + bucket) >> 7;
            groups |= uint64_t{1} << (group & 63u);
        }
    };

    struct RendererState
    {
        uint32_t off, reserved1, gifListCursor;
        uint8_t reserved2[0x1c - 0x0c];
        uint32_t listQuadwords;
        uint8_t reserved3[0x2c - 0x20];
        uint32_t chainQuadwords, chainAt, scaleBits, building;
        uint8_t reserved4[0x50 - 0x3c];
        uint32_t layerBuckets, table;
        uint8_t reserved5[0x62 - 0x58];
        int16_t layers;
        uint32_t bucketsPerLayer, used[4];
        uint8_t reserved6[0x80 - 0x78];
        uint16_t submitted, finished;
        uint8_t reserved7[8];
        uint32_t vif;
        uint16_t pending;
        uint8_t signalsA, signalsB, reserved8[2], countsA[2], countsB[2];

        float scale() const { return std::bit_cast<float>(scaleBits); }

        uint32_t reserveChain(uint32_t quadwords)
        {
            const uint32_t destination = (chainAt - quadwords * 16u) & ~0x7fu;
            chainQuadwords += (chainAt - destination) >> 4;
            chainAt = destination;
            return destination;
        }

        bool overBudget(const FrameLists &lists) const
        {
            for (unsigned i = 0; i < 4; ++i)
                if (used[i] > lists.limits[i])
                    return true;
            return lists.overflow != 0;
        }

        bool spriteWouldOverflow() const
        {
            return static_cast<int32_t>(chainQuadwords + listQuadwords + 0x64u) > 0x895c;
        }

        int64_t layerOffset() const { return (static_cast<int64_t>(layerBuckets) - table) / 16; }
    };

    static_assert(addr::BucketMask + offsetof(FrameLists, layerBase) == addr::BucketMaskBase);
    static_assert(addr::BucketMask + offsetof(FrameLists, signals) == addr::Signals);
    static_assert(addr::BucketMask + offsetof(FrameLists, limits) == addr::FrameLists + 0x28);
    static_assert(addr::BucketMask + offsetof(FrameLists, overflow) == addr::FrameLists + 0x3e);
    static_assert(addr::Renderer + offsetof(RendererState, gifListCursor) == addr::GifListCursor);
    static_assert(offsetof(RendererState, chainQuadwords) == 0x2c);
    static_assert(offsetof(RendererState, layerBuckets) == 0x50);
    static_assert(offsetof(RendererState, used) == 0x68);
    static_assert(offsetof(RendererState, submitted) == 0x80);
    static_assert(offsetof(RendererState, countsB) == 0x98);

    template <class Byte>
    inline auto &rendererState(Byte *ram)
    {
        return globalRecord<RendererState, addr::Renderer>(ram);
    }

    template <class Byte>
    inline auto &frameLists(Byte *ram)
    {
        return globalRecord<FrameLists, addr::BucketMask>(ram);
    }

    struct SignalCounts
    {
        uint8_t a, b;
    };

    inline SignalCounts frameSignals(const uint8_t *ram)
    {
        const auto &state = rendererState(ram);
        const uint32_t index = state.building ^ 1u;
        if (index < 2)
            return {state.countsA[index], state.countsB[index]};
        const uint32_t base = addr::Renderer + index;
        return {load<uint8_t>(ram, base + uint32_t(offsetof(RendererState, countsA))),
                load<uint8_t>(ram, base + uint32_t(offsetof(RendererState, countsB)))};
    }
}
