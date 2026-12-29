#pragma once

#include "sc3_global_record.h"
#include "sc3_region.h"

namespace sc3::memory
{
    struct ShadowState
    {
        int8_t wanted;
        uint8_t flags;
    };

    static_assert(addr::ShadowWanted + offsetof(ShadowState, flags) == addr::ShadowFlags);

    inline ShadowState &shadowState(uint8_t *ram)
    {
        return globalRecord<ShadowState, addr::ShadowWanted>(ram);
    }

    struct ShadowEnvironment
    {
        uint32_t state;
        uint32_t slots;
    };

    static_assert(addr::EnvState + offsetof(ShadowEnvironment, slots) == addr::EnvSlots);

    inline const ShadowEnvironment &shadowEnvironment(const uint8_t *ram)
    {
        return globalRecord<ShadowEnvironment, addr::EnvState>(ram);
    }

    struct FighterShadow
    {
        const uint32_t &caster;
        const float &light;
    };

    template <unsigned Player>
    inline FighterShadow fighterShadow(const uint8_t *ram)
    {
        static_assert(Player == 1 || Player == 2);
        constexpr auto caster = Player == 1 ? addr::ShadowFighter1 : addr::ShadowFighter2;
        constexpr auto light = Player == 1 ? addr::Fighter1Light : addr::Fighter2Light;
        static_assert(caster + 0x20d8 == light);
        return {globalRecord<uint32_t, caster>(ram), globalRecord<float, light>(ram)};
    }
}
