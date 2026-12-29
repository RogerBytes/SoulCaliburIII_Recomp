#pragma once

#include "sc3_ram.h"
#include "sc3_memory.h"

#include <optional>
#include <type_traits>

namespace sc3::memory
{
    template <class T>
    class LiveField
    {
        static_assert(std::is_trivially_copyable_v<T> && sizeof(T) <= 16);
#ifdef SC3_NATIVE_MEMORY
        using Part = Storage::Binding;
#else
        struct Part
        {
            uint8_t *direct;
            const uint8_t *read() const { return direct; }
            uint8_t *write() const { return direct; }
        };
#endif
        Part first{}, second{};
        uint32_t bytes = sizeof(T);

        LiveField(uint8_t *ram, uint32_t at)
        {
#ifdef SC3_NATIVE_MEMORY
            if (enabled)
            {
                auto *storage = reinterpret_cast<Storage *>(ram);
                bytes = std::min(bytes, storage->available(at));
                first = storage->bind(at, bytes);
                if (bytes < sizeof(T))
                    second = storage->bind(at + bytes, sizeof(T) - bytes);
                return;
            }
#endif
            first.direct = ram + at;
        }

        static std::optional<uint32_t> location(uint32_t link, uint32_t offset)
        {
            const auto base = link & kRamMask;
            if (offset > kRamBytes - base || sizeof(T) > kRamBytes - base - offset)
                return {};
            return base + offset;
        }

    public:
        static std::optional<LiveField> bind(uint8_t *ram, uint32_t link, uint32_t offset = 0)
        {
            if (const auto at = location(link, offset))
                return LiveField(ram, *at);
            return {};
        }

        static std::optional<T> readLink(const uint8_t *ram, uint32_t link, uint32_t offset = 0)
        {
            if (const auto at = location(link, offset))
                return load<T>(ram, *at);
            return {};
        }

        static std::optional<LiveField> scratchpad(uint8_t *ram, uint32_t offset)
        {
            if (offset > 0x4000 - sizeof(T))
                return {};
            return LiveField(ram, kRamBytes + offset);
        }

        T read() const
        {
            T value;
            std::memcpy(&value, first.read(), bytes);
            if (bytes < sizeof(T))
                std::memcpy(reinterpret_cast<uint8_t *>(&value) + bytes, second.read(), sizeof(T) - bytes);
            return value;
        }

        void write(const T &value) const
        {
            std::memcpy(first.write(), &value, bytes);
            if (bytes < sizeof(T))
                std::memcpy(second.write(), reinterpret_cast<const uint8_t *>(&value) + bytes, sizeof(T) - bytes);
        }
    };
}
