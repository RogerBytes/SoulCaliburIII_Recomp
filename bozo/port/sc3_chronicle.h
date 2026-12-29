// The Chronicle's map cheats' rules (sc3_cheats.cpp), on their own: no game memory, so a test includes them alone.
// `which`: bit 0 the player's side, bit 1 the enemy's.
#pragma once

#include "sc3_ram.h"
#include <cstdint>
#include <vector>

namespace sc3::chronicle
{
    struct Fortress
    {
        uint32_t side = 0;     // its army (0: none)
        int32_t now = 0, most = 0; // its durability and its most
    };

    // The player's side: the one holding the fewest fortresses (the player starts a map with one or two); 0 while
    // fewer than two sides hold any (not known yet).
    template <class Forts = std::vector<Fortress>>
    inline uint32_t playerSide(const Forts &forts)
    {
        uint32_t count[16] = {};
        for (const auto &f : forts)
            if (f.side != 0u && f.side < 16u)
                ++count[f.side];
        uint32_t player = 0u, sides = 0u;
        bool tied = false;
        for (uint32_t side = 1; side < 16u; ++side)
            if (count[side] != 0u)
            {
                ++sides;
                if (player == 0u || count[side] < count[player])
                {
                    player = side;
                    tied = false;
                }
                else if (count[side] == count[player])
                    tied = true;
            }
        return tied || sides < 2u ? 0u : player;
    }

    // A fortress's durability as the cheat holds it: the player's at its most, the enemy's at 1.
    inline int32_t heldDurability(const Fortress &f, uint32_t player, uint32_t which)
    {
        if (!player || !f.side || f.side >= 16u)
            return f.now;
        if (f.side == player && (which & 1u) && f.now < f.most)
            return f.most;
        if (f.side != player && (which & 2u) && f.now > 1)
            return 1;
        return f.now;
    }

    inline bool validUnit(uint32_t address)
    {
        const uint32_t offset = address & 0x1FFFFFFFu;
        return offset != 0 && offset <= kRamBytes - 0x4Cu;
    }

    // A blow's loss on the map: none for the player's units, enough to end any of the enemy's.
    inline int32_t blowLoss(bool mine, int32_t lost, uint32_t which)
    {
        if (lost <= 0)
            return lost;
        if (mine && (which & 1u))
            return 0;
        if (!mine && (which & 2u))
            return 1000000;
        return lost;
    }
}
