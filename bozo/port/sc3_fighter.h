#pragma once

#include <cstddef>
#include <cstdint>

namespace sc3::memory
{
    struct InputEntry
    {
        uint16_t held, pressed;
        uint32_t reserved[2];
    };

    struct Fighter
    {
        struct Action
        {
            uint16_t reserved, move;
            uint32_t flags;
            float time;
        };

        static constexpr unsigned historySize = 320;
        uint8_t reserved1[0x310];
        Action action;
        uint8_t reserved2[0x20c0 - 0x31c];
        uint8_t side;
        uint8_t reserved3[0x20d8 - 0x20c1];
        uint32_t input[4];
        uint16_t held, reserved4, pressed;
        uint8_t reserved5[0x2118 - 0x20ee];
        uint32_t controller, reserved6;
        uint16_t style, activeStyle;
        uint8_t reserved7[0x213c - 0x2124];
        uint32_t shadowCaster;
        uint8_t reservedCaster[0x2880 - 0x2140];
        uint32_t position, reserved8;
        InputEntry history[historySize];
        uint8_t reserved9[0x37cc - 0x3788];
        uint32_t out;
        uint8_t reservedLife[0x37e0 - 0x37d0];
        float fullHealth, health, gaugeHealth, reservedGauge, delayedHealth;
        uint8_t reservedAction[0x4014 - 0x37f4];
        uint32_t activeAction;
        uint8_t reservedLight[0x4214 - 0x4018];
        float shadowLight;
        uint8_t remaining[0x1d780 - 0x4218];

        static bool computerControlled(uint32_t by) { return by >= 2 && by != 0x40; }

        bool computerControlled() const { return computerControlled(controller); }

        void setHealthAndGauges(float value)
        {
            health = value;
            gaugeHealth = value;
            delayedHealth = value;
        }

        bool human(uint16_t expected) const
        {
            return controller < 2 && style == expected && activeStyle == expected;
        }

        const InputEntry &previous(unsigned back) const
        {
            return history[(position + historySize - back) % historySize];
        }
    };

    static_assert(sizeof(InputEntry) == 12);
    static_assert(sizeof(Fighter) == 0x1d780);
    static_assert(offsetof(Fighter, side) == 0x20c0);
    static_assert(offsetof(Fighter, input) == 0x20d8);
    static_assert(offsetof(Fighter, controller) == 0x2118);
    static_assert(offsetof(Fighter, out) == 0x37cc);
    static_assert(offsetof(Fighter, fullHealth) == 0x37e0);
    static_assert(offsetof(Fighter, health) == 0x37e4);
    static_assert(offsetof(Fighter, gaugeHealth) == 0x37e8);
    static_assert(offsetof(Fighter, delayedHealth) == 0x37f0);
    static_assert(offsetof(Fighter, action) == 0x310);
    static_assert(offsetof(Fighter, pressed) == 0x20ec);
    static_assert(offsetof(Fighter, style) == 0x2120);
    static_assert(offsetof(Fighter, history) == 0x2888);
    static_assert(offsetof(Fighter, activeAction) == 0x4014);
}
