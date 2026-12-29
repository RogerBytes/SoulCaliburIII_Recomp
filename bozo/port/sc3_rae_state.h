#pragma once

#include "sc3_live_field.h"

namespace sc3::rae
{
    constexpr uint32_t kCardStates = 0x00209C20u, kCardStatesEnd = 0x0020ACC8u;

    inline void setFighterSlot(uint8_t *ram, uint32_t fighter, uint32_t slot)
    {
        if (const auto field = memory::LiveField<uint16_t>::bind(ram, fighter, 0x1c8))
            field->write(static_cast<uint16_t>(slot));
    }

    inline void shortenCardMessage(uint8_t *ram, uint32_t stack, uint32_t object)
    {
        if (object < 0x100000 || object >= kRamBytes)
            return;
        const auto caller = memory::LiveField<uint32_t>::readLink(ram, stack);
        if (!caller || *caller < kCardStates || *caller >= kCardStatesEnd)
            return;
        const auto timer = memory::LiveField<int32_t>::bind(ram, object, 0x64);
        if (!timer)
            return;
        const auto frames = timer->read();
        if (frames > 1 && frames <= 120)
            timer->write(1);
    }
}
