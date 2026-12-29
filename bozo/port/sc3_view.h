#pragma once

#include "sc3_global_record.h"
#include "sc3_ram.h"
#include "sc3_region.h"

#include <array>

namespace sc3::memory
{
    struct Camera
    {
        uint8_t reserved[0x20];
        float position[4];
    };

    inline const Camera &effectCamera(const uint8_t *ram)
    {
        return globalRecord<Camera, addr::EffectCamera>(ram);
    }

    struct ScreenOffset
    {
        uint16_t x, reservedX, y, reservedY;
    };

    inline const ScreenOffset &contextOffset(const uint8_t *ram)
    {
        return globalRecord<ScreenOffset, addr::XyoffsetShadow + 0x28>(ram);
    }

    struct ScreenEffect
    {
        uint32_t file;
        float halfWidth, halfHeight, lightHeight;
        float above[4], below[4];
        uint32_t flagA, flagB;
    };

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

    class ViewMatrix : private DrawData
    {
    public:
        ViewMatrix(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        auto row(unsigned i) const { return field<std::array<float, 4>>(16 * i); }
        float element(unsigned i) const { return field<float>(4 * i); }
    };

    class DrawView : private DrawData
    {
        static constexpr uint32_t matrix3dOffset = 0x448;

    public:
        DrawView(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        static DrawView active(const uint8_t *ram)
        {
            return {ram, globalRecord<uint32_t, addr::View>(ram)};
        }

        ScreenEffect effect() const
        {
            ScreenEffect result{};
            result.file = field<uint32_t>(4);
            result.halfWidth = field<float>(0x18);
            result.halfHeight = field<float>(0x1c);
            result.lightHeight = field<float>(0x78);
            const float intensity = field<float>(0x7c);
            for (unsigned i = 0; i < 3; ++i)
            {
                result.above[i] = field<float>(0x90 + i * 4) * intensity;
                result.below[i] = field<float>(0x80 + i * 4) * intensity;
            }
            const auto flags = field<uint64_t>(0xe8);
            result.flagA = (flags >> 24) & 1;
            result.flagB = (flags >> 32) & 1;
            return result;
        }

        uint32_t offscreenMatrixLink() const { return field<uint32_t, 1>(matrix3dOffset); }
        ViewMatrix matrix3d() const { return {ram, field<uint32_t>(matrix3dOffset)}; }
        ViewMatrix projection() const { return {ram, field<uint32_t>(0x454)}; }
        ViewMatrix matrix2d() const { return {ram, field<uint32_t>(0x460)}; }
        float horizonY() const { return field<float>(0x3d4); }
        float width() const { return field<float>(0x380); }
        auto scale() const { return field<std::array<float, 4>>(0x380); }
        auto colourScale() const { return field<std::array<int16_t, 8>>(0x390); }
        int16_t colourScale(unsigned channel) const { return field<int16_t>(0x390 + channel * 4); }
    };
}
