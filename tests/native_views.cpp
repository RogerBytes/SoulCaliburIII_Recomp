#include "sc3_scratchpad.h"
#include "sc3_decomp.h"
#include "bozo/decomp/call.h"

#include <cassert>

static void checkStores(uint8_t *ram)
{
    constexpr uint32_t block = bozo::kRamSize - 0x40;
    constexpr uint32_t previous = 0x100000;
    constexpr uint32_t tag = 0x4e4d3250;
    R5900Context cpu{};
    cpu.r[4].ud[0] = block;
    cpu.r[5].ud[0] = 77;
    cpu.r[6].ud[0] = 11;
    cpu.r[7].ud[0] = 22;
    cpu.r[8].ud[0] = previous;
    bozo::decomp::store<uint32_t>(ram, block + 28, 99);
    sc3::decomp::Memory header{ram};
    sc3::decomp::heapHeader(header, cpu, tag);
    assert(header.valid && header.count == 8 && !header.matches());
    assert(bozo::decomp::load<uint32_t>(ram, block) == 0);
    assert(bozo::decomp::load<uint32_t>(ram, previous + 24) == 0);
    header.commit();
    assert(header.matches());
    const uint32_t expected[] = {tag, block + 32, 11, 22, 77, previous, 0, 99};
    assert(!std::memcmp(bozo::decomp::at(ram, block, sizeof(expected)), expected, sizeof(expected)));
    assert(bozo::decomp::load<uint32_t>(ram, previous + 24) == block);
    assert(cpu.r[2].ud[0] == tag && cpu.r[3].ud[0] == block + 32);
    bozo::decomp::store<uint32_t>(ram, previous + 24, 0);
    assert(!header.matches());

    sc3::decomp::Memory writes{ram};
    writes.write(block, 12u);
    writes.write(block, 23u);
    assert(writes.valid && writes.count == 1);
    writes.commit();
    assert(bozo::decomp::load<uint32_t>(ram, block) == 23);
    writes.write<uint16_t>(block + 3, 0);
    assert(!writes.valid);

    sc3::decomp::Memory invalid{ram};
    cpu.r[8].ud[0] = bozo::kRamSize;
    sc3::decomp::heapHeader(invalid, cpu, tag);
    assert(!invalid.valid);
    assert(bozo::decomp::load<uint32_t>(ram, block) == 23);
}

static void check(bool native)
{
    sc3::memory::enabled = native;
    Runtime runtime;
    auto &memory = runtime.memory;
    auto *ram = memory.ram();
    checkStores(ram);
    assert(ram == memory.flat());
    assert((memory.hostPointer(0, bozo::kRamSize) == nullptr) == native);
    if (!native)
        assert(memory.hostPointer(0, bozo::kRamSize) == ram);

    if constexpr (bozo::kRamSize > bozo::kConsoleRamSize)
    {
        constexpr uint32_t high = bozo::kRamSize - 0x1000;
        constexpr uint32_t low = high & (bozo::kConsoleRamSize - 1);
        bozo::store<uint32_t>(ram, nullptr, &runtime, high, 0x12345678);
        assert(bozo::load<uint32_t>(ram, nullptr, &runtime, 0x80000000u + high) == 0x12345678);
        assert(bozo::decomp::load<uint32_t>(ram, high) == 0x12345678);
        assert(bozo::decomp::load<uint32_t>(ram, low) == 0);
        memory.discardExtended();
        assert(bozo::load<uint32_t>(ram, nullptr, &runtime, high) == 0);
    }
    constexpr uint32_t counter = 0x46e608;
    bozo::store<uint32_t>(ram, nullptr, &runtime, counter, 42);
    for (uint32_t mirror : {0u, 0x20000000u, 0x30000000u, 0x80000000u, 0xa0000000u})
    {
        assert(bozo::decomp::load<uint32_t>(ram, mirror + counter) == 42);
        assert(memory.hostPointer(mirror + counter, 4) == memory.hostPointer(counter, 4));
    }
    bozo::decomp::store<uint32_t>(ram, counter, 91);
    assert(bozo::load<uint32_t>(ram, nullptr, &runtime, counter) == 91);
    assert(memory.hostPointer(bozo::kVu0DataBase, 16) == memory.vu0Data());
    assert(memory.hostPointer(bozo::kScratchpadBase, 16) == memory.scratchpad());

    constexpr uint32_t edge = sc3::memory::frameBase;
    constexpr uint64_t pattern = 0x123456789abcdef0ull;
    bozo::store<uint64_t>(ram, nullptr, &runtime, edge - 4, pattern);
    assert(bozo::load<uint64_t>(ram, nullptr, &runtime, 0x80000000u + edge - 4) == pattern);
    sc3::packet::copyScratchpad(memory, edge - 16, 0, 2, true);
    assert(bozo::decomp::load<uint64_t>(ram, bozo::kScratchpadBase + 12) == pattern);
    sc3::packet::copyScratchpad(memory, 0x10000, 0, 2, false);
    assert(bozo::load<uint64_t>(ram, nullptr, &runtime, 0x1000c) == pattern);

    unsigned visits = 0;
    auto empty = [&](uint8_t *, uint32_t n) { assert(!n); ++visits; };
    memory.visit(0, 0, empty);
    assert(visits == 1);
    uint8_t redirected[32] = {};
    memory.setResolver([](void *data, uint32_t offset, uint32_t n) -> uint8_t * {
        assert(n == 16);
        auto *page = static_cast<uint8_t *>(data);
        if (offset == 0x10010)
            return page;
        if (offset == bozo::kFlatScratchpadOffset + 16)
            return page + 16;
        return nullptr;
    }, redirected);
    memory.visit(0, 0, empty);
    assert(visits == 1);
    redirected[0] = 87;
    sc3::packet::copyScratchpad(memory, 0x10000, 0, 2, true);
    assert(redirected[16] == 87);
    redirected[16] = 56;
    sc3::packet::copyScratchpad(memory, 0x10000, 0, 2, false);
    assert(redirected[0] == 56);
}

int main()
{
    check(true);
    check(false);
}
