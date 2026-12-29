#pragma once

#include "sc3_global_record.h"
#include "sc3_group_fade.h"
#include "sc3_live_field.h"
#include "sc3_region.h"

#include <array>
#include <string_view>

namespace sc3::memory
{
    struct GroupFades
    {
        std::array<uint32_t, 32> tasks;

        struct Fade
        {
            const uint32_t &slot;
            LiveField<float> level;
            float target;

            void restoreStart(float from) const
            {
                if (slot)
                    level.write(from);
            }
        };

        std::optional<Fade> bind(uint8_t *ram, uint32_t group, uint32_t link, float requested) const
        {
            if (group >= tasks.size() || !link)
                return {};
            const auto level = LiveField<float>::bind(ram, link);
            if (!level)
                return {};
            constexpr uint32_t targetOffset = std::string_view(region::kBootElf) == "SLUS_212.16" ? 0x50u : 0x54u;
            const auto &slot = tasks[group];
            if (slot)
                if (const auto running = LiveField<float>::bind(ram, slot, targetOffset))
                    requested = audio::fadeTarget(true, running->read(), level->read(), requested);
            return Fade{slot, *level, requested};
        }
    };

    inline const GroupFades &groupFades(const uint8_t *ram)
    {
        return globalRecord<GroupFades, addr::GroupFadeTasks>(ram);
    }
}
