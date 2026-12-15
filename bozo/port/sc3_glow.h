// How the menus' glow copies the frame to its half image (sc3_offscreen.cpp), on its own: a test includes it alone.
// The game's copy has TEST ATE, ATST GEQUAL, AREF the glow's reference, AFAIL KEEP over a half image cleared to black:
// only the frame's pixels at or above the reference glow. Reference 0 (the layer's end, 0x1725C0) passes everything.
#pragma once

#include <algorithm>
#include <cstdint>

namespace sc3::offscreen
{
    struct GlowCopy
    {
        bool clearFirst = false; // the half image cleared to black before the copy
        bool alphaTest = false;  // the frame's own alpha tested, GEQUAL `reference`
        uint8_t reference = 0;
    };

    inline GlowCopy glowCopy(uint32_t reference)
    {
        if (reference == 0u)
            return {};
        return {true, true, static_cast<uint8_t>(std::min<uint32_t>(reference, 0xFFu))};
    }
}
