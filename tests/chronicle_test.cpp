#include "../bozo/port/sc3_chronicle.h"
#include <cassert>

int main()
{
    using namespace sc3::chronicle;
    // The player (side 2) starts with one fortress, the enemy (side 5) with three; a neutral one (side 0).
    const std::vector<Fortress> forts = {{5, 40, 100}, {2, 30, 80}, {5, 100, 100}, {0, 10, 50}, {5, 1, 60}};
    assert(playerSide(forts) == 2u);
    assert(playerSide({{5, 40, 100}, {5, 1, 60}}) == 0u); // one side only: not known yet
    assert(playerSide({}) == 0u);
    assert(playerSide({{2}, {5}}) == 0u);
    assert(playerSide({{2}, {2}, {3}, {3}, {5}}) == 5u);
    assert(playerSide({{1}, {2}, {3}, {3}}) == 0u);
    assert(heldDurability(forts[0], 0u, 3u) == 40);
    assert(heldDurability({16, 20, 40}, 2u, 3u) == 20);
    assert(!validUnit(0u));
    assert(!validUnit(0x80000000u));
#ifdef BOZO_EE_RAM_MB
    static_assert(sc3::kRamBytes == bozo::kRamSize && sc3::kRamMask == bozo::kRamMask);
#endif
    constexpr uint32_t last = sc3::kRamBytes - 0x4cu;
    assert(validUnit(0x80000000u | last));
    assert(!validUnit(last + 1));
    assert(!validUnit(sc3::kRamBytes));
    assert(validUnit(0x02000000u) == (sc3::kRamBytes > 0x02000000u));
    assert(((0x80000000u | last) & sc3::kRamMask) == last);

    // The player's held at its most, the enemy's at 1, the neutral one left alone.
    assert(heldDurability(forts[1], 2u, 1u) == 80);
    assert(heldDurability(forts[0], 2u, 1u) == 40);
    assert(heldDurability(forts[0], 2u, 2u) == 1);
    assert(heldDurability(forts[4], 2u, 3u) == 1);
    assert(heldDurability(forts[3], 2u, 3u) == 10);
    assert(heldDurability(forts[1], 2u, 2u) == 30);

    // A blow: none for the player's units, a million for the enemy's; a heal (0 or less) never changed.
    assert(blowLoss(true, 25, 1u) == 0);
    assert(blowLoss(false, 25, 1u) == 25);
    assert(blowLoss(false, 25, 2u) == 1000000);
    assert(blowLoss(true, 25, 2u) == 25);
    assert(blowLoss(true, -5, 3u) == -5);
    return 0;
}
