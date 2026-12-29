#include "sc3_view.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    using memory::DrawView;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    constexpr uint32_t base = 0x800000 - 0x450;
    constexpr uint32_t matrix = kRamBytes - 0x40000 - 0x20;
    set(addr::View, 0x80000000u | base);
    set(base + 0x448, matrix);
    set(base + 0x454, matrix + 4);
    set(base + 0x460, 0x70003ff0u);
    set(base + 0x3d4, 223.5f);
    for (unsigned i = 0; i < 16; ++i)
        set(matrix + i * 4, float(i + 1));
    for (unsigned i = 0; i < 4; ++i)
    {
        set(base + 0x380 + i * 4, 1.5f + i);
        set(base + 0x390 + i * 4, static_cast<int16_t>(int(i) - 2));
    }

    const auto view = DrawView::active(ram);
    assert(view.offscreenMatrixLink() == matrix);
    assert(view.width() == 1.5f && view.horizonY() == 223.5f);
    for (unsigned i = 0; i < 4; ++i)
    {
        assert(view.scale()[i] == 1.5f + i);
        assert(view.colourScale()[2 * i] == int(i) - 2);
        assert(view.colourScale(i) == int(i) - 2);
        for (unsigned j = 0; j < 4; ++j)
            assert(view.matrix3d().row(i)[j] == view.matrix3d().element(4 * i + j));
    }
    assert(view.matrix3d().row(3)[3] == 16.0f);
    assert(view.projection().row(1)[0] == 5.0f && view.projection().element(4) == 6.0f);
    set(kRamBytes + 0x3ffc, 17.0f);
    set(kRamBytes, 18.0f);
    assert(view.matrix2d().row(0)[3] == 17.0f);
    assert(view.matrix2d().row(1)[0] == 18.0f && view.matrix2d().element(4) == 18.0f);

    set(addr::EffectCamera + 0x28, -2.0f);
    assert(memory::effectCamera(ram).position[2] == -2.0f);
    set(addr::XyoffsetShadow + 0x28, 0xffff7600u);
    set(addr::XyoffsetShadow + 0x2c, 0xffff77e0u);
    assert(memory::contextOffset(ram).x == 0x7600 && memory::contextOffset(ram).y == 0x77e0);

    constexpr uint32_t effectBase = 0x70003f80;
    set(kRamBytes + 0x3f84, 0x1234u);
    set(kRamBytes + 0x3f98, 320.0f);
    set(kRamBytes + 0x3f9c, 224.0f);
    set(kRamBytes + 0x3ff8, 3.0f);
    set(kRamBytes + 0x3ffc, 0.5f);
    set(kRamBytes + 0x08, 12.0f);
    set(kRamBytes + 0x14, 14.0f);
    for (unsigned i = 0; i < 4; ++i)
    {
        set(kRamBytes + 0x68, (uint64_t(i & 1) << 24) | (uint64_t(i >> 1) << 32));
        const auto effect = DrawView(ram, effectBase).effect();
        assert(effect.file == 0x1234 && effect.halfWidth == 320.0f && effect.halfHeight == 224.0f);
        assert(effect.lightHeight == 3.0f && effect.above[1] == 7.0f && effect.below[2] == 6.0f);
        assert(effect.above[3] == 0 && effect.below[3] == 0);
        assert(effect.flagA == (i & 1) && effect.flagB == (i >> 1));
    }

    set(base + 0x448, matrix + 16);
    assert(view.matrix3d().element(0) == 5.0f);
    set(addr::View, base + 1);
    set(base + 0x449, 0x4321u);
    assert(DrawView::active(ram).offscreenMatrixLink() == 0x4321);
    set(addr::View, base + 0x1000);
    set(base + 0x1380, 5.0f);
    assert(DrawView::active(ram).width() == 5.0f && view.width() == 1.5f);
}

int main()
{
    std::vector<uint8_t> flat(sc3::kRamBytes + 0x4000);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    const auto empty = sc3::memory::DrawView(storage.handle(), 0x800000);
    assert(empty.width() == 0.0f && !storage.heapBytes());
    check(storage.handle());
#endif
}
