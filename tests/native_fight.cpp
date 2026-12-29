#include "sc3_fight_state.h"
#include "sc3_frame_state.h"
#include "sc3_shadow_state.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    const auto read = [&](uint32_t at) { return memory::load<uint32_t>(ram, at); };
    auto &fight = memory::fightState(ram);
    set(addr::FightPhase, 0xffffffffu);
    assert(fight.phase < 0);
    fight.phase = 1;
    assert(read(addr::FightPhase) == 1);

    constexpr auto first = addr::Fighters;
    constexpr auto second = first + 0x1d780;
    set(first + 0x20c0, uint8_t{3});
    set(second + 0x20c0, uint8_t{0});
    auto sides = fight.bySide();
    assert(sides[1] == &fight.fighters[0] && sides[0] == &fight.fighters[1]);
    fight.fighters[0].side = 0;
    sides = fight.bySide();
    assert(!sides[1] && sides[0] == &fight.fighters[1]);
    assert(&memory::fighterShadow<1>(ram).caster == &fight.fighters[0].shadowCaster);
    assert(&memory::fighterShadow<2>(ram).light == &fight.fighters[1].shadowLight);

    set(second + 0x37cc, 3u);
    set(second + 0x37e0, 240.0f);
    set(second + 0x37ec, 0x1234u);
    auto &fighter = fight.fighters[1];
    assert(fighter.out == 3 && fighter.fullHealth == 240);
    fighter.setHealthAndGauges(42.5f);
    for (unsigned offset : {0x37e4, 0x37e8, 0x37f0})
        assert(memory::load<float>(ram, second + offset) == 42.5f);
    assert(read(second + 0x37ec) == 0x1234);
    assert(fighter.out == 3 && fighter.fullHealth == 240);
    fighter.health = 1;
    assert(fighter.gaugeHealth == 42.5f && fighter.delayedHealth == 42.5f);

    constexpr uint32_t split = 0x800000 - 0x20d8 - 8;
    for (uint32_t at : {first, second, split})
    {
        set(at + 0x20d4, 0x01234567u);
        set(at + 0x20e8, 0x89abcdefu);
        for (uint32_t by : {0u, 1u, 2u, 0x40u, 0x41u, 0xffffffffu})
        {
            set(at + 0x2118, by);
            for (unsigned i = 0; i < 4; ++i)
                set(at + 0x20d8 + i * 4, 0x1200u + i);
            memory::clearComputerInput(ram, at | 0x80000000u);
            const bool clear = by >= 2 && by != 0x40;
            for (unsigned i = 0; i < 4; ++i)
                assert(read(at + 0x20d8 + i * 4) == (clear ? 0u : 0x1200u + i));
            assert(read(at + 0x20d4) == 0x01234567u && read(at + 0x20e8) == 0x89abcdefu);
        }
    }

    set(0x1118, 2u);
    set(0x10d8, 0xfeedfaceu);
    memory::clearComputerInput(ram, kRamBytes - 0x1000);
    assert(read(0x10d8) == 0xfeedfaceu);

    set(addr::PadCallback, 0x80001000u);
    assert(memory::setPadCallback(ram, 0x1234) == 0x80001000u);
    assert(memory::setPadCallback(ram, 0) == 0x1234);
    assert(!read(addr::PadCallback));
}

int main()
{
    std::vector<uint8_t> flat(0x801000);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    check(storage.handle());
#endif
}
