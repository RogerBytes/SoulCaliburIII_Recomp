#pragma once

#include "sc3_global_record.h"
#include "sc3_ram.h"

#include <array>
#include <cstring>
#include <iterator>

namespace sc3::memory::pal
{
    struct ScreenPosition
    {
        uint32_t x, y;
    };

    struct MenuLanguage
    {
        uint32_t sections[16];
    };

    inline void resetScreenPosition(uint8_t *ram)
    {
        globalRecord<ScreenPosition, 0x50d730>(ram) = {};
        globalRecord<ScreenPosition, 0x46e8c8>(ram) = {};
        globalRecord<ScreenPosition, 0x46e9d8>(ram) = {};

        const auto language = globalRecord<uint32_t, 0x4f2ffc>(ram);
        const auto &menus = globalRecord<MenuLanguage[8], 0x4b7cc0>(ram);
        if (language >= std::size(menus))
            return;
        const auto block = menus[language].sections[3];
        constexpr uint32_t lineCount = 252;
        if (block < 0x100000 || block > kRamBytes - 0x2000 || load<uint32_t>(ram, block + 4) != lineCount)
            return;
        // The block's own language (1 English, 3 German, 4 French, 5 Spanish, 6 Italian); Latin-1, as the game's texts.
        const uint32_t words = load<uint32_t>(ram, block);
        const char *full = words == 4u   ? "D\xe9sactiv\xe9 sur PC (TV \xe0 tube)."
                           : words == 3u ? "Am PC deaktiviert (R\xf6hren-TV)."
                           : words == 5u ? "Desactivado en PC (TV CRT)."
                           : words == 6u ? "Disattivato su PC (TV CRT)."
                                         : "Disabled on PC (CRT TVs).";
        const char *brief = words == 4u ? "Inactif sur PC." : words == 3u ? "Am PC aus." : words == 5u ? "Inactivo en PC."
                            : words == 6u ? "Inattivo su PC." : "Off on PC.";
        const uint32_t offsets = block + 8;
        const uint32_t strings = offsets + lineCount * 4;
        for (const uint32_t index : {62u, 179u})
        {
            const auto [start, end] = load<std::array<uint32_t, 2>>(ram, offsets + index * 4);
            if (start >= end || end - start > 128 || end > kRamBytes - strings - 4)
                continue;
            const auto capacity = end - start;
            const char *text = std::strlen(full) < capacity ? full : brief;
            const auto length = static_cast<uint32_t>(std::strlen(text)) + 1;
            if (length <= capacity)
                write(ram, strings + start, text, length);
        }
    }
}
