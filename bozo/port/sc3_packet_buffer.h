#pragma once

#include "bozo/runtime.h"

#include <cstddef>
#include <cstring>

namespace sc3::packet
{
    struct PacketBuffer
    {
        uint32_t writeAt, half, bases[2], fixedArea, halfOffset, halfSize, fixedSize;

        int32_t begin(uint32_t requested)
        {
            const uint32_t size = (requested + 15u) & ~15u;
            if (size == halfSize)
                return 0;
            if (size > (bozo::kScratchpadBytes - 0x80u) / 2)
                return -1;
            halfSize = size;
            halfOffset = bozo::kScratchpadBytes - 2 * size;
            fixedSize = halfOffset - 0x80u;
            fixedArea = fixedSize ? bozo::kScratchpadBase + 0x80u : 0u;
            half = 0;
            bases[0] = bozo::kScratchpadBase + halfOffset;
            bases[1] = bases[0] + size;
            writeAt = bases[0];
            return 0;
        }

        template <class Read>
        void flip(Read read)
        {
            half ^= 1u;
            writeAt = half < 2 ? bases[half] : read(uint32_t(offsetof(PacketBuffer, bases)) + half * 4u);
        }
    };

    static_assert(sizeof(PacketBuffer) == 0x20);

    inline PacketBuffer &buffer(uint8_t *scratchpad)
    {
        return *reinterpret_cast<PacketBuffer *>(scratchpad);
    }

    inline void flipBuffer(uint8_t *scratchpad)
    {
        buffer(scratchpad).flip([scratchpad](uint32_t offset) {
            uint32_t value;
            std::memcpy(&value, scratchpad + (offset & (bozo::kScratchpadBytes - 1)), sizeof(value));
            return value;
        });
    }
}
