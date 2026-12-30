#include "sc3_scratchpad.h"
#include "sc3_packet_buffer.h"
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
    constexpr uint32_t next = block - 64;
    bozo::decomp::store<uint32_t>(ram, block + 24, next);
    bozo::decomp::store<uint32_t>(ram, next + 20, block);
    sc3::decomp::Memory unlink{ram};
    sc3::decomp::unlinkHeapBlock(unlink, cpu);
    assert(unlink.valid && unlink.count == 2);
    assert(unlink.read<uint32_t>(previous + 24) == next);
    assert(unlink.read<uint32_t>(next + 20) == previous);
    assert(bozo::decomp::load<uint32_t>(ram, previous + 24) == block);
    unlink.commit();
    assert(unlink.matches());
    assert(!header.matches());

    sc3::decomp::Memory writes{ram};
    writes.write(block, 12u);
    writes.write(block, 23u);
    assert(writes.valid && writes.count == 1);
    writes.commit();
    assert(bozo::decomp::load<uint32_t>(ram, block) == 23);
    writes.write<uint16_t>(block + 3, 0xabcd);
    assert(writes.valid && writes.read<uint32_t>(block) == 0xcd000017u);
    assert(writes.read<uint8_t>(block + 4) == 0xab);

    sc3::decomp::Memory invalid{ram};
    cpu.r[8].ud[0] = bozo::kRamSize;
    sc3::decomp::heapHeader(invalid, cpu, tag);
    assert(!invalid.valid);
    assert(bozo::decomp::load<uint32_t>(ram, block) == 23);
}

static void checkRing(uint8_t *ram)
{
    constexpr uint32_t header = 0x810000;
    constexpr uint32_t data = bozo::kRamSize - 0x40000 - 7;
    bozo::decomp::store<uint16_t>(ram, header + 2, 0);
    bozo::decomp::store<uint16_t>(ram, header + 4, 3);
    bozo::decomp::store<uint32_t>(ram, header + 8, data);
    sc3::decomp::Memory trial{ram};
    R5900Context cpu{};
    cpu.r[4].ud[0] = header;
    cpu.r[5].ud[0] = 0xdead8001;
    sc3::decomp::pushRing16(trial, cpu);
    assert(trial.valid && trial.read<uint16_t>(header + 2) == 3);
    assert(getRegU32(&cpu, 2) == data + 6 && getRegU32(&cpu, 3) == 3);
    assert(getRegU32(&cpu, 6) == data);
    assert(bozo::decomp::load<uint16_t>(ram, header + 2) == 0);
    sc3::decomp::popRing16(trial, cpu);
    assert(trial.valid && trial.read<uint16_t>(header + 2) == 0);
    assert(getRegU64(&cpu, 2) == 0xffffffffffff8001ull);
    assert(getRegU32(&cpu, 3) == data + 6);
    assert(getRegU32(&cpu, 5) == 0 && getRegU32(&cpu, 6) == 4);
    trial.commit();
    assert(trial.matches() && sc3::memory::load<uint16_t>(ram, data + 6) == 0x8001);
}

static void checkHeapCursor(uint8_t *ram)
{
    constexpr uint32_t heap = 0x470fe0, cursor = 0x471080;
    R5900Context cpu{};
    cpu.r[4].ud[0] = 1;
    cpu.r[5].ud[0] = 0xffff;
    sc3::decomp::Memory reset{ram};
    sc3::decomp::resetHeap(reset, cpu);
    assert(reset.valid && reset.count == 15);
    assert(cpu.r[2].ud[0] == heap);
    reset.commit();

    constexpr uint32_t start = bozo::kRamSize - 0x4000;
    bozo::decomp::store<uint32_t>(ram, heap + 24, start);
    for (uint32_t i = 0; i < 2; ++i)
    {
        bozo::decomp::store<uint32_t>(ram, heap + 4, i);
        cpu.r[4].ud[0] = heap;
        cpu.r[5].ud[0] = 64;
        sc3::decomp::Memory step{ram};
        sc3::decomp::advanceHeapCursor(step, cpu);
        assert(step.valid && step.count == 1);
        assert(cpu.r[2].ud[0] == start + 64 * i);
        assert(cpu.r[3].ud[0] == cursor);
        assert(cpu.r[4].ud[0] == start + 64 * (i + 1));
        step.commit();
        assert(bozo::decomp::load<uint32_t>(ram, cursor) == start + 64 * (i + 1));
    }
    sc3::decomp::Memory pending{ram};
    for (uint32_t i = 2; i < 4; ++i)
    {
        cpu.r[4].ud[0] = heap;
        sc3::decomp::advanceHeapCursor(pending, cpu);
        assert(cpu.r[2].ud[0] == start + 64 * i);
    }
    assert(pending.valid && pending.count == 1);
    assert(pending.read<uint32_t>(cursor) == start + 256);
    assert(bozo::decomp::load<uint32_t>(ram, cursor) == start + 128);

    constexpr uint32_t alternate = bozo::kRamSize - 0x80010;
    sc3::decomp::Memory other{ram};
    other.write<uint32_t>(alternate + 4, 0);
    other.write<uint32_t>(alternate + 24, start + 32);
    cpu.r[4].ud[0] = alternate;
    sc3::decomp::advanceHeapCursor(other, cpu);
    assert(other.valid && cpu.r[2].ud[0] == start + 32);
    assert(other.read<uint32_t>(cursor) == start + 96);
    other.write<uint32_t>(alternate + 4, 1);
    cpu.r[4].ud[0] = alternate;
    sc3::decomp::advanceHeapCursor(other, cpu);
    assert(other.valid && cpu.r[2].ud[0] == start + 96);
    assert(other.read<uint32_t>(cursor) == start + 160);
}

static void checkStoreCapacity(uint8_t *ram, bool native)
{
    constexpr uint32_t edge = bozo::kRamSize - 0x80000;
    constexpr uint32_t block = edge - 0x400;
    sc3::decomp::Memory trial{ram};
    for (uint32_t i = 0; i < 128; ++i)
        trial.write<uint32_t>(block + 4 * i, 100 + i);
    assert(trial.valid && trial.count == 128);
    trial.write<uint16_t>(block + 510, 0x1234);
    assert(trial.valid && trial.count == 128 && trial.read<uint32_t>(block + 508) == 0x123400e3);
    trial.commit();
    assert(trial.matches());

    sc3::decomp::Memory merged{ram};
    for (uint32_t i = 0; i < 17; ++i)
        merged.write<uint32_t>(block + 4 * i, i);
    merged.write<uint64_t>(block, 0x1122334455667788ull);
    assert(merged.valid && merged.count == 16);
    assert(merged.read<uint32_t>(block + 64) == 16);
    merged.write<uint32_t>(block + 68, 17);
    assert(merged.valid && merged.count == 17);
    assert(merged.read<uint64_t>(block + 64) == 0x1100000010ull);

    sc3::decomp::Memory split{ram};
    for (uint32_t i = 0; i < 127; ++i)
        split.write<uint32_t>(block + 4 * i, i);
    const auto boundary = split.view(edge - 2, 4);
    split.write<uint32_t>(boundary, 0, 0xabcdefab);
    assert(split.count == 128 && split.valid == !native);
    if (!native)
    {
        split.write<uint32_t>(block + 508, 9);
        assert(!split.valid);
    }
    assert(trial.matches());
}

static void checkForwarding(uint8_t *ram, uint32_t address)
{
    bozo::decomp::store<uint64_t>(ram, address, 0x1122334455667788ull);
    sc3::decomp::Memory trial{ram};
    trial.write<uint16_t>(address + 1, 0xaabb);
    trial.write<uint32_t>(address + 4, 0xccddeeff);
    assert(trial.read<uint64_t>(address) == 0xccddeeff55aabb88ull);
    assert(trial.read<uint32_t>(address + 2) == 0xeeff55aau);
    assert(trial.read<uint8_t>(address + 6) == 0xdd);
    assert(trial.read<uint8_t>(address + 3) == 0x55);
    assert(trial.valid && !trial.matches());
    assert(bozo::decomp::load<uint64_t>(ram, address) == 0x1122334455667788ull);
    trial.commit();
    assert(trial.matches());
    assert(bozo::decomp::load<uint64_t>(ram, address) == 0xccddeeff55aabb88ull);
    sc3::decomp::Memory nested{ram};
    nested.write<uint64_t>(address, 0x1122334455667788ull);
    nested.write<uint32_t>(address + 4, 0x3f800000);
    assert(nested.valid && nested.count == 1);
    assert(nested.read<uint64_t>(address) == 0x3f80000055667788ull);
    nested.commit();
    assert(nested.matches());
    assert(bozo::decomp::load<uint64_t>(ram, address) == 0x3f80000055667788ull);

    sc3::decomp::Memory replace{ram};
    replace.write<uint8_t>(address, 0x11);
    replace.write<uint16_t>(address - 2, 0xcafe);
    replace.write<uint8_t>(address + 1, 0x22);
    const auto combined = replace.read<uint64_t>(address);
    assert(combined == 0x3f80000055662211ull);
    replace.write<uint64_t>(address, combined | 0x80);
    assert(replace.valid && replace.count == 2);
    assert(replace.read<uint16_t>(address) == 0x2291);
    assert(replace.read<uint16_t>(address - 2) == 0xcafe);
    replace.commit();
    assert(replace.matches());
    assert(bozo::decomp::load<uint64_t>(ram, address) == 0x3f80000055662291ull);
}

static void checkRedirectedStores(uint8_t *ram)
{
    static uint8_t record[8];
    std::memset(record, 0, sizeof(record));
    bozo::decomp::g_nativeAt = [](uint32_t address, uint32_t size) -> uint8_t * {
        const uint32_t offset = address & 0xfff;
        if ((address >> 12 == 2 || address >> 12 == 3) && offset + size <= sizeof(record))
            return record + offset;
        return nullptr;
    };
    sc3::decomp::Memory trial{ram};
    auto wide = trial.view(0x2000, 32);
    assert(!wide.bound());
    trial.write<uint64_t>(wide, 0, 0x1122334455667788ull);
    trial.write<uint32_t>(0x3004, 0xaabbccddu);
    assert(trial.read<uint32_t>(0x3002) == 0xccdd5566u);
    assert(trial.valid && trial.count == 1 && !trial.matches());
    bozo::decomp::g_nativeAt = nullptr;
    trial.commit();
    assert(trial.matches());
    uint64_t value;
    std::memcpy(&value, record, sizeof(value));
    assert(value == 0xaabbccdd55667788ull);
    assert(bozo::decomp::load<uint64_t>(ram, 0x2000) == 0);
    assert(bozo::decomp::load<uint64_t>(ram, 0x3000) == 0);
}

static void checkViews(uint8_t *ram, bool native)
{
    using sc3::decomp::Memory;
    constexpr uint32_t address = bozo::kRamSize - 0x100000;
    Memory trial{ram};
    auto object = trial.view(address, 12);
    assert(object.bound() && !object.fallback);
    trial.write<uint32_t>(object, 4, 0x11223344);
    auto alias = trial.view(address + 6, 2);
    assert(trial.read<uint16_t>(alias, 0) == 0x1122);
    trial.write<uint8_t>(alias, 1, 0xaa);
    assert(trial.read<uint32_t>(address + 4) == 0xaa223344);
    assert(trial.valid && trial.count == 1);
    trial.commit();
    assert(trial.matches());

    Memory split{ram};
    auto across = split.view(address - 8, 16);
    assert(across.bound() && !across.fallback);
    split.write<uint32_t>(across, 7, 0xabcddcba);
    assert(split.read<uint16_t>(object, 0) == 0xcddc);
    assert(split.read<uint32_t>(across, 7) == 0xabcddcba);
    assert(split.valid && split.count == (native ? 2 : 1));

    constexpr uint32_t page = 0x40000;
    Memory pages{ram};
    const auto wide = pages.view(address - 4, page + 8);
    assert(wide.bound() && !wide.fallback);
    assert(wide.segments.size() == (native ? 3 : 0));
    pages.write<uint64_t>(wide, 0, 0x1122334455667788ull);
    pages.write<uint64_t>(wide, page, 0x8877665544332211ull);
    assert(pages.valid && pages.count == (native ? 4 : 2));
    assert(pages.read<uint64_t>(wide, page) == 0x8877665544332211ull);
    assert(pages.read<uint32_t>(wide, page + 4) == 0x88776655u);
    pages.write<uint16_t>(address + page, 0x4321);
    assert(pages.read<uint64_t>(wide, page) == 0x8877432144332211ull);
    assert(pages.read<uint64_t>(wide, 0) == 0x1122334455667788ull);
    pages.commit();
    assert(pages.matches());

    Memory records{ram};
    const auto frame = records.view(sc3::memory::frameBase - 2, sizeof(sc3::memory::FrameState) + 4);
    assert(frame.bound() && !frame.fallback);
    records.write<uint32_t>(frame, 0, 0x12345678);
    records.write<uint32_t>(frame, sizeof(sc3::memory::FrameState), 0x87654321);
    assert(records.read<uint16_t>(frame, 2) == 0x1234);
    assert(records.read<uint32_t>(frame, sizeof(sc3::memory::FrameState)) == 0x87654321);
    assert(records.valid && records.count == (native ? 4 : 2));

    Memory end{ram};
    auto shortBlock = end.view(bozo::kRamSize - 4, 32);
    assert(!shortBlock.bound());
    end.write<uint32_t>(shortBlock, 0, 99);
    assert(end.valid && end.read<uint32_t>(shortBlock, 0) == 99);
    end.read<uint32_t>(shortBlock, 4);
    assert(!end.valid);

    Memory bounds{ram};
    auto small = bounds.view(bozo::kScratchpadBase, 4);
    assert(small.bound());
    bounds.write<uint32_t>(small, 1, 0u);
    assert(!bounds.valid && !bounds.count);
    Memory overflow{ram};
    overflow.read<uint8_t>(overflow.view(address, 16), 0xffffffffu);
    assert(!overflow.valid);
}

static void checkGlobals(uint8_t *ram, bool native)
{
    using sc3::decomp::FrameField;
    using sc3::decomp::HeapField;
    using sc3::decomp::Scratchpad;
    constexpr Scratchpad<0x24> shadowTask;
    constexpr uint32_t taskAddress = bozo::kScratchpadBase + 0x24;
    sc3::decomp::Memory scratch{ram};
    scratch.write<uint32_t>(shadowTask, 0x12345678);
    auto task = scratch.view<4>(shadowTask);
    assert(task.bound() && scratch.read<uint32_t>(taskAddress) == 0x12345678);
    scratch.write<uint16_t>(taskAddress + 2, 0x9876);
    assert(scratch.read<uint32_t>(task, 0) == 0x98765678);
    scratch.write<uint32_t>(Scratchpad<0x3ffc>{}, 0x11223344);
    scratch.commit();
    assert(scratch.matches() && bozo::decomp::load<uint32_t>(ram, taskAddress) == 0x98765678);
    assert(bozo::decomp::load<uint32_t>(ram, bozo::kScratchpadBase + 0x3ffc) == 0x11223344);
    sc3::decomp::Memory beyond{ram};
    beyond.write<uint32_t>(Scratchpad<0x3ffd>{}, 1);
    assert(!beyond.valid && !beyond.count);
    constexpr FrameField<offsetof(sc3::memory::FrameState, number)> frameNumber;
    constexpr HeapField<offsetof(sc3::memory::HeapState, cursor)> cursor;
    R5900Context cpu{};
    cpu.r[4].ud[1] = 0x1122334455667788ull;
    frameNumber.writeAddress(cpu, 4);
    assert(getRegU64(&cpu, 4) == 0x46e608 && cpu.r[4].ud[1] == 0x1122334455667788ull);
    frameNumber.writeBase(cpu, 4);
    assert(getRegU64(&cpu, 4) == 0x470000 && cpu.r[4].ud[1] == 0x1122334455667788ull);
    cursor.writeBase(cpu, 5);
    assert(getRegU64(&cpu, 5) == 0x470000);
    shadowTask.writeAddress(cpu, 6);
    assert(getRegU64(&cpu, 6) == bozo::kScratchpadAt + 0x24);
    sc3::decomp::DataField<0x467fff - sc3::memory::dataBase>::writeBase(cpu, 7);
    sc3::decomp::DataField<0x468000 - sc3::memory::dataBase>::writeBase(cpu, 8);
    assert(getRegU64(&cpu, 7) == 0x460000 && getRegU64(&cpu, 8) == 0x470000);
    sc3::decomp::Memory pointers{ram};
    pointers.writeAddress(cursor, shadowTask);
    assert(pointers.read<uint32_t>(cursor) == bozo::kScratchpadAt + 0x24);
    const auto boundary = pointers.view(0x6556be, 4);
    pointers.writeAddress(boundary, 0, frameNumber);
    assert(pointers.read<uint32_t>(boundary, 0) == 0x46e608);
    pointers.commit();
    assert(pointers.valid && pointers.matches());
    constexpr sc3::decomp::DataField<0> first;
    constexpr sc3::decomp::DataField<sc3::memory::dataSize - 2> last;
    sc3::decomp::Memory fields{ram};
    fields.write<uint32_t>(first, 0x11223344);
    fields.write<uint32_t>(last, 0xaabbccdd);
    assert(fields.read<uint32_t>(sc3::memory::dataBase) == 0x11223344);
    assert(fields.read<uint16_t>(0x6556c0) == 0xaabb);
    assert(fields.valid && fields.count == (native ? 3 : 2));
    fields.commit();
    assert(fields.matches());
    sc3::decomp::Memory trial{ram};
    trial.write<uint32_t>(frameNumber, 72);
    trial.write<uint32_t>(cursor, 0x1234);
    assert(trial.read<uint32_t>(0x46e608) == 72);
    trial.write<uint16_t>(0x471082, 0x64);
    assert(trial.read<uint32_t>(cursor) == 0x641234);
    assert(trial.valid && trial.count == 2);
    trial.commit();
    assert(trial.matches());
    if (native)
    {
        auto *storage = reinterpret_cast<sc3::memory::Storage *>(ram);
        assert(storage->frame.number == 72 && storage->allocator.cursor == 0x641234);
        sc3::decomp::Memory crossing{ram};
        crossing.write<uint32_t>(FrameField<0x4e>{}, 0x11223344);
        assert(crossing.valid && crossing.count == 2);
        assert(crossing.read<uint32_t>(0x46e60e) == 0x11223344);
        crossing.commit();
        assert(sc3::memory::load<uint32_t>(ram, 0x46e60e) == 0x11223344);
    }

    static uint32_t redirected;
    redirected = 0;
    bozo::decomp::g_nativeAt = [](uint32_t address, uint32_t n) -> uint8_t * {
        return (address == 0x46e608 || address == taskAddress) && n == 4 ? reinterpret_cast<uint8_t *>(&redirected) : nullptr;
    };
    sc3::decomp::Memory hooked{ram};
    hooked.write<uint32_t>(frameNumber, 23);
    assert(hooked.read<uint32_t>(shadowTask) == 23);
    auto redirectedTask = hooked.view<4>(shadowTask);
    assert(!redirectedTask.bound() && hooked.read<uint32_t>(redirectedTask, 0) == 23);
    hooked.write<uint32_t>(redirectedTask, 0, 29);
    assert(hooked.count == 1 && hooked.read<uint32_t>(frameNumber) == 29);
    hooked.commit();
    assert(redirected == 29);
    bozo::decomp::g_nativeAt = nullptr;
    assert(bozo::decomp::load<uint32_t>(ram, 0x46e608) == 72);
    assert(bozo::decomp::load<uint32_t>(ram, taskAddress) == 0x98765678);
}

static void checkMeshLights(uint8_t *ram)
{
    constexpr uint32_t src = bozo::kScratchpadBase + 0x1e0;
    constexpr uint32_t header = bozo::kRamSize - 0x40000 - 0x60;
    for (uint32_t i = 0; i < 16; ++i)
        bozo::decomp::store<uint64_t>(ram, src + 8 * i, 0x1234000000000000ull + i);
    R5900Context cpu{};
    cpu.r[4].ud[0] = header;
    sc3::decomp::Memory trial{ram};
    sc3::decomp::copyMeshLights(trial, cpu);
    assert(trial.valid && trial.count == 12);
    assert(getRegU32(&cpu, 4) == header + 0x80 && getRegU32(&cpu, 7) == header + 0x40);
    assert(getRegU32(&cpu, 6) == src && getRegU32(&cpu, 8) == src + 0x40);
    assert(cpu.r[5].ud[0] == 0x1234000000000007ull);
    assert(cpu.r[2].ud[1] == 0x123400000000000dull && cpu.r[3].ud[1] == 0x123400000000000full);
    trial.commit();
    for (uint32_t i = 0; i < 16; ++i)
        assert(bozo::decomp::load<uint64_t>(ram, header + 0x40 + 8 * i) == 0x1234000000000000ull + i);

    cpu.r[4].ud[0] = 0x800001;
    sc3::decomp::Memory partial{ram};
    sc3::decomp::copyMeshLights(partial, cpu);
    assert(partial.valid);
    for (unsigned i = 0; i < 63; ++i)
        assert(partial.read<uint8_t>(0x800041 + i) == bozo::decomp::load<uint8_t>(ram, src + i));
    for (unsigned i = 64; i < 128; ++i)
        assert(partial.read<uint8_t>(0x800040 + i) == bozo::decomp::load<uint8_t>(ram, src + i));
}

static void checkPacketBuffer(uint8_t *scratchpad)
{
    using namespace sc3::packet;
    auto &packet = buffer(scratchpad);
    std::memset(scratchpad, 0, sizeof(PacketBuffer));
    assert(packet.begin(17) == 0);
    constexpr uint32_t base = bozo::kScratchpadBase;
    const uint32_t expected[] = {base + 0x3fc0, 0, base + 0x3fc0, base + 0x3fe0,
                                 base + 0x80, 0x3fc0, 32, 0x3f40};
    assert(!std::memcmp(scratchpad, expected, sizeof(expected)));
    flipBuffer(scratchpad);
    assert(packet.writeAt == base + 0x3fe0 && packet.half == 1);
    assert(packet.begin(32) == 0 && packet.half == 1);
    flipBuffer(scratchpad);
    assert(!std::memcmp(scratchpad, expected, sizeof(expected)));
    assert(packet.begin(0x1fc1) == -1);
    assert(!std::memcmp(scratchpad, expected, sizeof(expected)));
    assert(packet.begin(0x1fc0) == 0);
    assert(packet.fixedSize == 0 && packet.fixedArea == 0 && packet.writeAt == base + 0x80);
    packet.half = 3;
    packet.flip([](uint32_t offset) { assert(offset == 16); return 42u; });
    assert(packet.writeAt == 42 && packet.half == 2);
}

static void checkClip()
{
    R5900Context cpu{};
    Vu0Vector reference{}, point{};
    reference.f[3] = -1.0f;
    point.f[0] = 2.0f;
    point.f[1] = -2.0f;
    point.f[2] = 1.0f;
    cpu.vu0_clip_flags = 0xff0123;
    sc3::decomp::clipVector(cpu, point, reference);
    assert(cpu.vu0_clip_flags == ((0xff0123u << 6) & 0xffffffu) + 9);
    point.f[0] = -1.0f;
    point.f[1] = 1.0f;
    point.f[2] = -2.0f;
    for (unsigned i = 0; i < 3; ++i)
        sc3::decomp::clipVector(cpu, point, reference);
    assert(cpu.vu0_clip_flags == ((9u << 18) | (32u << 12) | (32u << 6) | 32u));
}

static void checkIndexedFields(uint8_t *ram, bool native)
{
    using namespace sc3::decomp;
    constexpr uint32_t base = sc3::memory::frameBase;
    constexpr uint32_t counter = offsetof(sc3::memory::FrameState, number);
    Memory trial{ram};
    const auto row = trial.indexed<8>(FrameField<8>{}, counter - 8);
    trial.write<uint32_t>(row, 0, 0x12345678);
    assert(trial.read<uint32_t>(FrameField<counter>{}) == 0x12345678);
    const auto backward = trial.indexed<4>(FrameField<counter + 4>{}, 0u - 4);
    assert(trial.read<uint32_t>(backward, 0) == 0x12345678);
    if (native)
    {
        auto *storage = reinterpret_cast<sc3::memory::Storage *>(ram);
        assert(row.start.direct == reinterpret_cast<uint8_t *>(&storage->frame.number));
    }

    const auto split = trial.indexed<8>(FrameField<8>{}, 0u - 12);
    assert(split.segments.empty() != native);
    trial.write<uint64_t>(split, 0, 0xabcdef0123456789ull);
    assert(trial.read<uint64_t>(base - 4) == 0xabcdef0123456789ull);
    const auto scratch = trial.indexed<4>(Scratchpad<0x40>{}, 0u - 32);
    trial.write<uint32_t>(scratch, 0, 0x99887766u);
    assert(trial.read<uint32_t>(Scratchpad<0x20>{}) == 0x99887766u);
    assert(trial.valid);

    static uint32_t redirected = 0x13572468;
    bozo::decomp::g_nativeAt = [](uint32_t at, uint32_t n) -> uint8_t * {
        return at == base + counter && n == 4 ? reinterpret_cast<uint8_t *>(&redirected) : nullptr;
    };
    const auto custom = trial.indexed<4>(FrameField<0>{}, counter);
    assert(!custom.bound() && trial.read<uint32_t>(custom, 0) == redirected);
    bozo::decomp::g_nativeAt = nullptr;

    const auto outside = trial.indexed<4>(Scratchpad<0x40>{}, bozo::kScratchpadSize - 0x42);
    trial.read<uint32_t>(outside, 0);
    assert(!trial.valid);
}

static void checkOverlappingStores(uint8_t *ram)
{
    for (uint32_t edge : {sc3::memory::frameBase, bozo::kRamSize - 0x40000, bozo::kRamSize - 0x1000})
    {
        const uint32_t base = edge - 12;
        uint8_t expected[24], saved[24];
        for (uint32_t i = 0; i < sizeof(expected); ++i)
            saved[i] = expected[i] = bozo::decomp::load<uint8_t>(ram, base + i);
        for (uint32_t first = 0; first <= 16; ++first)
            for (uint32_t second = 0; second <= 16; ++second)
            {
                sc3::decomp::Memory trial{ram};
                const uint64_t a = 0x123456789abcdef0ull + first;
                const uint64_t b = 0xfedcba9876543200ull + second;
                trial.write<uint64_t>(base + first, a);
                trial.write<uint64_t>(0x30000000u + base + second, b);
                std::memcpy(expected + first, &a, sizeof(a));
                std::memcpy(expected + second, &b, sizeof(b));
                for (uint32_t i = 0; i < sizeof(expected); ++i)
                    assert(trial.read<uint8_t>(base + i) == expected[i]);
                assert(trial.valid);
                trial.commit();
                assert(trial.matches());
            }
        for (uint32_t i = 0; i < sizeof(saved); ++i)
            bozo::decomp::store<uint8_t>(ram, base + i, saved[i]);
    }
}

static void checkAlignedRecords(uint8_t *ram)
{
    using sc3::decomp::Memory;
    constexpr uint32_t edge = bozo::kRamSize - 0x40000;
    R5900Context cpu{};
    Memory::Bindings bindings;
    for (unsigned lane = 0; lane < 16; ++lane)
    {
        Memory trial{ram};
        trial.bindings = &bindings;
        cpu.r[4].ud[0] = 0x30000000u + edge + lane;
        const auto quad = trial.aligned<16>(cpu, 4, 0, -16, 32);
        assert(quad.lane == lane);
        trial.write<uint64_t>(quad, 12, 0x0123456789abcdefull);
        const auto word = trial.aligned<4>(edge + lane, 3, -4, 4);
        const auto pair = trial.aligned<8>(cpu, 4, 7, -8, 8);
        const uint32_t address = edge + lane - 1;
        assert(word.lane == (address & 3) && pair.lane == (address & 7));
        assert(trial.read<uint32_t>(word, 0) == trial.read<uint32_t>(address & ~3u));
        assert(trial.read<uint64_t>(pair, 0) == trial.read<uint64_t>(address & ~7u));
        assert(trial.valid);
    }
    Memory wrapped{ram};
    const auto first = wrapped.aligned<8>(0xffffffffu, 3, 0, 8);
    wrapped.write<uint32_t>(first, 0, 0x1234);
    assert(first.lane == 2 && wrapped.read<uint32_t>(0) == 0x1234 && wrapped.valid);
}

static void checkStack(uint8_t *ram, bool native)
{
    using sc3::decomp::Memory;
    constexpr uint32_t edge = bozo::kRamSize - 0x180000;
    constexpr uint32_t base = edge + 0x40;
    R5900Context cpu{};
    cpu.r[29].ud[0] = base + 64;
    Memory::Bindings bindings;
    Memory setup{ram};
    setup.bindings = &bindings;
    const auto frame = setup.frame(cpu, -64, 64);
    cpu.r[4].ud[0] = 0x30000000u + base + 16;
    const auto record = setup.record(cpu, 4, -8, 24);
    setup.write<uint32_t>(frame, 16, 0x1234);
    assert(setup.read<uint32_t>(base + 16) == 0x1234);
    assert(setup.read<uint32_t>(record, 8) == 0x1234);
    assert((bindings.frame.ram == ram) == native);
    assert((bindings.record.ram == ram) == native);
    setup.commit();

    bozo::decomp::store<uint32_t>(ram, base + 16, 0x5678);
    cpu.r[29].ud[0] = base;
    Memory after{ram};
    after.bindings = &bindings;
    const auto restored = after.frame(cpu, 16, 8);
    assert(after.read<uint32_t>(restored, 0) == 0x5678);
    cpu.r[16].ud[0] = base;
    const auto saved = after.record(cpu, 16, 16, 4);
    assert(after.read<uint32_t>(saved, 0) == 0x5678);
    if (native)
    {
        assert(bindings.frame.base == base && bindings.frame.size == 64);
        assert(restored.start.owner() == bindings.frame.start.owner());
        assert(bindings.record.base == base + 8 && bindings.record.size == 24);
        assert(saved.start.owner() == bindings.record.start.owner());
    }

    static uint32_t redirected = 0x87654321;
    bozo::decomp::g_nativeAt = [](uint32_t at, uint32_t n) -> uint8_t * {
        return at == base + 16 && n == 4 ? reinterpret_cast<uint8_t *>(&redirected) : nullptr;
    };
    const auto custom = after.frame(cpu, 16, 4);
    assert(!custom.bound() && after.read<uint32_t>(custom, 0) == redirected);
    const auto mapped = after.record(cpu, 4, 0, 4);
    assert(!mapped.bound() && after.read<uint32_t>(mapped, 0) == redirected);
    bozo::decomp::g_nativeAt = nullptr;

    cpu.r[29].ud[0] = edge;
    const auto split = after.frame(cpu, -8, 16);
    assert(split.segments.empty() != native);
    after.write<uint64_t>(split, 4, 0x1122334455667788ull);
    assert(after.read<uint64_t>(edge - 4) == 0x1122334455667788ull);
    cpu.r[16].ud[0] = edge;
    const auto across = after.record(cpu, 16, -4, 8);
    assert(after.read<uint64_t>(across, 0) == 0x1122334455667788ull);
    cpu.r[16].ud[0] = base + 0x40000;
    const auto other = after.record(cpu, 16, 0, 4);
    assert(after.read<uint32_t>(other, 0) == 0);
    if (native)
        assert(bindings.record.base == base + 0x40000 && bindings.frame.base == base);
    cpu.r[29].ud[0] = base + 0x40000;
    const auto changed = after.frame(cpu, 16, 8);
    assert(after.read<uint32_t>(changed, 0) == 0);
    if (native)
        assert(bindings.frame.base == base + 0x40010 && bindings.frame.size == 8);
    cpu.r[29].ud[0] = bozo::kRamSize;
    const auto outside = after.frame(cpu, 0, 4);
    after.read<uint32_t>(outside, 0);
    assert(!after.valid);
}

static void check(bool native)
{
    sc3::memory::enabled = native;
    Runtime runtime;
    auto &memory = runtime.memory;
    auto *ram = memory.ram();
    checkPacketBuffer(memory.scratchpad());
    if (native)
    {
        const auto *storage = reinterpret_cast<const sc3::memory::Storage *>(ram);
        const auto before = storage->heapBytes();
        sc3::decomp::Memory trial{ram};
        trial.write<uint16_t>(bozo::kRamSize - 2, 0x1234);
        assert(trial.read<uint32_t>(bozo::kRamSize - 4) == 0x12340000u);
        constexpr uint32_t other = bozo::kRamSize - 0x40000 - 2;
        assert(trial.read<uint16_t>(other) == 0);
        trial.write<uint16_t>(other, 0x5678);
        assert(trial.count == 2 && !trial.matches());
        assert(trial.valid && storage->heapBytes() == before);
        bozo::decomp::store<uint16_t>(ram, other, 0x5678);
        bozo::decomp::store<uint16_t>(ram, bozo::kRamSize - 2, 0x1234);
        assert(trial.matches());
    }
    checkRedirectedStores(ram);
    checkIndexedFields(ram, native);
    checkStack(ram, native);
    checkAlignedRecords(ram);
    checkOverlappingStores(ram);
    checkViews(ram, native);
    checkForwarding(ram, bozo::kRamSize - 8);
    sc3::decomp::Memory split{ram};
    constexpr uint32_t pageEnd = bozo::kRamSize - 0x40000;
    split.write<uint32_t>(pageEnd - 1, 0x76543210);
    assert(split.valid && split.count == (native ? 2 : 1));
    assert(split.read<uint32_t>(pageEnd - 1) == 0x76543210);
    assert(split.read<uint16_t>(pageEnd) == 0x5432);
    split.commit();
    assert(sc3::memory::load<uint32_t>(ram, pageEnd - 1) == 0x76543210);
    checkForwarding(ram, bozo::kScratchpadBase + 0x100);
    checkStores(ram);
    checkStoreCapacity(ram, native);
    checkHeapCursor(ram);
    checkRing(ram);
    checkGlobals(ram, native);
    checkMeshLights(ram);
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
        sc3::decomp::Memory trial{ram};
        const auto mirrored = trial.view(mirror + counter, 4);
        assert(mirrored.bound() && trial.read<uint32_t>(mirrored, 0) == 42);
        trial.write<uint32_t>(mirrored, 0, 77);
        assert(trial.read<uint32_t>(counter) == 77);
        trial.write<uint32_t>(counter, 78);
        assert(trial.read<uint32_t>(mirror + counter) == 78 && trial.valid);
        assert(bozo::decomp::load<uint32_t>(ram, counter) == 42);
    }
    sc3::decomp::Memory device{ram};
    device.read<uint32_t>(0xb0000000u);
    assert(!device.valid);
    sc3::decomp::Memory pastEnd{ram};
    pastEnd.write<uint64_t>(0x30000000u + bozo::kRamSize - 4, 1);
    assert(!pastEnd.valid);
    bozo::decomp::store<uint32_t>(ram, counter, 91);
    assert(bozo::load<uint32_t>(ram, nullptr, &runtime, counter) == 91);
    assert(memory.hostPointer(bozo::kVu0DataBase, 16) == memory.vu0Data());
    assert(memory.hostPointer(bozo::kScratchpadBase, 16) == memory.scratchpad());

    constexpr uint32_t edge = sc3::memory::frameBase;
    constexpr uint64_t pattern = 0x123456789abcdef0ull;
    bozo::store<uint64_t>(ram, nullptr, &runtime, edge - 4, pattern);
    assert(bozo::load<uint64_t>(ram, nullptr, &runtime, 0x80000000u + edge - 4) == pattern);
    sc3::decomp::Memory mirrors{ram};
    const auto alias = mirrors.view(0x30000000u + edge - 4, 8);
    assert(mirrors.read<uint64_t>(alias, 0) == pattern);
    mirrors.write<uint64_t>(0x20000000u + edge - 4, ~pattern);
    assert(mirrors.read<uint64_t>(alias, 0) == ~pattern && mirrors.valid);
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

static void checkDispatch(bool native, const char *expected)
{
    sc3::memory::enabled = native;
    sc3::memory::Storage storage;
    static int originals = 0, replacements = 0;
    auto original = [](uint8_t *, R5900Context *cpu, Runtime *, uint32_t) {
        ++originals;
        cpu->pc = getRegU32(cpu, 31);
        cpu->r[2].ud[0] = 77;
    };
    auto leaf = [](sc3::decomp::Memory &trial, R5900Context &cpu) {
        ++replacements;
        cpu.r[2].ud[0] = 77;
        if (cpu.r[4].ud[0])
        {
            trial.write<uint32_t>(0x1000, 99);
            trial.read<uint32_t>(bozo::kRamSize);
        }
    };
    R5900Context cpu{};
    cpu.r[31].ud[0] = 0x1234;
    auto call = [&](uint32_t entry) {
        cpu.r[2].ud[0] = 0;
        sc3::decomp::run(0x100008, storage.handle(), &cpu, nullptr, entry, original, leaf);
        assert(cpu.r[2].ud[0] == 77 && cpu.pc == 0x1234);
    };
    const int usesOriginal = std::strcmp(expected, "on") != 0;
    const int usesLeaf = std::strcmp(expected, "off") != 0;
    call(0);
    assert(originals == usesOriginal && replacements == usesLeaf);
    call(0x10000c);
    assert(originals == usesOriginal + 1 && replacements == usesLeaf);
    cpu.r[4].ud[0] = 1;
    call(0);
    assert(originals == usesOriginal + 2 && replacements == 2 * usesLeaf);
    assert(sc3::memory::load<uint32_t>(storage.handle(), 0x1000) == 0);

    auto prepare = [](uint8_t *, R5900Context *cpu, Runtime *, uint32_t) {
        ++originals;
        cpu->pc = 0x100010;
        cpu->r[2].ud[0] = 77;
    };
    originals = replacements = 0;
    for (unsigned invalid = 0; invalid < 2; ++invalid)
    {
        cpu.r[4].ud[0] = invalid;
        cpu.r[2].ud[0] = 0;
        cpu.pc = 0;
        sc3::decomp::run(0x100010, storage.handle(), &cpu, nullptr, 0, prepare, leaf, sc3::decomp::Exit::Tail);
        assert(cpu.pc == 0x100010 && cpu.r[2].ud[0] == 77 && cpu.r[31].ud[0] == 0x1234);
        assert(sc3::memory::load<uint32_t>(storage.handle(), 0x1000) == 0);
    }
    assert(originals == usesOriginal + 1 && replacements == 2 * usesLeaf);

    auto resume = [](uint8_t *, R5900Context *cpu, Runtime *, uint32_t) {
        ++originals;
        cpu->r[2].ud[0] = 77;
    };
    originals = replacements = 0;
    for (unsigned invalid = 0; invalid < 2; ++invalid)
    {
        cpu.r[4].ud[0] = invalid;
        cpu.r[2].ud[0] = 0;
        cpu.pc = 0x100028;
        sc3::decomp::run(0x100010, storage.handle(), &cpu, nullptr, 0, resume, leaf, sc3::decomp::Exit::Continue);
        assert(cpu.pc == 0x100028 && cpu.r[2].ud[0] == 77 && cpu.r[31].ud[0] == 0x1234);
        assert(sc3::memory::load<uint32_t>(storage.handle(), 0x1000) == 0);
    }
    assert(originals == usesOriginal + 1 && replacements == 2 * usesLeaf);

    auto decide = [](uint8_t *, R5900Context *cpu, Runtime *, uint32_t) -> uint64_t {
        ++originals;
        cpu->pc = 0x100010;
        return getRegU32(cpu, 5);
    };
    auto guarded = [](sc3::decomp::Memory &trial, R5900Context &cpu) {
        ++replacements;
        trial.transfer = getRegU32(&cpu, 5);
        if (cpu.r[4].ud[0])
        {
            trial.transfer = 9;
            trial.write<uint32_t>(0x1000, 88);
            trial.read<uint32_t>(bozo::kRamSize);
        }
    };
    originals = replacements = 0;
    cpu.r[31].ud[0] = 0x100010;
    for (unsigned route = 0; route <= 2; ++route)
    {
        cpu.r[4].ud[0] = route == 2;
        cpu.r[5].ud[0] = route;
        cpu.pc = 0;
        const auto result = sc3::decomp::runGuarded(0x100010, storage.handle(), &cpu, nullptr, 0, decide, guarded);
        assert(result == route && cpu.pc == 0x100010);
        assert(sc3::memory::load<uint32_t>(storage.handle(), 0x1000) == 0);
    }
    const auto resumed = sc3::decomp::runGuarded(0x100010, storage.handle(), &cpu, nullptr, 0x100018, decide, guarded);
    assert(resumed == 2 && originals == 2 * usesOriginal + 2 && replacements == 3 * usesLeaf);
}

int main(int argc, char **argv)
{
    if (argc == 3)
    {
        checkDispatch(!std::strcmp(argv[1], "native"), argv[2]);
        return 0;
    }
    checkClip();
    check(true);
    check(false);
}
