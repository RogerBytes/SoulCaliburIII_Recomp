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
        static uint32_t fieldOffset(uint32_t address)
        {
            static_assert(Alignment && (Alignment & (Alignment - 1)) == 0);
            const uint32_t at = address & ~(Alignment - 1u);
            if ((at & 0xf0000000u) == 0x70000000u)
                return kRamBytes + (at & 0x3fffu);
            return ramOffset(at);
        }

        template <class T, uint32_t Alignment = sizeof(T)>
        T field(uint32_t offset) const
        {
            return load<T>(ram, fieldOffset<Alignment>(base + offset));
        }

        template <class T, uint32_t Alignment = sizeof(T)>
        void setField(uint32_t offset, T value) const
        {
            write(ram, fieldOffset<Alignment>(base + offset), &value, sizeof(value));
        }
    };
}
