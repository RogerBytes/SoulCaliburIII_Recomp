#pragma once

#include "sc3_fighter.h"
#include "sc3_global_record.h"
#include "sc3_live_field.h"
#include "sc3_region.h"
#include "sc3_ram.h"

#include <array>
#include <cstring>

namespace sc3::memory
{
    struct FightState
    {
        Fighter fighters[2];
        uint8_t reserved[0xa8];
        int32_t phase;

        std::array<Fighter *, 2> bySide()
        {
            std::array<Fighter *, 2> sides{};
            for (auto &fighter : fighters)
                sides[fighter.side & 1u] = &fighter;
            return sides;
        }
    };

    static_assert(addr::Fighters + offsetof(FightState, phase) == addr::FightPhase);
    static_assert(addr::Fighters + offsetof(Fighter, shadowCaster) == addr::ShadowFighter1);
    static_assert(addr::Fighters + sizeof(Fighter) + offsetof(Fighter, shadowCaster) == addr::ShadowFighter2);
    static_assert(addr::Fighters + offsetof(Fighter, shadowLight) == addr::Fighter1Light);
    static_assert(addr::Fighters + sizeof(Fighter) + offsetof(Fighter, shadowLight) == addr::Fighter2Light);

    template <class Byte>
    inline auto &fightState(Byte *ram)
    {
        return globalRecord<FightState, addr::Fighters>(ram);
    }

    inline void clearComputerInput(uint8_t *ram, uint32_t address)
    {
        const uint32_t base = ramOffset(address);
        if (base == addr::Fighters || base == addr::Fighters + sizeof(Fighter))
        {
            auto &fighter = fightState(ram).fighters[base == addr::Fighters ? 0 : 1];
            if (fighter.computerControlled())
                std::memset(fighter.input, 0, sizeof(fighter.input));
            return;
        }
        const auto by = LiveField<uint32_t>::readLink(ram, base, offsetof(Fighter, controller));
        using Input = std::array<uint8_t, sizeof(Fighter::input)>;
        if (by && Fighter::computerControlled(*by))
            if (const auto input = LiveField<Input>::bind(ram, base, offsetof(Fighter, input)))
                input->write({});
    }
}
