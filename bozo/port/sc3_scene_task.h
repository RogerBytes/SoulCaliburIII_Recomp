#pragma once

#include "sc3_ram.h"
#include "sc3_live_field.h"
#include "sc3_scene.h"

namespace sc3::memory
{
    class SceneTask
    {
        static constexpr uint32_t size = 0x60;
        uint32_t address = ~0u;

        static SceneTask search(const uint8_t *ram, uint32_t begin, uint32_t bytes, const SceneEntry &calls)
        {
            SceneTask result;
            const uint32_t end = begin + bytes - size + 0x18;
            uint32_t cursor = begin + 0x14;
            while (cursor < end)
            {
                uint32_t count = end - cursor;
#ifdef SC3_NATIVE_MEMORY
                if (enabled)
                {
                    const auto *storage = reinterpret_cast<const Storage *>(ram);
                    count = std::min(count, storage->available(cursor));
                    if (calls.update && storage->unbacked(cursor))
                    {
                        cursor += count;
                        continue;
                    }
                }
#endif
                const auto *words = at(ram, cursor, count);
                for (uint32_t i = 0; i < count; i += 4)
                {
                    uint32_t update;
                    std::memcpy(&update, words + i, sizeof(update));
                    if (update != calls.update)
                        continue;
                    const uint32_t start = cursor + i - 0x14;
                    if (start + size > addr::SceneTable && start < addr::SceneTable + sizeof(SceneState::entries))
                        continue;
                    if (load<uint32_t>(ram, start + 0x10) == calls.init && load<uint32_t>(ram, start + 0x18) == calls.end)
                    {
                        result.address = start;
                        return result;
                    }
                }
                cursor += count;
            }
            return result;
        }

    public:
        static SceneTask find(const uint8_t *ram, const SceneEntry &calls)
        {
            const auto task = search(ram, kRamBytes, 0x4000, calls);
            return task ? task : search(ram, 0, kRamBytes, calls);
        }

        explicit operator bool() const { return address != ~0u; }
        bool inScratchpad() const { return address >= kRamBytes; }
        uint32_t offset() const { return inScratchpad() ? address - kRamBytes : address; }
        bool current(const uint8_t *ram, const SceneEntry &calls) const
        {
            return *this && load<uint32_t>(ram, address + 0x14) == calls.update;
        }
        uint32_t step(const uint8_t *ram) const { return load<uint32_t>(ram, address + 0x5c); }
        uint32_t frames(const uint8_t *ram) const { return load<uint32_t>(ram, address + 0x40); }

        void advance(uint8_t *ram, uint32_t last) const
        {
            if (!*this)
                return;
            using Count = LiveField<uint32_t>;
            const auto count = inScratchpad() ? Count::scratchpad(ram, offset() + 0x40) : Count::bind(ram, address, 0x40);
            if (count && count->read() < last)
                count->write(last);
        }
    };
}
