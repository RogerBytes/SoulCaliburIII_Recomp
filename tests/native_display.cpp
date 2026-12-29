#include "sc3_display_state.h"
#include "sc3_frame_state.h"
#include "sc3_pal_display.h"
#include "sc3_scene.h"
#include "sc3_texture_file.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    const auto word = [&](uint32_t at) { return memory::load<uint32_t>(ram, at); };
    set(0xfffec, 0xfeedfaceu);
    set(0xffffc, 0xcafef00du);
    auto &signals = memory::videoSignals(ram);
    signals.cameraZoom = 1.25f;
    signals.lines = 456;
    signals.setField(0x100000001ull);
    assert(memory::load<float>(ram, 0xfffe8) == 1.25f && word(0xfffec) == 0xfeedface);
    assert(memory::load<uint64_t>(ram, 0xffff0) == 0x2000);
    assert(word(0xffff8) == 456 && word(0xffffc) == 0xcafef00d);
    signals.setField(2);
    assert(!memory::load<uint64_t>(ram, 0xffff0));
    memory::setPalDialogEvent(ram, false);
    assert(word(0x7ffc) == 5);
    memory::setPalDialogEvent(ram, true);
    assert(!word(0x7ffc));

    constexpr uint32_t page = kRamBytes - 0x40000;
    auto &state = memory::displayState(ram);
    assert(!memory::displaySettings(ram));
    state.settings = page - 0x55;
    set(page - 1, 0.75f);
    set(state.settings + 0xe0, 0.125f);
    const auto display = memory::displaySettings(ram);
    assert(display.hasFade() && display.hasBrightness());
    assert(display.brightness() == 0.75f && display.fade() == 0.125f);
    state.settings = page - 0x101;
    set(page - 1, uint16_t{0xfffa});
    set(page + 3, uint16_t{17});
    const auto lines = memory::displaySettings(ram);
    assert(lines.vblankLine() == 0xfffa && lines.markedLine() == 17);
    set(kRamBytes - 4, 0.875f);
    state.settings = kRamBytes - 0xe4;
    assert(memory::displaySettings(ram).hasFade() && memory::displaySettings(ram).fade() == 0.875f);
    ++state.settings;
    assert(!memory::displaySettings(ram).hasFade() && memory::displaySettings(ram).hasBrightness());
    state.settings = kRamBytes - 0x58;
    assert(memory::displaySettings(ram).hasBrightness() && memory::displaySettings(ram).brightness() == 0.875f);
    ++state.settings;
    assert(!memory::displaySettings(ram).hasBrightness());
    set(addr::Scene + 0x54, 0.625f);
    assert(memory::sceneState(ram).brightness() == 0.625f);
    set(page - 1, 0x12345678u);
    assert(memory::savedCaller(ram, 0x80000000u | (page - 1)) == 0x12345678);
    set(kRamBytes - 4, 0x89abcdefu);
    assert(memory::savedCaller(ram, kRamBytes - 4) == 0x89abcdefu);
    assert(memory::savedCaller(ram, kRamBytes - 3) == 0);
    assert(memory::DisplaySettings(ram, kRamBytes - 0x101).vblankLine() == 0);

    constexpr uint32_t file = page - 7;
    const memory::TextureFile texture(ram, file);
    set(file, 0x12345678u);
    set(file + 4, 0x00ab0000u);
    set(file + 8, 0x23456789u);
    set(file + 12, 0x3456789au);
    const auto header = texture.emptyUploadHeader();
    assert(header && (*header)[0] == 0x12345678 && (*header)[2] == 0x23456789 && (*header)[3] == 0x3456789a);
    set(file + 7, uint8_t{1});
    assert(!texture.emptyUploadHeader());
    assert(!memory::TextureFile(ram, 0xfffff).emptyUploadHeader());
    assert(!memory::TextureFile(ram, kRamBytes - 15).emptyUploadHeader());

    constexpr uint32_t strings = page - 8;
    constexpr uint32_t offsets = strings - 252 * 4;
    constexpr uint32_t block = offsets - 8;
    const auto slot = [&](uint32_t index, uint32_t from, uint32_t to) {
        set(offsets + index * 4, from);
        set(offsets + index * 4 + 4, to);
    };
    for (uint32_t at : {0x50d730u, 0x46e8c8u, 0x46e9d8u})
    {
        set(at, ~uint64_t{0});
        set(at + 8, 42u);
    }
    set(0x4f2ffc, 7u);
    set(0x4b7cc0 + (7 * 16 + 3) * 4, block);
    set(block, 1u);
    set(block + 4, 252u);
    constexpr char full[] = "Disabled on PC (CRT TVs).";
    constexpr char brief[] = "Off on PC.";
    slot(62, 0, sizeof(full));
    slot(179, 64, 64 + sizeof(brief));
    set(strings + sizeof(full), uint8_t{0xaa});
    set(strings + 64 + sizeof(brief), uint8_t{0xbb});
    memory::pal::resetScreenPosition(ram);
    for (uint32_t at : {0x50d730u, 0x46e8c8u, 0x46e9d8u})
        assert(!memory::load<uint64_t>(ram, at) && word(at + 8) == 42);
    char bytes[128];
    memory::read(ram, strings, bytes, sizeof(bytes));
    assert(!std::memcmp(bytes, full, sizeof(full)) && uint8_t(bytes[sizeof(full)]) == 0xaa);
    assert(!std::memcmp(bytes + 64, brief, sizeof(brief)) && uint8_t(bytes[64 + sizeof(brief)]) == 0xbb);
    set(block, 4u);
    slot(62, 0, 40);
    slot(179, 64, 65);
    memory::pal::resetScreenPosition(ram);
    memory::read(ram, strings, bytes, sizeof(bytes));
    assert(!std::strcmp(bytes, "D\xe9sactiv\xe9 sur PC (TV \xe0 tube).") && !std::strcmp(bytes + 64, brief));
    set(0x1000, 0xaaaaaaaau);
    slot(62, 0x1000u - strings, 0x1040u - strings);
    slot(179, 64, 64 + 129);
    memory::pal::resetScreenPosition(ram);
    assert(word(0x1000) == 0xaaaaaaaa && word(strings + 64) == 0x2066664f);
    slot(62, 0, 40);
    set(strings, 0xdeadbeefu);
    set(block + 4, 251u);
    memory::pal::resetScreenPosition(ram);
    assert(word(strings) == 0xdeadbeef);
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
