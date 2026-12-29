#pragma once

#include "sc3_draw_data.h"

namespace sc3::memory
{
    class DepthImage
    {
        uint8_t *ram;
        uint32_t base, width;

    public:
        DepthImage(uint8_t *ram, uint32_t address, uint32_t width) : ram(ram), base(address & kRamMask), width(width) {}

        void store(uint32_t x, uint32_t y, uint32_t value) const
        {
            write(ram, base + (y * width + x) * 4, &value, sizeof(value));
        }
    };

    class DisplayCopy
    {
        const uint8_t *ram;
        uint32_t base;

    public:
        DisplayCopy(const uint8_t *ram, uint32_t base) : ram(ram), base(base) {}

        explicit operator bool() const { return base != 0; }
        float fade() const { return load<float>(ram, base + 0xe0); }
        uint32_t fogColour() const { return load<uint32_t>(ram, (base + 0x60) & kRamMask); }
        uint32_t rgba() const { return load<uint32_t>(ram, (base + 0x64) & kRamMask); }
        uint8_t fog() const { return load<uint8_t>(ram, (base + 0x68) & kRamMask); }
    };

    class EffectObject : private DrawData<const uint8_t>
    {
    public:
        EffectObject(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        uint32_t buffer() const { return field<uint32_t, 1>(0x50); }
    };

    class EffectPacket : private DrawData<const uint8_t>
    {
        uint64_t tag() const { return field<uint64_t, 1>(0); }

    public:
        EffectPacket(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        uint32_t qwords() const { return tag() & 0xffffu; }
        uint32_t id() const { return (tag() >> 28) & 7u; }
        EffectPacket target() const { return {ram, static_cast<uint32_t>(tag() >> 32) & 0x7ffffff0u}; }

        // The GIF stream of a DMA packet's qwords: each register write handed to put (register, value), REGLIST and A+D unpacked.
        template <typename Put>
        bool walk(Put put) const
        {
            uint32_t at = 16;
            const uint32_t end = at + qwords() * 16u;
            while (at < end)
            {
                const uint64_t tag = field<uint64_t, 1>(at), regs = field<uint64_t, 1>(at + 8u);
                at += 16u;
                const uint32_t nloop = static_cast<uint32_t>(tag & 0x7FFFu), flg = static_cast<uint32_t>(tag >> 58) & 3u;
                const uint32_t nreg = ((static_cast<uint32_t>(tag >> 60) & 0xFu) + 15u) % 16u + 1u;
                if ((tag >> 46) & 1u)
                    put(0x00u, (tag >> 47) & 0x7FFu);
                if (flg == 0u)
                {
                    for (uint32_t i = 0; i < nloop * nreg; ++i, at += 16u)
                    {
                        const uint32_t reg = static_cast<uint32_t>(regs >> ((i % nreg) * 4u)) & 0xFu;
                        if (reg != 0xEu || at >= end)
                            return false;
                        put(field<uint8_t>(at + 8u), field<uint64_t, 1>(at));
                    }
                }
                else if (flg == 1u)
                {
                    const uint32_t bytes = (nloop * nreg + 1u) / 2u * 16u;
                    if (bytes > end - at)
                        return false;
                    for (uint32_t i = 0; i < nloop * nreg; ++i)
                        put(static_cast<uint32_t>(regs >> ((i % nreg) * 4u)) & 0xFu, field<uint64_t, 1>(at + i * 8u));
                    at += bytes;
                }
                else
                    return false;
            }
            return true;
        }
    };
}
