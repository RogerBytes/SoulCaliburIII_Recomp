#include "sc3_chronicle_state.h"
#include "sc3_group_fade_state.h"
#include "sc3_rae_state.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    const auto word = [&](uint32_t at) { return memory::load<uint32_t>(ram, at); };
    constexpr uint32_t page = kRamBytes - 0x40000;
    constexpr uint32_t level = page - 1;
    constexpr uint32_t slot = addr::GroupFadeTasks + 31 * 4;
    constexpr bool us = std::string_view(region::kBootElf) == "SLUS_212.16";
    constexpr uint32_t task = page - 0x40000 - (us ? 0x50 : 0x54) - 2;
    const auto &fades = memory::groupFades(ram);
    assert(!fades.bind(ram, 32, level, 0.0f) && !fades.bind(ram, 0, 0, 0.0f));
    assert(fades.bind(ram, 31, kRamBytes - 4, 0.0f) && !fades.bind(ram, 31, kRamBytes - 3, 0.0f));
    set(level, 0.125f);
    set(task + 0x50, 0.25f);
    set(task + 0x54, 0.75f);
    assert(fades.bind(ram, 31, level, 0.125f)->target == 0.125f);
    set(slot, 0x80000000u);
    set(us ? 0x50 : 0x54, 0.625f);
    assert(fades.bind(ram, 31, level, 0.125f)->target == 0.625f);
    set(slot, kRamBytes - 1);
    assert(fades.bind(ram, 31, level, 0.125f)->target == 0.125f);
    set(slot, task | 0x80000000u);
    assert(fades.bind(ram, 31, level | 0x80000000u, 0.125f)->target == (us ? 0.25f : 0.75f));
    assert(fades.bind(ram, 31, level, 1.0f)->target == 1.0f);
    const auto fade = fades.bind(ram, 31, level | 0x80000000u, 1.0f);
    set(slot, 0u);
    fade->restoreStart(0.5f);
    assert(memory::load<float>(ram, level) == 0.125f);
    set(slot, task + 16);
    fade->restoreStart(0.5f);
    assert(memory::load<float>(ram, level) == 0.5f);

    constexpr uint32_t forts = 0x539394;
    const auto fort = [&](uint32_t i, uint32_t side) {
        const auto row = forts + i * 0x4c;
        set(row, 0x1000000u + i);
        set(row + 4, 8u);
        set(row + 8, 40);
        set(row + 12, 100);
        set(row + 0x28, side);
    };
    fort(0, 5);
    fort(1, 2);
    fort(2, 5);
    fort(4, 3);
    const auto table = memory::chronicleForts(ram);
    assert(table.size() == 3 && chronicle::playerSide(table) == 2);
    for (auto &row : table)
        row.hold(2, 3);
    assert(word(forts + 8) == 1 && word(forts + 0x4c + 8) == 100);
    assert(word(forts + 0x4c + 12) == 100 && word(forts + 4 * 0x4c + 8) == 40);
    for (unsigned i = 3; i < 64; ++i)
        fort(i, 2);
    assert(memory::chronicleForts(ram).size() == 64);
    set(forts, kRamBytes - 4);
    assert(memory::chronicleForts(ram).size() == 64);
    set(forts, kRamBytes);
    assert(memory::chronicleForts(ram).empty());
    set(forts, 0x2000000u);
    assert(memory::chronicleForts(ram).size() == (kRamBytes > 0x2000000u ? 64 : 0));
    set(forts, 0x1000000u);
    set(forts + 4, 9u);
    assert(memory::chronicleForts(ram).empty());
    set(page - 1, 1u);
    assert(memory::playerUnit(ram, 0x80000000u | (page - 1 - 0x48)));
    assert(!memory::playerUnit(ram, kRamBytes - 0x49));
    assert(!memory::LiveField<float>::bind(ram, 1, ~0u));
    assert(!memory::LiveField<uint32_t>::scratchpad(ram, 0x3ffd));

    rae::setFighterSlot(ram, 0x80000000u | (page - 1 - 0x1c8), 0x10010);
    assert(memory::load<uint16_t>(ram, page - 1) == 16);
    rae::setFighterSlot(ram, kRamBytes - 0x1ca, 9);
    assert(memory::load<uint16_t>(ram, kRamBytes - 2) == 9);
    rae::setFighterSlot(ram, kRamBytes - 0x1c8, 10);
    assert(!word(0));
    constexpr uint32_t stack = page - 0x40000 - 1;
    constexpr uint32_t object = page - 0x64 - 2;
    set(stack, rae::kCardStatesEnd);
    set(object + 0x64, 120);
    rae::shortenCardMessage(ram, stack, object);
    assert(word(object + 0x64) == 120);
    set(stack, rae::kCardStates);
    rae::shortenCardMessage(ram, kRamBytes - 3, object);
    assert(word(object + 0x64) == 120);
    rae::shortenCardMessage(ram, stack, kRamBytes - 0x67);
    rae::shortenCardMessage(ram, stack | 0x80000000u, object);
    assert(word(object + 0x64) == 1);
    set(object + 0x64, 121);
    rae::shortenCardMessage(ram, stack, object);
    assert(word(object + 0x64) == 121);
}

int main()
{
    std::vector<uint8_t> flat(sc3::kRamBytes);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    constexpr uint32_t level = sc3::kRamBytes - 0x40000 - 1;
    const auto value = sc3::memory::LiveField<float>::bind(storage.handle(), level);
    assert(value && value->read() == 0 && !storage.heapBytes());
    value->write(0.75f);
    assert(storage.heapBytes() == 0x80000);
    assert(sc3::memory::load<float>(storage.handle(), level) == 0.75f);
    if constexpr (sc3::kRamBytes > 0x2000000)
    {
        storage.discardExtended();
        assert(!storage.heapBytes() && value->read() == 0);
        value->write(1.0f);
        assert(sc3::memory::load<float>(storage.handle(), level) == 1.0f);
    }
    check(storage.handle());
#endif
}
