#pragma once

#include "sc3_buffer.h"
#include "sc3_ram.h"

namespace sc3::memory
{
    constexpr uint32_t assetOffset(uint32_t address) { return address & kRamMask; }

    struct AssetRange
    {
        uint32_t begin = 0, end = 0;

        static constexpr bool fits(uint32_t start, uint32_t size)
        {
            return start < kRamBytes && size && size <= kRamBytes - start;
        }

        static constexpr AssetRange fromSize(uint32_t start, uint32_t size)
        {
            if (!fits(start, size))
                return {};
            return {start, start + size};
        }

        constexpr bool contains(uint32_t at, uint32_t bytes = 1) const
        {
            return begin <= at && at < end && end <= kRamBytes && bytes <= end - at;
        }

        constexpr uint32_t remaining(uint32_t at) const
        {
            return contains(at) ? end - at : 0;
        }
    };

    struct LoadedAsset
    {
        const uint8_t *ram = nullptr;
        int64_t origin = 0;
        AssetRange loaded;

        const uint8_t *bytes(uint32_t offset, uint32_t size, std::vector<uint8_t> &scratch) const
        {
            if (!ram || origin < -int64_t(offset) || origin >= int64_t(kRamBytes) - offset)
                return nullptr;
            const auto at = static_cast<uint32_t>(origin + offset);
            return loaded.contains(at, size) ? buffer(ram, at, size, scratch) : nullptr;
        }
    };
}
