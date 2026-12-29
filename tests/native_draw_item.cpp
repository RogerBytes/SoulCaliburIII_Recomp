#include "sc3_draw_item.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    constexpr uint32_t base = 0x800000 - 0x10;
    constexpr uint32_t entries = kRamBytes - 0x40000 - 0x50;
    const memory::DrawItem item(ram, 0x80000000u | base);
    assert(item.rawAlpha() == 0 && item.alpha() == 0x2a);
    assert(!item.vertices() && !item.sprites() && !item.stTable() && !item.active());
    set(base, uint64_t{0x100000042});
    set(base + 8, uint16_t{257});
    set(base + 0xa, uint8_t{0x83});
    set(base + 0xc, entries);
    set(base + 0x10, 0x70003ff0u);
    set(base + 0x14, 0x123400u);
    set(base + 0x18, uint8_t{5});
    set(base + 0x1a, uint8_t{3});
    set(base + 0x1c, 0xc0800201u);
    set(base + 0x28, -1.5f);
    set(base + 0x30, 0x55667788u);
    item.setPrim(2);
    item.setMeanW(7.5f);
    assert(item.alpha() == 0x100000042 && item.count() == 257 && item.mode() == 0x83);
    assert(item.prim() == 2 && memory::load<uint8_t>(ram, base + 0xb) == 2);
    assert(item.file() == 0x123400 && item.page() == 5 && item.uploads() == 3 && item.head() == 1);
    assert(item.transform() == 2 && item.options() == 2 && item.active() && item.flags() == 0xc0);
    assert(item.depth() == -1.5f && item.stOffset()[2] == -1.5f && item.stOffset()[3] == 7.5f);
    assert(memory::load<uint32_t>(ram, base + 0x30) == 0x55667788);
    set(base + 0x14, 0x234500u);
    assert(item.file() == 0x234500);

    set(kRamBytes + 0x3ff0, 0.25f);
    set(kRamBytes, 0.5f);
    assert(item.matrix().row(0)[0] == 0.25f && item.matrix().row(1)[0] == 0.5f);
    set(base + 0x10, 0x70003ffdu);
    for (unsigned i = 0; i < 4; ++i)
        set(kRamBytes + ((0x3ffc + 4 * i) & 0x3fff), 123u + i);
    const auto st = item.stTable();
    assert((st[0].row(0) == std::array<uint32_t, 4>{123, 124, 125, 126}));
    set(kRamBytes + 0x6c, 99u);
    assert(st[1].row(3)[0] == 99);
    set(addr::ObjectSt + 0x14, 0xabcdefu);
    assert(item.pageSt()[0].row(1)[1] == 0xabcdef);

    const auto strip = item.vertices();
    assert(strip && strip.aligned());
    set(entries + 0x40, 4.5f);
    set(entries + 0x4c, 0xffffu);
    set(entries + 0x58, 2.5f);
    set(entries + 0x60, 3.5f);
    assert(strip[1].st()[0] == 4.5f && strip[1].restart() == 0xffff);
    assert(strip[1].position()[2] == 2.5f && strip[1].z() == 2.5f && strip[1].colour()[0] == 3.5f);

    const auto sprite = item.sprites()[1];
    constexpr uint32_t row = entries + 0x50;
    set(row + 0x20, 0x7000008fu);
    set(kRamBytes + 0x80, 10.0f);
    set(row + 0x30, 12.0f);
    set(row + 0x34, 13.0f);
    set(row + 0x38, 14.0f);
    set(row + 0x3c, 15.0f);
    set(row + 0x40, 16.0f);
    set(row + 0x48, 0x07821234u);
    set(row + 0x4c, 0x3ffu);
    assert(sprite.position()[2] == 2.5f && sprite.z() == 2.5f && sprite.offset()[0] == 3.5f);
    assert(sprite.flags() == 0x82 && sprite.rgba() == 0x7000008f && sprite.colour()[0] == 10.0f);
    set(row + 0x4a, uint8_t{4});
    set(row + 0x20, 11.0f);
    assert(sprite.colour()[0] == 11.0f);
    assert(sprite.width() == 12 && sprite.height() == 13 && sprite.depthScale() == 14 && sprite.angle() == 15);
    assert(sprite.size()[2] == 14 && sprite.scale()[0] == 16 && sprite.stIndex() == 0x1234);
    assert(sprite.texture() == 7 && sprite.order() == 3 && sprite.active());
    sprite.setW(2.0f);
    assert(sprite.offset()[3] == 2.0f);
    sprite.setWBits(0x7fc00123);
    assert(memory::load<uint32_t>(ram, row + 0x1c) == 0x7fc00123 && sprite.colour()[0] == 11);
    set(base + 0xc, entries + 1);
    assert(!item.vertices().aligned() && strip.aligned());

    const memory::DrawList<memory::LabelEntry> labels(ram, 0x70003fd0u);
    for (unsigned i = 0; i < 9; ++i)
        set(kRamBytes + ((0x3ff8 + 4 * i) & 0x3fff), float(i + 1));
    set(kRamBytes + 0x10, 0x12345678u);
    set(kRamBytes + 0x1c, uint8_t{255});
    const auto label = labels[1];
    assert(label.pass() == -1 && label.x() == 1 && label.y() == 2 && label.rgba() == 0x12345678);
    assert(label.s0() == 3 && label.t0() == 4 && label.s1() == 5 && label.t1() == 6);
    assert(label.width() == 8 && label.height() == 9);

    constexpr uint32_t unaligned = 0x900000 - 3;
    const memory::ShadowVolume shadow(ram, unaligned);
    const memory::DrawItem aligned(ram, unaligned);
    set(unaligned, uint64_t{0x42});
    set(unaligned + 7, uint8_t{0});
    set(unaligned + 8, uint16_t{0x1234});
    assert(shadow.rawAlpha() == 0x42 && shadow.count() == 0x1234 && aligned.count() == 0x3400);
    set(unaligned + 0x2b, uint8_t{0x77});
    shadow.setMeanW(-1.0f);
    assert(memory::load<float>(ram, unaligned + 0x2c) == -1.0f);
    assert(memory::load<uint8_t>(ram, unaligned + 0x2b) == 0x77);
    aligned.setMeanW(1.0f);
    assert(memory::load<float>(ram, unaligned + 0x2b) == 1.0f);
}

int main()
{
    std::vector<uint8_t> flat(sc3::kRamBytes + 0x4000);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    const sc3::memory::DrawItem empty(storage.handle(), 0x800000);
    assert(!empty.active() && !empty.sprites() && !storage.heapBytes());
    check(storage.handle());
#endif
}
