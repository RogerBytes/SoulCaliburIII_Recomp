#include "sc3_text_state.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    constexpr uint32_t base = addr::TextState;
    auto &text = memory::textState(ram);
    auto store = [&](uint32_t offset, auto value) {
        memory::write(ram, base + offset, &value, sizeof(value));
    };
    store(0, 0x00000502u);
    store(4, 0x00070301u);
    store(8, 0.75f);
    assert(text.textureIndex() == 37);
    assert(text.kerning == 1 && text.alpha == 3 && text.layer == 7 && text.kernScale == 0.75f);
    store(0x10, 0x800000003f800000ull);
    store(0x18, 0xdeadbeef40000000ull);
    assert(text.cursor.x == 1 && text.cursor.z == 2);
    assert(text.cursorWords()[0] == 0x800000003f800000ull);
    assert(text.cursorWords()[1] == 0xdeadbeef40000000ull);
    text.cursor.y = -4;
    assert(memory::load<float>(ram, base + 0x14) == -4);
    text.projected[2] = 9;
    assert(memory::load<float>(ram, base + 0x38) == 9);
    store(0x40, 4.f);
    store(0x48, 5.f);
    store(0x4c, 6.f);
    store(0x50, 7.f);
    store(0x54, 8.f);
    assert(text.advance == 4 && text.width == 5 && text.height == 6);
    assert(text.worldAdvance == 7 && text.lineHeight == 8);
    store(0x58, 0x3f80000000123456ull);
    text.rgba = 0x80abcdef;
    assert(text.glyphColour() == 0x3f80000080abcdefull);
    assert(memory::load<uint64_t>(ram, base + 0x58) == text.glyphColour());
    store(0x60, -3.f);
    assert(text.offset == -3);
}

int main()
{
    std::vector<uint8_t> flat(sc3::addr::TextState + sizeof(sc3::memory::TextState));
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    check(storage.handle());
    assert(!storage.heapBytes());
#endif
}
