#include "sc3_renderer.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    constexpr auto base = addr::Renderer;
    auto &renderer = memory::rendererState(ram);
    auto &lists = memory::frameLists(ram);
    const uint8_t *bytes = ram;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };

    set(base + 0x30, 0x10f0u);
    set(base + 0x2c, 5u);
    assert(renderer.reserveChain(2) == 0x1080);
    assert(memory::load<uint32_t>(bytes, base + 0x2c) == 12);
    assert(memory::load<uint32_t>(bytes, base + 0x30) == 0x1080);
    assert(renderer.reserveChain(8) == 0x1000 && renderer.chainQuadwords == 20);
    set(base + 0x1c, 0x895cu - 0x64u - 20u);
    assert(!renderer.spriteWouldOverflow());
    ++renderer.chainQuadwords;
    assert(renderer.spriteWouldOverflow());

    set(base + 0x34, 0x3fc00000u);
    set(base + 0x50, 0x1100u);
    set(base + 0x54, 0x1140u);
    set(base + 0x60, 0xfffe0000u);
    set(base + 0x64, 256u);
    assert(memory::rendererState(bytes).scale() == 1.5f);
    assert(renderer.layerOffset() == -4 && renderer.layers == -2 && renderer.bucketsPerLayer == 256);
    set(addr::BucketMaskBase, 127u);
    lists.markBucket(0);
    lists.markBucket(1);
    lists.markBucket(63 * 128);
    lists.markBucket(64 * 128);
    assert(memory::load<uint64_t>(bytes, addr::BucketMask) == 0x8000000000000003ull);

    for (unsigned i = 0; i < 4; ++i)
    {
        set(addr::FrameLists + 0x28 + 4 * i, 100u + i);
        set(base + 0x68 + 4 * i, 101u + i);
        assert(renderer.overBudget(lists));
        --renderer.used[i];
        assert(!renderer.overBudget(lists));
    }
    set(addr::FrameLists + 0x3e, uint16_t{1});
    assert(renderer.overBudget(lists));
    lists.overflow = 0;
    assert(memory::load<uint16_t>(bytes, addr::FrameLists + 0x3e) == 0);

    for (uint32_t i = 0; i < 6; ++i)
        set(base + 0x96 + i, static_cast<uint8_t>(10 + i));
    for (uint32_t selector : {0u, 1u, 2u, 3u})
    {
        set(base + 0x38, selector);
        auto counts = memory::frameSignals(bytes);
        assert(counts.a == 10 + (selector ^ 1) && counts.b == 12 + (selector ^ 1));
    }
    renderer.finished = 1;
    renderer.signalsA = 13;
    renderer.signalsB = 17;
    assert(memory::load<uint16_t>(bytes, base + 0x82) == 1);
    assert(memory::load<uint16_t>(bytes, base + 0x92) == 0x110d);
}

int main()
{
    std::vector<uint8_t> flat(sc3::addr::Renderer + 0x100);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    check(storage.handle());
    assert(!storage.heapBytes());
#endif
}
