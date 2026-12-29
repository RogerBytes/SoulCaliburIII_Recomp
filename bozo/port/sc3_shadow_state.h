#pragma once

#include "sc3_fight_state.h"
#include "sc3_draw_data.h"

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

    class ShadowTask : private DrawData<uint8_t>
    {
    public:
        explicit ShadowTask(uint8_t *ram) : DrawData(ram, shadowTask(ram)) {}

        bool checkFighters() const { return field<uint32_t, 1>(0x40) == 0; }
        void finish() const { setField<uint8_t>(0x25, 1); }
    };

    class ShadowColour : private DrawData<uint8_t>
    {
    public:
        ShadowColour(uint8_t *ram, uint32_t slot) : DrawData(ram, slot) {}

        uint32_t address() const { return base; }
        float weight() const { return field<float, 1>(0xc); }

        void copyFrom(ShadowColour source) const
        {
            setField<uint64_t, 1>(0, source.field<uint64_t, 1>(0));
            setField<uint64_t, 1>(8, source.field<uint64_t, 1>(8));
        }
    };

    class ShadowScene : private DrawData<uint8_t>
    {
    public:
        explicit ShadowScene(uint8_t *ram) : DrawData(ram, 0) {}

        bool enabled() const
        {
            return shadowEnvironment(ram).allowsShadows([this](uint32_t at) { return field<uint32_t, 1>(at); });
        }

        ShadowColour colour(uint32_t index) const { return {ram, shadowEnvironment(ram).colourSlot(index)}; }
    };

    struct FighterShadow
    {
        const uint32_t &caster;
        const float &light;
    };

    template <unsigned Player>
    inline FighterShadow fighterShadow(const uint8_t *ram)
    {
        static_assert(Player == 1 || Player == 2);
        const auto &fighter = fightState(ram).fighters[Player - 1];
        return {fighter.shadowCaster, fighter.shadowLight};
    }
}
