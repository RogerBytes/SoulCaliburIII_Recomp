#pragma once

#include "sc3_global_record.h"
#include "sc3_region.h"

#include <array>
#include <bit>

namespace sc3::memory
{
    struct TextState
    {
        uint8_t font, palette, reserved1[2], kerning, alpha, layer, reserved2;
        float kernScale;
        uint32_t reserved3;
        struct Cursor
        {
            float x, y, z;
            uint32_t reserved;
        } cursor;
        float colour[4], projected[3];
        uint32_t projectedW;
        float advance, reserved4, width, height, worldAdvance, lineHeight;
        uint32_t rgba, q;
        float offset;
        uint32_t reserved5;

        uint32_t textureIndex() const { return font * 16u + palette; }
        uint64_t glyphColour() const { return (uint64_t{q} << 32) | rgba; }
        std::array<uint64_t, 2> cursorWords() const
        {
            return std::bit_cast<std::array<uint64_t, 2>>(cursor);
        }
    };

    static_assert(sizeof(TextState) == 0x68);
    static_assert(offsetof(TextState, cursor) == 0x10);
    static_assert(offsetof(TextState, projected) == 0x30);
    static_assert(offsetof(TextState, rgba) == 0x58);

    inline TextState &textState(uint8_t *ram)
    {
        return globalRecord<TextState, addr::TextState>(ram);
    }
}
