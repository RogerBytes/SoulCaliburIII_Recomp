#include "sc3_scene.h"

#include <cassert>
#include <vector>

static void check(uint8_t *ram)
{
    using namespace sc3;
    auto &scene = memory::sceneState(ram);
    const uint8_t *bytes = ram;
    uint32_t entry[] = {2, 12, 34, 56};
    memory::write(ram, addr::SceneTable + 41 * 16, entry, sizeof(entry));
    memory::write(ram, addr::Scene, entry, 4);
    const auto *logo = memory::sceneState(bytes).find(scene.id);
    assert(logo && logo->init == 12 && logo->update == 34 && logo->end == 56);
    assert(!scene.find(42));
    scene.entries[0] = {2, 78, 90, 101};
    assert(scene.find(scene.id)->update == 90);

    scene.dimmingStep = -0.5f;
    scene.finishTransition();
    assert(scene.dimmingStep == -0.5f);
    scene.dimming = 1;
    assert(memory::load<uint32_t>(bytes, addr::SceneFade) == 1);
    for (const float step : {-1.5f, -0.5f, 0.0f, 0.5f, 1.5f})
    {
        memory::write(ram, addr::SceneFadeStep, &step, sizeof(step));
        scene.finishTransition();
        const float expected = step == 0.5f ? 1.0f : step == -0.5f ? -1.0f : step;
        assert(memory::load<float>(bytes, addr::SceneFadeStep) == expected);
    }

    std::memset(&scene, 0xff, sizeof(scene));
    scene.startGalleryFade();
    assert(memory::load<uint32_t>(bytes, addr::Scene + 0x30) == 2);
    assert(memory::load<uint64_t>(bytes, addr::Scene + 0x34) == 0);
    assert(memory::load<uint32_t>(bytes, addr::Scene + 0x3c) == 0xffffffffu);
    assert(memory::load<float>(bytes, addr::Scene + 0x40) == -1.0f / 30.0f);
    assert(memory::load<float>(bytes, addr::Scene + 0x44) == 1.0f);
    assert(scene.bits == 0xffffffffu && scene.dimming == 0xffffffffu);
}

int main()
{
    std::vector<uint8_t> flat(sc3::addr::Scene + sizeof(sc3::memory::SceneState));
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    check(storage.handle());
    assert(!storage.heapBytes());
#endif
}
