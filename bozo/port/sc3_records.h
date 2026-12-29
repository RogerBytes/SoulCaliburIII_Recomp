#pragma once

#include <cstddef>
#include <cstdint>

namespace sc3::memory
{
    constexpr uint32_t dataBase = 0x467100;
    constexpr uint32_t dataSize = 0x6556c0 - dataBase;

    struct alignas(16) FrameState
    {
        uint8_t reserved[14];
        uint8_t finished;
        uint8_t reserved1[2];
        uint8_t inlineEffects;
        uint8_t reserved2[9];
        uint8_t noPackets;
        uint8_t overBudget;
        uint8_t skipped;
        uint8_t reserved3[2];
        uint8_t shadowBlendMode;
        uint8_t remaining[39];
        uint32_t number;
        uint32_t finishCount;
    };

    constexpr uint32_t frameBase = 0x46e5c0;
    static_assert(sizeof(FrameState) == 0x50);

    struct HeapBlock
    {
        uint32_t tag, payload, arg2, arg3, arg1, previous, next, reserved;
    };
    static_assert(sizeof(HeapBlock) == 32);

    struct alignas(16) HeapState
    {
        uint32_t last, top, count, arena, capacity, allocated, begin;
        uint32_t reserved1, used, active, failOnError, kickedFrame;
        uint8_t reserved2[16];
        uint16_t flags[2];
        uint32_t counters[2], enabled, status;
        uint8_t reserved3[12];
        uint32_t ready;
        uint16_t mode;
        uint8_t reserved4[58];
        uint32_t cursor;
        uint8_t reserved5[12];

        template<class Store>
        void reset(Store store)
        {
            store(last, 0u);
            store(top, 0u);
            store(count, 0u);
            store(arena, 0u);
            store(begin, 0u);
            store(active, 0u);
            store(kickedFrame, 0u);
            store(flags[0], 0u);
            store(flags[1], 0u);
            store(counters[0], 0u);
            store(counters[1], 0u);
            store(enabled, 1u);
            store(status, 0u);
            store(ready, 1u);
            store(mode, 0u);
        }
    };

    constexpr uint32_t heapStateBase = 0x470fe0;
    static_assert(offsetof(HeapState, kickedFrame) == 0x2c);
    static_assert(offsetof(HeapState, flags) == 0x40);
    static_assert(offsetof(HeapState, ready) == 0x60);
    static_assert(offsetof(HeapState, cursor) == 0xa0);
    static_assert(sizeof(HeapState) == 0xb0);
}
