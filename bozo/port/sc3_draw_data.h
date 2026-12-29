#pragma once

#include "sc3_memory.h"
#include "sc3_ram.h"

namespace sc3::memory
{
    template <class Byte>
    class DrawData
    {
    protected:
        Byte *ram;
        uint32_t base;

        DrawData(Byte *ram, uint32_t base) : ram(ram), base(base) {}

        template <uint32_t Alignment>
        uint32_t fieldOffset(uint32_t offset) const
        {
            static_assert(Alignment && (Alignment & (Alignment - 1)) == 0);
            const uint32_t at = (base + offset) & ~(Alignment - 1u);
            if ((at & 0xf0000000u) == 0x70000000u)
                return kRamBytes + (at & 0x3fffu);
            return at & kRamMask;
        }

        template <class T, uint32_t Alignment = sizeof(T)>
        T field(uint32_t offset) const
        {
            return load<T>(ram, fieldOffset<Alignment>(offset));
        }

        template <class T, uint32_t Alignment = sizeof(T)>
        void setField(uint32_t offset, T value) const
        {
            write(ram, fieldOffset<Alignment>(offset), &value, sizeof(value));
        }
    };
}
