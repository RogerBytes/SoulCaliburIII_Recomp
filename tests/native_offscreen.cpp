#include "sc3_display_state.h"
#include "sc3_offscreen_data.h"
#include "sc3_shadow_state.h"
#include "sc3_view.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    constexpr uint32_t page = kRamBytes - 0x40000;
    memory::DepthImage image(3, 2);
    set(page - 13, ~0u);
    image.store(0, 1, 0x12345678);
    image.store(1, 1, 0xaabbccdd);
    image.copyTo(ram, 0x80000000u | (page - 13));
    assert(memory::load<uint32_t>(ram, page - 13) == 0);
    assert(memory::load<uint32_t>(ram, page - 1) == 0x12345678);
    assert(memory::load<uint32_t>(ram, page + 3) == 0xaabbccdd);
    set(kRamBytes, 0x76543210u);
    set(kRamBytes - 4, 0x12345678u);
    image.store(2, 1, 0xabcdef01u);
    image.copyTo(ram, kRamBytes - 20);
    assert(memory::load<uint32_t>(ram, kRamBytes) == 0x76543210u);
    assert(memory::load<uint32_t>(ram, kRamBytes - 4) == 0x12345678u);
    image.copyTo(ram, kRamBytes - 24);
    assert(memory::load<uint32_t>(ram, kRamBytes - 4) == 0xabcdef01u);
    memory::DepthImage oversized(~0u, 64);
    oversized.store(0, 0, 1);
    oversized.copyTo(ram, kRamBytes - 4);
    assert(memory::load<uint32_t>(ram, kRamBytes - 4) == 0xabcdef01u);

    constexpr uint32_t settings = 0x740000 - 0xe2;
    const memory::DisplaySettings display(ram, settings);
    assert(display && !memory::DisplaySettings(ram, 0));
    set(settings + 0xe0, 0.75f);
    set(settings + 0x60, 0x12345678u);
    set(settings + 0x64, 0xff804020u);
    set(settings + 0x68, 0xfeedfaceu);
    assert(display.fade() == 0.75f && display.fogColour() == 0x12345678);
    assert(display.rgba() == 0xff804020 && display.fog() == 0xce);
    const memory::DisplaySettings mirror(ram, settings | 0x80000000u);
    assert(mirror.rgba() == 0xff804020 && mirror.fog() == 0xce);
    set(0, 0x87654321u);
    assert(memory::DisplaySettings(ram, kRamBytes - 0x60).fogColour() == 0);

    set(kRamBytes + 0x24, 0x70003fe0u);
    set(kRamBytes + 4, 0x44332211u);
    const memory::ShadowTask task(ram);
    task.finish();
    assert(memory::load<uint32_t>(ram, kRamBytes + 4) == 0x44330111);
    set(kRamBytes + 0x20, 1u);
    assert(!task.checkFighters());
    set(kRamBytes + 0x20, 0u);
    assert(task.checkFighters());

    constexpr uint32_t slot = 0x800000 - 3;
    set(addr::EnvState, 0x70003f00u);
    set(kRamBytes + 0x58, 1u);
    set(addr::EnvSlots, slot - 0x1510u);
    const memory::ShadowScene scene(ram);
    assert(scene.enabled() && scene.colour(1).address() == slot + 16);
    set(slot, 0x123456789abcdef0ull);
    set(slot + 8, 0x100u);
    set(slot + 12, 0.25f);
    scene.colour(1).copyFrom(scene.colour(0));
    assert(memory::load<uint64_t>(ram, slot + 16) == 0x123456789abcdef0ull);
    assert(memory::load<uint32_t>(ram, slot + 24) == 0x100);
    assert(scene.colour(1).weight() == 0.25f);
    assert(memory::ViewMatrix(ram, slot).unalignedElement(3) == 0.25f);

    constexpr uint32_t packet = 0x900000 - 3;
    set(0x2051, packet);
    const memory::EffectObject object(ram, 0x80002001);
    const memory::EffectPacket grid(ram, object.buffer());
    set(packet, (0xf0003ffbull << 32) | 0x50000004u);
    assert(grid.id() == 5 && grid.qwords() == 4);
    set(packet + 16, (1ull << 60) | (6ull << 47) | (1ull << 46) | 1);
    set(packet + 24, 0xeull);
    set(packet + 32, 0x1234ull);
    set(packet + 40, 0x43ull);
    set(packet + 48, (2ull << 60) | (1ull << 58) | 1);
    set(packet + 56, 0x52ull);
    set(packet + 64, 0x100ull);
    set(packet + 72, 0x200ull);
    using Writes = std::vector<std::pair<uint32_t, uint64_t>>;
    Writes writes;
    const auto put = [&](uint32_t reg, uint64_t value) { writes.emplace_back(reg, value); };
    assert(grid.walk(put));
    assert((writes == Writes{{0, 6}, {0x43, 0x1234}, {2, 0x100}, {5, 0x200}}));
    set(packet, (0xf0003ffbull << 32) | 0x50000003u);
    assert(!grid.walk(put));
    const auto copy = grid.target();
    set(kRamBytes + 0x3ff0, 0x60000001ull);
    set(kRamBytes, (1ull << 60) | 1);
    set(kRamBytes + 8, 0xeull);
    assert(copy.id() == 6 && copy.qwords() == 1 && !copy.walk(put));
    set(kRamBytes, 2ull << 58);
    assert(!copy.walk(put));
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
