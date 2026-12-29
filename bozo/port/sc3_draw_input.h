#pragma once

#include "sc3_draw_data.h"

#include <array>

namespace sc3::memory
{
    class DrawVector : private DrawData<const uint8_t>
    {
    public:
        DrawVector(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        void xyz(uint32_t (&out)[4]) const
        {
            for (unsigned i = 0; i < 4; ++i)
                out[i] = field<uint32_t>(4 * i);
        }

        std::array<float, 4> components() const
        {
            return {field<float>(0), field<float>(4), field<float>(8), field<float>(12)};
        }
    };

    class Projection : private DrawData<uint8_t>
    {
    public:
        explicit Projection(uint8_t *ram) : DrawData(ram, 0x70000050) {}

        void setQ(float q) const
        {
            setField(0, q);
            setField(4, q);
            setField(8, q);
        }

        float q() const { return field<float>(8); }
        uint32_t wBits() const { return field<uint32_t>(12); }

        void setPoint(const auto &point) const
        {
            static_assert(sizeof(point) == 16);
            write(ram, fieldOffset<16>(base), &point, 16);
        }
    };

    class EffectMarker : private DrawData<uint8_t>
    {
    public:
        EffectMarker(uint8_t *ram, uint32_t cursor) : DrawData(ram, cursor) {}

        void writeTag() const
        {
            setField<uint64_t>(0, 0x10000000);
            setField<uint64_t>(8, 0);
        }
    };
}
