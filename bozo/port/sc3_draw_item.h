#pragma once

#include "sc3_draw_data.h"
#include "sc3_view.h"

#include <array>

namespace sc3::memory
{
    template <class Entry>
    class DrawList
    {
        uint8_t *ram;
        uint32_t base;

    public:
        DrawList(uint8_t *ram, uint32_t base) : ram(ram), base(base) {}

        explicit operator bool() const { return base != 0; }
        bool aligned() const { return (base & 0xf) == 0; }
        Entry operator[](uint32_t index) const { return {ram, base + index * Entry::stride}; }
    };

    class LabelEntry : private DrawData<const uint8_t>
    {
    public:
        static constexpr uint32_t stride = 0x28;
        LabelEntry(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        float x() const { return field<float>(0); }
        float y() const { return field<float>(4); }
        float s0() const { return field<float>(8); }
        float t0() const { return field<float>(0xc); }
        float s1() const { return field<float>(0x10); }
        float t1() const { return field<float>(0x14); }
        uint32_t rgba() const { return field<uint32_t>(0x18); }
        float width() const { return field<float>(0x1c); }
        float height() const { return field<float>(0x20); }
        int8_t pass() const { return field<int8_t>(0x24); }
    };

    class StripVertex : private DrawData<const uint8_t>
    {
    public:
        static constexpr uint32_t stride = 0x40;
        StripVertex(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        auto st() const { return field<std::array<float, 4>>(0); }
        uint32_t restart() const { return field<uint32_t>(0xc); }
        auto position() const { return field<std::array<float, 4>>(0x10); }
        float z() const { return field<float>(0x18); }
        auto colour() const { return field<std::array<float, 4>>(0x20); }
    };

    class SpriteSt : private DrawData<const uint8_t>
    {
    public:
        static constexpr uint32_t stride = 0x40;
        SpriteSt(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        std::array<uint32_t, 4> row(uint32_t index) const
        {
            const uint32_t start = index * 16;
            return {field<uint32_t>(start), field<uint32_t>(start + 4), field<uint32_t>(start + 8), field<uint32_t>(start + 12)};
        }
    };

    class SpriteEntry : private DrawData<uint8_t>
    {
    public:
        static constexpr uint32_t stride = 0x50;
        SpriteEntry(uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        auto position() const { return field<std::array<float, 4>>(0); }
        float z() const { return field<float>(8); }
        auto offset() const { return field<std::array<float, 4>>(0x10); }
        void setW(float value) const { setField(0x1c, value); }
        void setWBits(uint32_t bits) const { setField(0x1c, bits); }
        auto colour() const
        {
            const uint32_t address = (flags() & 6u) == 2u ? field<uint32_t>(0x20) : base + 0x20;
            return load<std::array<float, 4>>(ram, fieldOffset<16>(address));
        }
        uint32_t rgba() const { return field<uint32_t>(0x20); }
        auto size() const { return field<std::array<float, 4>>(0x30); }
        float width() const { return field<float>(0x30); }
        float height() const { return field<float>(0x34); }
        float depthScale() const { return field<float>(0x38); }
        float angle() const { return field<float>(0x3c); }
        auto scale() const { return field<std::array<float, 4>>(0x40); }
        uint16_t stIndex() const { return field<uint16_t>(0x48); }
        uint8_t flags() const { return field<uint8_t>(0x4a); }
        uint8_t texture() const { return field<uint8_t>(0x4b); }
        bool active() const { return field<uint8_t>(0x4c) != 0; }
        uint8_t order() const { return field<uint8_t>(0x4d); }
    };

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
        DrawList<StripVertex> vertices() const { return {ram, read<uint32_t>(0xc)}; }
        DrawList<SpriteEntry> sprites() const { return {ram, read<uint32_t>(0xc)}; }
        uint32_t matrixAddress() const { return read<uint32_t>(0x10); }
        ViewMatrix matrix() const { return {ram, matrixAddress()}; }
        uint32_t stAddress() const { return read<uint32_t>(0x10); }
        DrawList<SpriteSt> stTable() const { return {ram, stAddress()}; }
        DrawList<SpriteSt> pageSt() const { return {ram, addr::ObjectSt}; }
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
