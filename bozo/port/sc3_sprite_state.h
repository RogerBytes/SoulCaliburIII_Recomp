#pragma once

#include "sc3_global_record.h"
#include "sc3_region.h"

namespace sc3::memory
{
    struct SpriteTables
    {
        uint32_t insertions[4];
        uint32_t insertion;
        uint32_t reserved;
        uint32_t tex1[3];
        uint8_t reserved2[0x4c];
        float pageSt[4][4];
        uint8_t reserved3[0x40];
        float colourMax[4];
        float spriteAspect[4];
        float screen[4][4];
        uint8_t reserved4[0x30];
        float clip[4];

        uint32_t insertionFor(uint32_t mode) const { return insertions[mode & 3u]; }

        void scalePage(float width, float height)
        {
            pageSt[1][0] = pageSt[3][0] = width;
            pageSt[2][1] = pageSt[3][1] = height;
        }

        const float *screenVector(bool aspect, bool wide) const
        {
            return screen[(aspect ? 2 : 0) + (wide ? 1 : 0)];
        }
    };

    static_assert(addr::StripTable + offsetof(SpriteTables, insertion) == addr::StripInsertion);
    static_assert(addr::StripTable + offsetof(SpriteTables, tex1) == addr::ScreenTex1);
    static_assert(addr::StripTable + offsetof(SpriteTables, pageSt) == addr::ObjectSt);
    static_assert(addr::StripTable + offsetof(SpriteTables, colourMax) == addr::StripColourMax);
    static_assert(addr::StripTable + offsetof(SpriteTables, spriteAspect) == addr::ScreenSpriteAspect);
    static_assert(addr::StripTable + offsetof(SpriteTables, screen) == addr::ScreenVector);
    static_assert(addr::ScreenVector + 0x10 == addr::ScreenVectorWide);
    static_assert(addr::ScreenVector + 0x20 == addr::ScreenVectorAspect);
    static_assert(addr::ScreenVector + 0x30 == addr::ScreenVectorAspectWide);
    static_assert(addr::StripTable + offsetof(SpriteTables, clip) == addr::StripClip);

    template <class Byte>
    inline auto &spriteTables(Byte *ram)
    {
        return globalRecord<SpriteTables, addr::StripTable>(ram);
    }

    struct LabelState
    {
        uint8_t reserved[0x4c];
        uint32_t textureFile;
        uint8_t reserved2[0x18];
        float depth;
    };

    template <class Byte>
    inline auto &labelState(Byte *ram)
    {
        return globalRecord<LabelState, addr::TwoD>(ram);
    }
}
