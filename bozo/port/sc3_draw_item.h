#pragma once

#include "sc3_draw_data.h"

#include <array>

namespace sc3::memory
{
    template <bool Aligned>
    class BasicDrawItem : private DrawData<uint8_t>
    {
        template <class T>
        T read(uint32_t offset) const
        {
            return field<T, Aligned ? sizeof(T) : 1>(offset);
        }

    public:
        BasicDrawItem(uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        uint64_t rawAlpha() const { return read<uint64_t>(0); }
        uint64_t alpha() const
        {
            const auto value = rawAlpha();
            return value ? value : 0x2a;
        }
        uint16_t count() const { return read<uint16_t>(8); }
        uint8_t mode() const { return read<uint8_t>(0xa); }
        uint8_t prim() const { return read<uint8_t>(0xb); }
        void setPrim(uint8_t value) const { setField(0xb, value); }
        uint32_t entries() const { return read<uint32_t>(0xc); }
        uint32_t matrix() const { return read<uint32_t>(0x10); }
        uint32_t stTable() const { return read<uint32_t>(0x10); }
        uint32_t file() const { return read<uint32_t>(0x14); }
        uint8_t page() const { return read<uint8_t>(0x18); }
        uint8_t uploads() const { return read<uint8_t>(0x1a); }
        uint8_t head() const { return read<uint8_t>(0x1c); }
        uint8_t transform() const { return read<uint8_t>(0x1d); }
        uint8_t options() const { return read<uint8_t>(0x1d); }
        bool active() const { return read<uint8_t>(0x1e) != 0; }
        uint8_t flags() const { return read<uint8_t>(0x1f); }
        auto stOffset() const { return read<std::array<float, 4>>(0x20); }
        float depth() const { return read<float>(0x28); }
        void setMeanW(float value) const { setField<float, Aligned ? sizeof(float) : 1>(0x2c, value); }
    };

    using DrawItem = BasicDrawItem<true>;
    using ShadowVolume = BasicDrawItem<false>;
}
