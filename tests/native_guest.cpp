#include "sc3_ram.h"
#include "bozo/libs/libraries.h"
#include "bozo/runtime.h"

#include <cassert>
#include <cstring>

int main()
{
    sc3::memory::enabled = true;
    Runtime runtime;
    bozo::libs::Journal journal;
    bozo::libs::Guest guest(runtime, nullptr, &journal);
    bozo::libs::Heap heap;
    constexpr uint32_t base = bozo::kConsoleRamSize;
    if constexpr (bozo::kRamSize == 128u * 1024 * 1024)
    {
        constexpr uint32_t oldEnd = 64u * 1024 * 1024;
        heap.reset(base, oldEnd);
        assert(heap.allocate(16) == base);
        heap.includeExtendedRam();
        heap.includeExtendedRam();
        assert(heap.contains(base, 16));
        assert(heap.totalFree() == bozo::kRamSize - base - 16);
        assert(heap.allocate(bozo::kRamSize - base - 16) == base + 16);
        assert(heap.allocate(16) == 0);
    }
    heap.reset(0x6556c0, 0x1fdff00);
    heap.includeExtendedRam();
    heap.includeExtendedRam();
    assert(heap.totalFree() == 0x1fdff00 - 0x6556c0 + bozo::kRamSize - base);
    assert(heap.allocate(0x2000000, true) == 0);
    assert(heap.allocate(0x1fdff00 - 0x6556c0) == 0x6556c0);
    constexpr uint32_t bytes = 407584;
    const uint32_t block = heap.allocate(bytes);
    assert(block == base);
    assert(heap.contains(block, bytes));
    assert((block & sc3::kRamMask) == block);
    assert(!heap.contains(0x1fdff00, 1));
    std::vector<uint8_t> data(bytes);
    for (uint32_t i = 0; i < bytes; ++i)
        data[i] = static_cast<uint8_t>(i * 13 + 19);
    guest.write(block, data.data(), bytes);
    assert(journal.old.size() == bytes);
    assert(!std::memcmp(guest.in(block, bytes), data.data(), bytes));
    guest.copy(0x1c82260, block, bytes);
    const auto *held = guest.in(0x1c82260, bytes);
    assert(!std::memcmp(held, data.data(), bytes));
    guest.copy(block + 7, block, bytes - 7);
    assert(!std::memcmp(guest.in(block + 7, bytes - 7), data.data(), bytes - 7));
    assert(!std::memcmp(held, data.data(), bytes));
    assert(guest.read32(0) == 0);
    guest.fill(block, 0x55, bytes);
    assert(guest.read32(block + bytes - 4) == 0x55555555);
    assert(guest.read32(0xa0000000u + block) == 0x55555555);
    constexpr char text[] = "crossing a page";
    const uint32_t start = block + 4093;
    guest.write(start, text, sizeof(text));
    assert(guest.stringLength(start) == sizeof(text) - 1);
    assert(guest.stringLength(start, 5) == 5);
    assert(guest.stringLength(0xa0000000u + start) == sizeof(text) - 1);
    assert(guest.string(start) == text);
    assert(heap.release(block));
    assert(heap.allocate(bytes) == block);
    try
    {
        guest.fill(bozo::kRamSize - 1, 0, 2);
        assert(false);
    }
    catch (const bozo::libs::BadAccess &)
    {
    }
}
