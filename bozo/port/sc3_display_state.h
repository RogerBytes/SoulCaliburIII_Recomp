#pragma once

#include "sc3_global_record.h"
#include "sc3_region.h"

namespace sc3::memory
{
    struct DisplayState
    {
        uint32_t effectSlot;
        uint8_t reserved[0x1c];
        uint32_t screenMode;
        uint32_t settings;
        uint8_t reserved2[0x10];
        uint32_t clockHigh;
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
