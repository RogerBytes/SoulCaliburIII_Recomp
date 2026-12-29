#pragma once

#include "sc3_draw_data.h"

#include <algorithm>
#include <array>
#include <optional>

namespace sc3::memory
{
    struct PageSize
    {
        int32_t width = 0, height = 0;
        int32_t textureWidth = 2, textureHeight = 2;
    };

    class TexturePage : private DrawData<const uint8_t>
    {
    public:
        TexturePage(const uint8_t *ram, uint32_t entry) : DrawData(ram, entry & ~0xfu) {}

        uint32_t block() const { return base; }

        PageSize usedSize() const
        {
            const auto used = field<uint32_t>(0xc);
            return {static_cast<int32_t>(used & 0xffffu), static_cast<int32_t>(used >> 16)};
        }

        PageSize size() const
        {
            auto result = usedSize();
            const auto tex0 = field<uint64_t>(0x20);
            result.textureWidth = 1 << ((tex0 >> 26) & 0xf);
            result.textureHeight = 1 << ((tex0 >> 30) & 0xf);
            return result;
        }
    };

    class TextureFile : private DrawData<const uint8_t>
    {
    public:
        TextureFile(const uint8_t *ram, uint32_t address) : DrawData(ram, address) {}

        bool valid() const { return base >= 0x100000u && base < 0x8000000u; }
        std::optional<std::array<uint32_t, 4>> emptyUploadHeader() const
        {
            if (base < 0x100000 || base > kRamBytes - 16 || pageCount())
                return std::nullopt;
            return load<std::array<uint32_t, 4>>(ram, base);
        }

        bool needsRelocation() const
        {
            const auto kind = field<uint8_t>(0);
            return kind == 2 || kind == 3;
        }

        uint32_t pageCount() const { return field<uint8_t>(5) | (field<uint8_t>(7) << 8); }

        TexturePage page(uint32_t index) const
        {
            const uint32_t entry = field<uint32_t>(0xc) + index * 4;
            return {ram, load<uint32_t>(ram, fieldOffset<4>(entry))};
        }

        bool pageBlock(uint32_t index, uint32_t &block) const
        {
            const uint32_t count = valid() ? pageCount() : 0;
            if (!count)
                return false;
            block = page(std::min(index, count - 1)).block();
            return true;
        }

        PageSize firstPageSize() const
        {
            return valid() && pageCount() ? page(0).usedSize() : PageSize{};
        }

        PageSize pageSize(uint32_t index) const
        {
            if (static_cast<int32_t>(index) >= static_cast<int32_t>(pageCount()))
                return {};
            return page(index).size();
        }

        uint16_t clutBase(uint32_t index) const
        {
            const uint32_t at = field<uint32_t>(0x10) + index * 8 + 4;
            return load<uint16_t>(ram, fieldOffset<2>(at));
        }
    };
}
