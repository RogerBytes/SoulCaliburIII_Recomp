#pragma once

#include "sc3_global_record.h"
#include "sc3_region.h"
#include "sc3_ram.h"

namespace sc3::memory
{
    struct ShadowState
    {
        int8_t wanted;
        uint8_t flags;

        bool begin(bool inlineEffects)
        {
            if (!inlineEffects && wanted > 0)
                return true;
            wanted = 0;
            flags = 0;
            return false;
        }

        bool select(bool enabled, bool checkFighters, bool first, bool second)
        {
            if (!enabled || (checkFighters && !first && !second))
            {
                flags = 4u | (flags & 1u);
                return false;
            }
            if (!checkFighters || (first && second))
                flags = 1u;
            else
                flags = first ? 2u : 3u;
            return true;
        }
    };

    static_assert(addr::ShadowWanted + offsetof(ShadowState, flags) == addr::ShadowFlags);

    inline ShadowState &shadowState(uint8_t *ram)
    {
        return globalRecord<ShadowState, addr::ShadowWanted>(ram);
    }

    struct ShadowBounds
    {
        uint32_t minX, minY, maxX, maxY;
    };

    inline ShadowBounds &shadowBounds(uint8_t *ram)
    {
        return *reinterpret_cast<ShadowBounds *>(at(ram, kRamBytes + 0x60, sizeof(ShadowBounds)));
    }

    inline uint32_t shadowTask(const uint8_t *ram)
    {
        return load<uint32_t>(ram, kRamBytes + 0x24);
    }

    struct ShadowEnvironment
    {
        uint32_t state;
        uint32_t slots;

        bool allowsShadows(auto readWord) const { return readWord(state + 0x158u) != 0u; }
        uint32_t colourSlot(uint32_t index) const { return slots + 0x1510u + index * 16u; }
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
