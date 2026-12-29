#include "sc3_frame_state.h"
#include "sc3_scene_task.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    using memory::SceneTask;
    const auto set = [&](uint32_t at, uint32_t value) { memory::write(ram, at, &value, sizeof(value)); };
    const memory::SceneEntry calls{2, 0x1234, 0x2400, 0x3750};
    memory::sceneState(ram).entries[5] = calls;
    const auto place = [&](uint32_t task) {
        set(task + 0x10, calls.init);
        set(task + 0x14, calls.update);
        set(task + 0x18, calls.end);
        set(task + 0x40, 4);
        set(task + 0x5c, 7);
    };
    assert(!SceneTask::find(ram, calls));
    SceneTask{}.advance(ram, 120);
    assert(memory::load<uint32_t>(ram, 0x3f) == 0);
    constexpr uint32_t last = kRamBytes - 0x60;
    place(last);
    auto task = SceneTask::find(ram, calls);
    assert(task && !task.inScratchpad() && task.offset() == last && task.current(ram, calls));
    assert(task.step(ram) == 7 && task.frames(ram) == 4);
    task.advance(ram, 3);
    assert(task.frames(ram) == 4);
    task.advance(ram, 120);
    assert(memory::load<uint32_t>(ram, last + 0x40) == 120);
    assert(memory::sceneState(ram).entries[5].update == calls.update);
    set(last + 0x14, 0);
    assert(!task.current(ram, calls) && !SceneTask::find(ram, calls));

    for (const uint32_t offset : {0x14u, 0x18u, 0x40u, 0x5cu})
    {
        const uint32_t base = 0x800000 - offset;
        place(base);
        assert(SceneTask::find(ram, calls).offset() == base);
        set(base + 0x14, 0);
    }
    place(0);
    assert(SceneTask::find(ram, calls).offset() == 0);
    place(kRamBytes + 0x3fa0);
    task = SceneTask::find(ram, calls);
    assert(task && task.inScratchpad() && task.offset() == 0x3fa0 && task.step(ram) == 7);
    task.advance(ram, 181);
    assert(memory::load<uint32_t>(ram, kRamBytes + 0x3fe0) == 181);
    assert(memory::load<uint32_t>(ram, 0x40) == 4);

    static_assert(memory::traceClockOffset(0x82001237u) == (kRamBytes == 0x2000000 ? 0x1234u : 0x2001234u));
    static_assert(memory::traceClockOffset(0xffffffffu) == kRamBytes - 4);
    static_assert(memory::traceClockOffset(0x84000003u) == (kRamBytes > 0x4000000 ? 0x4000000u : 0u));
}

int main()
{
    std::vector<uint8_t> flat(sc3::kRamBytes + 0x4000);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    const sc3::memory::SceneEntry missing{3, 10, 11, 12};
    assert(!sc3::memory::SceneTask::find(storage.handle(), missing));
    assert(!storage.heapBytes());
    check(storage.handle());
    assert(storage.heapBytes() == 3 * 256 * 1024);
#endif
}
