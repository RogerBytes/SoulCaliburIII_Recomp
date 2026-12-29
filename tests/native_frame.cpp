#include "sc3_display_state.h"
#include "sc3_frame_state.h"
#include "sc3_sprite_state.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    const uint8_t *bytes = ram;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    auto &frame = memory::frameState(ram);
    set(addr::FrameNumber, 902u);
    set(addr::Game + 0xac1, uint8_t{1});
    set(addr::Game + 0xacb, uint8_t{2});
    assert(memory::frameState(bytes).number == 902u);
    assert(frame.inlineEffects == 1 && frame.noPackets == 2);
    frame.noPackets = 0;
    frame.skipped = 1;
    frame.finished = 1;
    frame.finishCount = 99;
    memory::kickedFrame(ram) = frame.number;
    assert(memory::load<uint8_t>(bytes, addr::NoGsPackets) == 0);
    assert(memory::load<uint8_t>(bytes, addr::InlineByte) == 1);
    assert(memory::load<uint8_t>(bytes, addr::FrameSkipped) == 1);
    assert(memory::load<uint8_t>(bytes, addr::FinishFlag) == 1);
    assert(memory::load<uint32_t>(bytes, addr::FinishCount) == 99);
    assert(memory::load<uint32_t>(bytes, addr::KickedFrameNumber) == 902);

    auto &display = memory::displayState(ram);
    set(addr::LineMarks, 0x1340u);
    assert(display.settings == 0x1340);
    set(addr::EffectGlobals, 0x1780u);
    set(addr::ScreenMode, 0x2140u);
    set(addr::FrameClockHigh, 0xc0000000u);
    display.effectSlot = 0x4040u;
    assert(memory::displayState(bytes).settings == 0x1780);
    assert(display.screenMode == 0x2140 && display.clockHigh == 0xc0000000u);
    assert(memory::load<uint32_t>(bytes, addr::EffectSlot) == 0x4040);
    set(addr::IconReady, 42u);
    set(addr::IconDepth, 1.25f);
    memory::iconState(ram).upload = 1;
    assert(memory::iconState(bytes).ready == 42 && memory::iconState(bytes).depth == 1.25f);
    assert(memory::load<uint32_t>(bytes, addr::IconUpload) == 1);
    set(addr::TwoD + 0x4c, 0x4321u);
    set(addr::TwoD + 0x68, 0.75f);
    assert(memory::labelState(bytes).textureFile == 0x4321 && memory::labelState(bytes).depth == 0.75f);

    auto &tables = memory::spriteTables(ram);
    for (unsigned i = 0; i < 4; ++i)
    {
        set(addr::StripTable + i * 4, 17u + i);
        set(addr::ScreenVector + i * 16 + 12, float(i + 1));
        tables.insertion = tables.insertionFor(0xfcu | i);
        assert(memory::load<uint32_t>(bytes, addr::StripInsertion) == 17 + i);
        assert(memory::spriteTables(bytes).screenVector(i & 2, i & 1)[3] == float(i + 1));
    }
    set(addr::ScreenTex1 + 8, 0x120u);
    assert(tables.tex1[2] == 0x120);
    for (unsigned i = 0; i < 16; ++i)
        set(addr::ObjectSt + i * 4, 2.0f);
    tables.scalePage(0.75f, 0.5f);
    for (unsigned i = 0; i < 16; ++i)
    {
        const float expected = i == 4 || i == 12 ? 0.75f : i == 9 || i == 13 ? 0.5f : 2.0f;
        assert(memory::load<float>(bytes, addr::ObjectSt + i * 4) == expected);
    }
}

int main()
{
    std::vector<uint8_t> flat(sc3::addr::TwoD + 0x100);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    check(storage.handle());
    assert(&sc3::memory::frameState(storage.handle()) == &storage.frame);
    assert(&sc3::memory::kickedFrame(storage.handle()) == &storage.allocator.kickedFrame);
    assert(!storage.heapBytes());
#endif
}
