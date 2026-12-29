#pragma once

#include "sc3_memory.h"
#include "sc3_ram.h"

namespace sc3::rae
{
    constexpr uint32_t kCardStates = 0x00209C20u, kCardStatesEnd = 0x0020ACC8u;

    inline void setFighterSlot(uint8_t *ram, uint32_t fighter, uint32_t slot)
    {
        const auto value = static_cast<uint16_t>(slot);
        const auto base = fighter & kRamMask;
        if (base <= kRamBytes - 0x1c8 - sizeof(value))
            memory::write(ram, base + 0x1c8, &value, sizeof(value));
    }

    inline void shortenCardMessage(uint8_t *ram, uint32_t stack, uint32_t object)
    {
        const uint32_t sp = stack & kRamMask;
        if (sp > kRamBytes - 4 || object < 0x100000 || object > kRamBytes - 0x68)
            return;
        const auto caller = memory::load<uint32_t>(ram, sp);
        if (caller < kCardStates || caller >= kCardStatesEnd)
            return;
        const auto timer = memory::load<int32_t>(ram, object + 0x64);
        if (timer > 1 && timer <= 120)
        {
            constexpr int32_t oneFrame = 1;
            memory::write(ram, object + 0x64, &oneFrame, sizeof(oneFrame));
        }
    }
}
