#pragma once

#include "sc3_global_record.h"
#include "sc3_region.h"

#include <bit>

namespace sc3::memory
{
    struct SceneEntry
    {
        uint32_t id, init, update, end;
    };

    struct SceneState
    {
        uint32_t id;
        uint8_t reserved1[0x30 - 4];
        uint32_t fadeKind, fadeStart, fadeTime, reserved2;
        float fadeStep, fadeLevel;
        uint8_t reserved3[0x54 - 0x48];
        uint32_t bits;
        uint8_t reserved4[0x7c0 - 0x58];
        SceneEntry entries[42];
        uint8_t reserved5[0xcb8 - 0xa60];
        uint32_t dimming;
        float dimmingStep;

        const SceneEntry *find(uint32_t scene) const
        {
            for (const auto &entry : entries)
                if (entry.id == scene)
                    return &entry;
            return nullptr;
        }

        float brightness() const { return std::bit_cast<float>(bits); }

        void finishTransition()
        {
            if (!dimming)
                return;
            if (dimmingStep < 0.0f && dimmingStep > -1.0f)
                dimmingStep = -1.0f;
            else if (dimmingStep > 0.0f && dimmingStep < 1.0f)
                dimmingStep = 1.0f;
        }

        void startGalleryFade()
        {
            fadeStart = fadeTime = 0;
            fadeStep = -1.0f / 30.0f;
            fadeLevel = 1.0f;
            fadeKind = 2;
        }
    };

    static_assert(sizeof(SceneEntry) == 16);
    static_assert(addr::Scene + offsetof(SceneState, entries) == addr::SceneTable);
    static_assert(addr::Scene + offsetof(SceneState, dimming) == addr::SceneFade);
    static_assert(addr::Scene + offsetof(SceneState, dimmingStep) == addr::SceneFadeStep);

    template <class Byte>
    inline auto &sceneState(Byte *ram)
    {
        return globalRecord<SceneState, addr::Scene>(ram);
    }
}
