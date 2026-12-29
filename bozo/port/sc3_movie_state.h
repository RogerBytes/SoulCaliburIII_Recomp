#pragma once

#include "sc3_global_record.h"
#include "sc3_region.h"

#include <array>
#include <optional>

namespace sc3::memory
{
    struct MovieParameters
    {
        uint32_t composition;
        uint32_t reserved[5];
        uint32_t work;
        uint32_t reserved2[5];

        bool alpha() const { return composition == 3; }
        uint32_t buffer() const { return (work + 63u) & ~63u; }
    };

    struct MovieSlot
    {
        uint32_t used, reserved;
        MovieParameters parameters;
        uint32_t reserved2[2];
        uint32_t paused;
        uint8_t reserved3[0x2fc - 0x44];
        uint32_t lastEntry, reserved4;
    };

    static_assert(sizeof(MovieParameters) == 0x30);
    static_assert(offsetof(MovieSlot, parameters) == 8);
    static_assert(offsetof(MovieSlot, parameters) + offsetof(MovieParameters, work) == 0x20);
    static_assert(offsetof(MovieSlot, paused) == 0x40);
    static_assert(offsetof(MovieSlot, lastEntry) == 0x2fc);
    static_assert(sizeof(MovieSlot) == 0x304);

    struct MovieSlots
    {
        static constexpr unsigned count = 8;
        std::array<MovieSlot, count> slots;

        static constexpr std::optional<unsigned> index(uint32_t handle)
        {
            const uint32_t offset = handle - addr::MwPlySlots;
            if (offset >= sizeof(slots) || offset % sizeof(MovieSlot))
                return {};
            return offset / sizeof(MovieSlot);
        }

        MovieSlot *find(uint32_t handle)
        {
            const auto i = index(handle);
            return i ? &slots[*i] : nullptr;
        }

        uint32_t create(const MovieParameters &parameters)
        {
            for (unsigned i = 0; i < count; ++i)
            {
                auto &slot = slots[i];
                if (slot.used == 1)
                    continue;
                slot = {};
                slot.parameters = parameters;
                slot.used = 1;
                slot.lastEntry = ~0u;
                return addr::MwPlySlots + i * sizeof(MovieSlot);
            }
            return 0;
        }
    };

    inline MovieSlots &movieSlots(uint8_t *ram)
    {
        return globalRecord<MovieSlots, addr::MwPlySlots>(ram);
    }
}
