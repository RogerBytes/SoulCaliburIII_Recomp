#pragma once

#include "sc3_draw_data.h"
#include "sc3_global_record.h"
#include "sc3_region.h"

namespace sc3::memory
{
    class ScreenMode : private DrawData<const uint8_t>
    {
    public:
        ScreenMode(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

        bool wide() const { return field<uint32_t>(0x50) != 0; }
    };

    class EffectSettings : private DrawData<const uint8_t>
    {
    public:
        EffectSettings(const uint8_t *ram, uint32_t base) : DrawData(ram, base) {}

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
        EffectSettings effects(const uint8_t *ram) const { return {ram, settings}; }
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
