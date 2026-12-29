#include "sc3_frame_state.h"
#include "sc3_shadow_state.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    const uint8_t *bytes = ram;
    auto &frame = memory::frameState(ram);
    auto &shadow = memory::shadowState(ram);
    const auto &environment = memory::shadowEnvironment(ram);
    auto first = memory::fighterShadow<1>(ram);
    auto second = memory::fighterShadow<2>(ram);
    set(addr::Game + 0xad0, uint8_t{2});
    assert(frame.shadowBlendMode == 2);
    set(addr::Fighter1Light, -1.5f);
    set(addr::Fighter2Light, 1.25f);
    assert(first.light == -1.5f && second.light == 1.25f);
    set(addr::EnvState, 0x4000u);
    set(addr::EnvSlots, 0x5000u);
    assert(environment.colourSlot(3) == 0x6540);
    set(kRamBytes + 0x24, 0x4310u);
    set(kRamBytes + 0x5c, 0x1234u);
    set(kRamBytes + 0x70, 0x5678u);
    memory::shadowBounds(ram) = {0xffff, 0xffff, 0, 0};
    assert(memory::shadowTask(bytes) == 0x4310);
    assert(memory::load<uint64_t>(bytes, kRamBytes + 0x60) == 0x0000ffff0000ffffull);
    assert(memory::load<uint64_t>(bytes, kRamBytes + 0x68) == 0);
    assert(memory::load<uint32_t>(bytes, kRamBytes + 0x5c) == 0x1234);
    assert(memory::load<uint32_t>(bytes, kRamBytes + 0x70) == 0x5678);

    const auto read = [&](uint32_t at) { return memory::load<uint32_t>(bytes, at); };
    for (unsigned bits = 0; bits < 64; ++bits)
    {
        set(addr::InlineByte, uint8_t(bits & 1));
        set(addr::NoPacketsByte, uint8_t(bits & 2));
        set(0x4158, bits & 4u);
        const bool checkFighters = bits & 8;
        set(addr::ShadowFighter1, bits & 16u);
        set(addr::ShadowFighter2, bits & 32u);
        for (int count : {-128, -1, 0, 1, 127})
            for (unsigned prior = 0; prior < 256; ++prior)
            {
                set(addr::ShadowWanted, int8_t(count));
                set(addr::ShadowFlags, uint8_t(prior));
                const bool start = shadow.begin(frame.inlineEffects != 0);
                assert(start == (!(bits & 1) && count > 0));
                if (!start)
                {
                    assert(!shadow.flags && !shadow.wanted);
                    continue;
                }
                const bool enabled = !frame.noPackets && environment.allowsShadows(read);
                const bool draw = shadow.select(enabled, checkFighters, first.caster != 0, second.caster != 0);
                const bool skip = (bits & 2) || !(bits & 4) || (checkFighters && !(bits & 48));
                constexpr uint8_t byCaster[] = {4, 2, 3, 1};
                const unsigned expected = skip ? (4 | (prior & 1)) : checkFighters ? byCaster[bits >> 4] : 1;
                assert(draw == !skip && shadow.wanted == count);
                assert(memory::load<uint8_t>(bytes, addr::ShadowFlags) == expected);
            }
    }
}

int main()
{
    std::vector<uint8_t> flat(sc3::kRamBytes + 0x4000);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    check(storage.handle());
    assert(!storage.heapBytes());
#endif
}
