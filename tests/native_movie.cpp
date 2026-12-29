#include "sc3_movie_state.h"

#include <array>
#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, uint32_t value) { memory::write(ram, at, &value, sizeof(value)); };
    const auto word = [&](uint32_t at) { return memory::load<uint32_t>(ram, at); };
    constexpr uint32_t page = kRamBytes - 0x40000;
    constexpr uint32_t base = addr::MwPlySlots;
    auto &players = memory::movieSlots(ram);
    assert(!players.find(0) && !players.find(base - 1) && !players.find(base + 4));
    assert(!players.find(base + 8 * 0x304) && !players.find(~0u));

    constexpr uint32_t source = page - 17;
    std::array<uint32_t, 12> words{3, 10, 11, 12, 13, 14, page + 1, 16, 17, 18, 19, 20};
    memory::write(ram, source, words.data(), sizeof(words));
    const auto params = memory::load<memory::MovieParameters>(ram, source);
    assert(params.alpha() && params.buffer() == page + 64);
    set(base - 4, 0x11111111);
    set(base + 8 * 0x304, 0x22222222);
    for (unsigned i = 0; i < 8; ++i)
    {
        const auto handle = players.create(params);
        assert(handle == base + 0x304 * i);
        auto *slot = players.find(handle);
        assert(slot == &players.slots[i]);
        assert(word(handle) == 1 && word(handle + 0x2fc) == ~0u);
        for (unsigned j = 0; j < words.size(); ++j)
            assert(word(handle + 8 + j * 4) == words[j]);
        slot->paused = i + 1;
        assert(word(handle + 0x40) == i + 1);
    }
    assert(!players.create(params));
    constexpr uint32_t reused = base + 3 * 0x304;
    *players.find(reused) = {};
    for (uint32_t offset = 0; offset < 0x304; offset += 4)
        assert(!word(reused + offset));
    set(reused + 0x78, 42);
    assert(players.create({}) == reused);
    assert(!players.find(reused)->parameters.alpha() && !word(reused + 0x78));
    assert(players.slots[2].paused == 3 && players.slots[4].paused == 5);
    assert(word(base - 4) == 0x11111111 && word(base + 8 * 0x304) == 0x22222222);

    constexpr uint32_t object = page - 15;
    set(object - 4, 0xbeef);
    set(object + 0x90, 0xcafe);
    memory::MovieFrame frame{};
    frame.set(params, 640, 448, 147);
    frame.store(ram, object);
    assert(word(object) == page + 64 && word(object + 4) == 147 && !word(object + 8));
    assert(word(object + 12) == 640 && word(object + 16) == 448);
    assert(word(object + 20) == 640 && word(object + 24) == 448 && word(object + 36) == 147);
    memory::MovieFrame{}.store(ram, object);
    for (uint32_t offset = 0; offset < 0x90; offset += 4)
        assert(!word(object + offset));
    assert(word(object - 4) == 0xbeef && word(object + 0x90) == 0xcafe);

    constexpr uint32_t state = page - 10, job = page + 0x100;
    set(kRamBytes + 0x30, state);
    set(state + 8, job);
    set(job + 0x58, reused);
    assert(memory::movieState(ram) == state && memory::moviePlayer(ram, job) == reused);
    memory::releaseMovieJob(ram, state, job + 4);
    assert(word(state + 8) == job);
    memory::releaseMovieJob(ram, state, job);
    assert(!word(state + 8) && memory::moviePlayer(ram, job) == reused);
}

int main()
{
    std::vector<uint8_t> flat(sc3::kRamBytes + 0x4000);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    check(storage.handle());
#endif
}
