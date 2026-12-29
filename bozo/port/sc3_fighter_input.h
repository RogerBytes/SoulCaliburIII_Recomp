#pragma once

#include "sc3_fighter.h"
#include "sc3_global_record.h"

namespace sc3::assist
{
    using FighterInput = memory::Fighter;

    constexpr uint32_t player1 = 0x4b2740, player2 = player1 + sizeof(FighterInput);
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
