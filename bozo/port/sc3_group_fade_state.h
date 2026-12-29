#pragma once

#include "sc3_global_record.h"
#include "sc3_group_fade.h"
#include "sc3_ram.h"
#include "sc3_region.h"

#include <array>
#include <string_view>

namespace sc3::memory
{
    struct GroupFades
    {
        std::array<uint32_t, 32> tasks;

        bool accepts(uint32_t group, uint32_t level) const
        {
            return group < tasks.size() && level && (level & kRamMask) <= kRamBytes - sizeof(float);
        }

        float target(const uint8_t *ram, uint32_t group, uint32_t level, float requested) const
        {
            constexpr uint32_t targetOffset = std::string_view(region::kBootElf) == "SLUS_212.16" ? 0x50u : 0x54u;
            const auto handle = tasks[group];
            const auto task = handle & kRamMask;
            if (!handle || task > kRamBytes - targetOffset - sizeof(float))
                return requested;
            const auto running = load<float>(ram, task + targetOffset);
            return audio::fadeTarget(true, running, load<float>(ram, level & kRamMask), requested);
        }

        void restoreStart(uint8_t *ram, uint32_t group, uint32_t level, float from) const
        {
            if (tasks[group])
                write(ram, level & kRamMask, &from, sizeof(from));
        }
    };

    inline const GroupFades &groupFades(const uint8_t *ram)
    {
        return globalRecord<GroupFades, addr::GroupFadeTasks>(ram);
    }
}
