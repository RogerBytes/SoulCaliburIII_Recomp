#pragma once

#include "sc3_draw_data.h"
#include "sc3_global_record.h"
#include "sc3_live_field.h"
#include "sc3_region.h"

namespace sc3::memory
{
    class ScreenMode : private DrawData<const uint8_t>
    {
    public:
        ScreenMode(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        bool wide() const { return field<uint32_t>(0x50) != 0; }
    };

    class DisplaySettings : private DrawData<const uint8_t>
    {
        template <class T>
        T setting(uint32_t offset) const
        {
            return LiveField<T>::readLink(ram, base, offset).value_or(T{});
        }

    public:
        DisplaySettings(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        explicit operator bool() const { return base != 0; }
        bool hasBrightness() const { return base != 0 && base <= kRamBytes - 0x54 - sizeof(float); }
        bool hasFade() const { return base != 0 && base <= kRamBytes - 0xe0 - sizeof(float); }
        float brightness() const { return setting<float>(0x54); }
        uint16_t vblankLine() const { return setting<uint16_t>(0x100); }
        uint16_t markedLine() const { return setting<uint16_t>(0x104); }
        float fade() const { return setting<float>(0xe0); }
        uint32_t fogColour() const { return setting<uint32_t>(0x60); }
        uint32_t rgba() const { return setting<uint32_t>(0x64); }
        uint8_t fog() const { return setting<uint8_t>(0x68); }

        uint32_t horizon() const { return field<uint32_t>(0x70); }
        uint64_t testAfter() const
        {
            return !field<uint32_t>(0x10) || (field<uint64_t>(0x108) & 0xcu) ? 0x30000u : 0x5002du;
        }
    };

    struct DisplayState
    {
        uint32_t effectSlot;
        uint8_t reserved[0x1c];
        uint32_t screenMode;
        uint32_t settings;
        uint8_t reserved2[0x10];
        uint32_t clockHigh;

        ScreenMode mode(const uint8_t *ram) const { return {ram, screenMode}; }
    };

    static_assert(addr::EffectSlot + offsetof(DisplayState, screenMode) == addr::ScreenMode);
    static_assert(addr::EffectSlot + offsetof(DisplayState, settings) == addr::Display);
    static_assert(addr::EffectSlot + offsetof(DisplayState, clockHigh) == addr::FrameClockHigh);
    static_assert(addr::Display == addr::EffectGlobals && addr::Display == addr::LineMarks);

    template <class Byte>
    inline auto &displayState(Byte *ram)
    {
        return globalRecord<DisplayState, addr::EffectSlot>(ram);
    }

    inline DisplaySettings displaySettings(const uint8_t *ram)
    {
        return {ram, displayState(ram).settings};
    }

    struct IconState
    {
        uint32_t ready;
        float depth;
        uint32_t upload;
    };

    static_assert(addr::IconReady + offsetof(IconState, depth) == addr::IconDepth);
    static_assert(addr::IconReady + offsetof(IconState, upload) == addr::IconUpload);

    template <class Byte>
    inline auto &iconState(Byte *ram)
    {
        return globalRecord<IconState, addr::IconReady>(ram);
    }
}
