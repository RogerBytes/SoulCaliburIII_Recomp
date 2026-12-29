#pragma once

#include "sc3_fighter.h"
#include "sc3_global_record.h"
#include "sc3_region.h"

namespace sc3::memory
{
    struct FightState
    {
        Fighter fighters[2];
        uint8_t reserved[0xa8];
        int32_t phase;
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
}
