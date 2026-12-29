#pragma once

#include "sc3_memory.h"
#include "sc3_ram.h"

namespace sc3::memory
{
    class DrawData
    {
    protected:
        const uint8_t *ram;
        uint32_t base;

        DrawData(const uint8_t *ram, uint32_t base) : ram(ram), base(base) {}

        template <class T, uint32_t Alignment = sizeof(T)>
        T field(uint32_t offset) const
        {
            static_assert(Alignment && (Alignment & (Alignment - 1)) == 0);
            const uint32_t at = (base + offset) & ~(Alignment - 1u);
            if ((at & 0xf0000000u) == 0x70000000u)
                return load<T>(ram, kRamBytes + (at & 0x3fffu));
            return load<T>(ram, at & kRamMask);
        }
    };
}
