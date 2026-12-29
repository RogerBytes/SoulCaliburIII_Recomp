#include "sc3_draw_tables.h"
#include "sc3_text_frame.h"

#include <cassert>
#include <vector>

static void checkFrame(uint8_t *ram, uint32_t sp)
{
    using namespace sc3;
    const auto offset = [](uint32_t at) {
        return (at & 0xf0000000u) == 0x70000000u ? kRamBytes + (at & 0x3fffu) : at & kRamMask;
    };
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, offset(at), &value, sizeof(value)); };
    const auto read = [&](uint32_t at) { return memory::load<uint32_t>(ram, offset(at)); };
    memory::TextFrame frame(ram, sp + 0x4d0);
    const uint32_t layout = sp + 0x410;
    assert(frame.stack() == sp && frame.argumentSlot() == sp + 4);
    assert(frame.buffer() == sp + 0x10 && frame.layout() == layout && frame.outputSlot() == layout + 0x60);
    frame.input() = 0x1110;
    frame.argument() = 0x2220;
    assert(read(sp) == 0x1110 && read(sp + 4) == 0x2220);

    set(0x1110, uint8_t{0xfb});
    set(0x1111, uint8_t{0x00});
    assert(frame.nextCode() == 0xfb && frame.input() == 0x1111);
    assert(frame.nextCode() == 0 && frame.input() == 0x1112);

    auto &state = memory::textState(ram);
    state.cursor = {3.5f, -2.0f, 4.0f, 0xdeadbeef};
    set(layout + 0x44, 0xffffffffu);
    set(layout + 0x48, 0xcafeu);
    set(layout + 0x4c, 0x1234ffffu);
    set(layout + 0x54, 1u);
    frame.resetLayout(state);
    assert(frame.originX() == 3.5f && read(layout + 0x34) == 0xc0000000);
    assert(read(layout + 0x38) == 0x40800000 && read(layout + 0x3c) == 0);
    assert(!read(layout + 0x44) && read(layout + 0x48) == 0xcafe);
    assert(frame.offset() == -1 && frame.trailingSpace() == 0);
    frame.offset() = -2;
    assert(read(layout + 0x4c) == 0x1234fffe);
    ++frame.glyphCount();
    ++frame.tagGlyphs();
    frame.packetWords() += 3;
    assert(read(layout + 0x3c) == 1 && read(layout + 0x44) == 0x30001);

    frame.clearBuffer();
    assert(!frame.hasText() && read(layout + 0x60) == sp + 0x10);
    const auto unexpected = [] { assert(false); };
    frame.append('A', unexpected);
    assert(frame.hasText() && frame.output() == sp + 0x11);
    set(layout + 0x60, sp + 0x12);
    set(sp + 0x11, uint8_t{'B'});
    frame.append('C', unexpected);
    frame.terminate();
    assert(frame.text() == "ABC" && frame.glyph(1) == 0x42);
    assert(read(sp + 0x10) == 0x434241 && frame.output() == sp + 0x13);
    set(layout, 0x12345678u);
    frame.clearBuffer();
    for (unsigned i = 0; i < 1023; ++i)
        frame.append('x', unexpected);
    frame.terminate();
    assert(read(frame.buffer() + 1020) == 0x00787878 && read(layout) == 0x12345678u);
    assert(frame.text() == std::string(1023, 'x'));
    set(frame.buffer() + 1023, uint8_t{'x'});
    assert(frame.text() == std::string(1024, 'x'));
    frame.terminate();
    unsigned runs = 0;
    frame.append('y', [&] {
        assert(frame.output() == layout - 1);
        assert(read(frame.buffer() + 1020) == 0x00787878);
        ++runs;
    });
    frame.terminate();
    assert(runs == 1 && read(frame.buffer()) == 'y' && read(layout) == 0x12345678u);
    set(layout + 0x60, layout);
    frame.terminate();
    assert(!frame.hasText() && frame.output() == frame.buffer() && read(layout) == 0x12345678u);
    set(layout + 0x60, frame.buffer() - 1);
    set(frame.buffer() - 1, uint8_t{0x73});
    frame.append('z', unexpected);
    assert(read(frame.buffer()) == 'z' && memory::load<uint8_t>(ram, offset(frame.buffer() - 1)) == 0x73);
    set(layout + 0x10, -0.5f);
    set(layout + 0x14, 0x2010u);
    set(layout + 0x18, 0x70003fe8u);
    set(layout + 0x1c, 0x2060u);
    set(0x2029, uint8_t{1});
    set(0x2062, uint16_t{0x0d02});
    set(0x70003ff8, 0x123456789abcdef0ull);
    set(0x70004000, 0xfedcba9876543210ull);
    assert(frame.spacing() == -0.5f && frame.accented());
    assert(frame.bearing(1) == 2 && frame.advance(1) == 13);
    const auto st = frame.coordinates(1);
    assert(st[0] == 0x123456789abcdef0ull && st[1] == 0xfedcba9876543210ull);
}

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    memory::DrawTables tables(ram);
    auto &state = memory::textState(ram);
    for (unsigned index : {0u, 5u, 6u, 255u})
    {
        set(addr::FontSt + index * 4, 0x2000u + index);
        set(addr::FontKerning + index * 4, 0x3000u + index);
        const auto font = tables.font(index);
        assert(font.descriptor == addr::FontDescs + 28 * index);
        assert(font.glyphSt == 0x2000 + index && font.kerning == 0x3000 + index);
        state.font = index;
        state.palette = 15;
        set(addr::TextTex2 + (index * 16 + 15) * 8, 0x100000000ull + index);
        set(addr::TextAlphas + index * 8, 0x200000000ull + index);
        assert(tables.textTexture(state) == 0x100000000ull + index);
        assert(tables.textAlpha(index) == 0x200000000ull + index);
    }
    set(addr::GlyphShift + 255, int8_t{-1});
    set(addr::Accents, 0x80000042u);
    set(0x43, uint8_t{0xf2});
    assert(tables.accent(0xc1) == 0xf2);
    set(addr::InsertMode, 7u);
    assert(tables.shift(255) == -1 && tables.accents() == 0x80000042 && tables.insertMode() == 7);
    set(addr::AlphaTable + 24, 0x100000001ull);
    set(addr::AlphaTable - 8, 0xfeedfaceull);
    assert(tables.labelAlpha(3) == 0x100000001ull && tables.labelAlpha(0xffffffffu) == 0xfeedface);
    const auto fallback = [](uint32_t address) { return uint64_t{address}; };
    assert(tables.labelAlpha(3, fallback) == 0x100000001ull);
    assert(tables.labelAlpha(0xffffffffu, fallback) == addr::AlphaTable - 8);
    set(addr::IconSt + 17 * 16 + 12, 0.75f);
    assert(tables.icon(17).t1 == 0.75f);
    set(addr::ScreenTex1 + 8, 12u);
    set(addr::ScreenTex1 + 1020, 3u);
    assert(tables.screenTexture(2) == 12 && tables.screenTexture(255) == 3);

    checkFrame(ram, 0x807ffbc0);
    checkFrame(ram, 0x70003bc0);
    checkFrame(ram, 0x807ffef0);
    checkFrame(ram, 0x70003ef0);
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
