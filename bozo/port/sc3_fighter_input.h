#pragma once

#include "sc3_global_record.h"

namespace sc3::assist
{
    struct InputEntry
    {
        uint16_t held, pressed;
        uint32_t reserved[2];
    };

    struct FighterInput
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
        uint8_t reserved3[0x20e8 - 0x20c1];
        uint16_t held, reserved4, pressed;
        uint8_t reserved5[0x2118 - 0x20ee];
        uint32_t controller, reserved6;
        uint16_t style, activeStyle;
        uint8_t reserved7[0x2880 - 0x2124];
        uint32_t position, reserved8;
        InputEntry history[historySize];
        uint8_t reserved9[0x4014 - 0x3788];
        uint32_t activeAction;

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
    static_assert(offsetof(FighterInput, action) == 0x310);
    static_assert(offsetof(FighterInput, pressed) == 0x20ec);
    static_assert(offsetof(FighterInput, style) == 0x2120);
    static_assert(offsetof(FighterInput, history) == 0x2888);
    static_assert(offsetof(FighterInput, activeAction) == 0x4014);

    constexpr uint32_t player1 = 0x4b2740, player2 = player1 + 0x1d780;
    constexpr uint32_t frameNumber = memory::frameBase + offsetof(memory::FrameState, number);

    inline const FighterInput &fighterInput(const uint8_t *ram, uint32_t player)
    {
        return player == player2 ? memory::globalRecord<FighterInput, player2>(ram)
                                 : memory::globalRecord<FighterInput, player1>(ram);
    }

    inline uint32_t currentFrame(const uint8_t *ram)
    {
        return memory::globalRecord<memory::FrameState, memory::frameBase>(ram).number;
    }
}
