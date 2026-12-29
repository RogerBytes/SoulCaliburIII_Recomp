#pragma once

#include "sc3_global_record.h"
#include "sc3_ram.h"

#include <array>
#include <cstring>

namespace sc3::memory
{
    namespace pal
    {
        inline void resetScreenPosition(uint8_t *ram)
        {
            constexpr uint32_t zero = 0;
            for (const uint32_t at : {0x0050D730u, 0x0050D734u})
                if (load<uint32_t>(ram, at) != 0u)
                    write(ram, at, &zero, 4);
            for (const uint32_t at : {0x0046E8C8u, 0x0046E8CCu, 0x0046E9D8u, 0x0046E9DCu})
                if (load<int32_t>(ram, at) != 0)
                    write(ram, at, &zero, 4);
            const uint32_t language = load<uint32_t>(ram, 0x004F2FFCu);
            if (language >= 8u)
                return;
            const uint32_t block = load<uint32_t>(ram, 0x004B7CC0u + (language * 16u + 3u) * 4u);
            if (block < 0x00100000u || block > kRamBytes - 0x2000u || load<uint32_t>(ram, block + 4u) != 252u)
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
            const uint32_t strings = block + 8u + 252u * 4u;
            for (const uint32_t index : {62u, 179u})
            {
                const uint32_t line = strings + load<uint32_t>(ram, block + 8u + index * 4u);
                const uint32_t next = strings + load<uint32_t>(ram, block + 8u + (index + 1u) * 4u);
                if (line >= next || next - line > 128u || next > kRamBytes - 4u)
                    continue;
                const size_t room = next - line - 1u; // its letters, its 0 after
                const char *text = std::strlen(full) <= room ? full : std::strlen(brief) <= room ? brief : nullptr;
                if (text != nullptr)
                    sc3::memory::write(ram, line, text, static_cast<uint32_t>(std::strlen(text) + 1u));
            }
        }
    }
}
