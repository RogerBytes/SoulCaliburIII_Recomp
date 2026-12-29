#pragma once

#include "sc3_chronicle.h"
#include "sc3_global_record.h"
#include "sc3_live_field.h"

#include <array>
#include <span>

namespace sc3::memory
{
    struct FortressEntry
    {
        uint32_t id, size;
        int32_t now, most;
        uint8_t reserved[0x28 - 0x10];
        uint32_t side;
        uint8_t reserved2[0x4c - 0x2c];

        bool valid() const
        {
            return id >= 0x1000000 && id < kRamBytes && size && size <= 8 && most > 0 && most <= 5000 && now <= most;
        }

        void hold(uint32_t player, uint32_t which)
        {
            const auto value = chronicle::heldDurability({side, now, most}, player, which);
            if (value != now)
                now = value;
        }
    };

    static_assert(sizeof(FortressEntry) == 0x4c);
    static_assert(offsetof(FortressEntry, side) == 0x28);

    inline std::span<FortressEntry> chronicleForts(uint8_t *ram)
    {
        auto &table = globalRecord<std::array<FortressEntry, 64>, 0x539394>(ram);
        size_t count = 0;
        while (count < table.size() && table[count].valid())
            ++count;
        return {table.data(), count};
    }

    inline bool playerUnit(const uint8_t *ram, uint32_t unit)
    {
        return LiveField<uint32_t>::readLink(ram, unit, 0x48).value_or(0) != 0;
    }
}
