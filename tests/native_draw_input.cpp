#include "sc3_display_state.h"
#include "sc3_draw_input.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    constexpr uint32_t base = kRamBytes - 0x40000;
    auto &display = memory::displayState(ram);
    display.screenMode = (base - 0x50) | 0x80000000u;
    display.settings = base - 0x70;
    assert(!display.mode(ram).wide());
    set(base, 0x80000000u);
    assert(display.mode(ram).wide() && memory::displaySettings(ram).horizon() == 0x80000000u);
    assert(memory::displaySettings(ram).testAfter() == 0x30000);
    set(base - 0x60, 1u);
    for (uint64_t flags = 0; flags < 16; ++flags)
    {
        set(base + 0x98, flags);
        assert(memory::displaySettings(ram).testAfter() == ((flags & 12) ? 0x30000u : 0x5002du));
    }
    display.screenMode = 0x70003fb1;
    set(kRamBytes, 0u);
    assert(!display.mode(ram).wide());
    set(kRamBytes, 1u);
    assert(display.mode(ram).wide());

    for (unsigned i = 0; i < 4; ++i)
        set(base - 4 + 4 * i, float(i + 1));
    const memory::DrawVector point(ram, base - 1);
    assert((point.components() == std::array<float, 4>{1, 2, 3, 4}));
    uint32_t xyz[4];
    point.xyz(xyz);
    assert(xyz[0] == 0x3f800000 && xyz[3] == 0x40800000);
    set(kRamBytes + 0x3ffc, 33.5f);
    assert(memory::DrawVector(ram, 0x70003fff).components()[0] == 33.5f);

    const memory::Projection projection(ram);
    const std::array<uint32_t, 4> bits{1, 2, 3, 0x7fc01234};
    projection.setPoint(bits);
    assert(memory::load<uint32_t>(ram, kRamBytes + 0x50) == 1);
    projection.setQ(-4.5f);
    assert(projection.q() == -4.5f && projection.wBits() == bits[3]);
    for (unsigned i = 0; i < 3; ++i)
        assert(memory::load<float>(ram, kRamBytes + 0x50 + 4 * i) == -4.5f);

    memory::EffectMarker(ram, 0x70003fff).writeTag();
    assert(memory::load<uint64_t>(ram, kRamBytes + 0x3ff8) == 0x10000000);
    assert(memory::load<uint64_t>(ram, kRamBytes) == 0);
    memory::EffectMarker(ram, base - 8).writeTag();
    assert(memory::load<uint64_t>(ram, base - 8) == 0x10000000);
    assert(memory::load<uint64_t>(ram, base) == 0);
    assert(memory::load<float>(ram, base + 8) == 4);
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
