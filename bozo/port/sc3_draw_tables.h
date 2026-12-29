#pragma once

#include "sc3_draw_data.h"
#include "sc3_sprite_state.h"
#include "sc3_text_state.h"

namespace sc3::memory
{
    struct FontLinks
    {
        uint32_t descriptor, glyphSt, kerning;
    };

    struct IconCoordinates
    {
        float s0, t0, s1, t1;
    };

    class DrawTables : private DrawData<const uint8_t>
    {
        template <class T, uint32_t Base, uint32_t Count>
        T entry(uint32_t index, auto read) const
        {
            if (index < Count)
                return globalRecord<T[Count], Base>(ram)[index];
            return read(Base + index * static_cast<uint32_t>(sizeof(T)));
        }

    public:
        static constexpr uint32_t fontCount = 6, iconCount = 18;
        static_assert(addr::FontDescs + 28 * fontCount == addr::TextTex2);
        static_assert(addr::IconSt + sizeof(IconCoordinates) * iconCount <= addr::TwoD);

        explicit DrawTables(const uint8_t *ram) : DrawData(ram, 0) {}

        FontLinks font(uint8_t index) const
        {
            const auto read = [this](uint32_t at) { return load<uint32_t>(ram, at); };
            return {addr::FontDescs + index * 28u, entry<uint32_t, addr::FontSt, fontCount>(index, read),
                    entry<uint32_t, addr::FontKerning, fontCount>(index, read)};
        }

        uint64_t textTexture(const TextState &state) const
        {
            return entry<uint64_t, addr::TextTex2, fontCount * 16>(state.textureIndex(), [this](uint32_t at) { return load<uint64_t>(ram, at); });
        }

        uint64_t textAlpha(uint8_t index) const
        {
            return entry<uint64_t, addr::TextAlphas, 6>(index, [this](uint32_t at) { return load<uint64_t>(ram, at); });
        }

        int8_t shift(uint8_t code) const { return globalRecord<int8_t[256], addr::GlyphShift>(ram)[code]; }
        uint32_t accents() const { return globalRecord<uint32_t, addr::Accents>(ram); }
        uint8_t accent(uint8_t code) const { return field<uint8_t>(accents() + (code - 0xc0u)); }
        uint32_t insertMode() const { return globalRecord<uint32_t, addr::InsertMode>(ram); }
        uint64_t labelAlpha(uint32_t index, auto read) const { return entry<uint64_t, addr::AlphaTable, 4>(index, read); }

        uint64_t labelAlpha(uint32_t index) const
        {
            return labelAlpha(index, [this](uint32_t at) { return field<uint64_t>(at); });
        }

        const IconCoordinates &icon(uint32_t index) const
        {
            return globalRecord<IconCoordinates[iconCount], addr::IconSt>(ram)[index];
        }

        uint32_t screenTexture(uint8_t index) const
        {
            const auto &tables = spriteTables(ram);
            if (index < std::size(tables.tex1))
                return tables.tex1[index];
            return load<uint32_t>(ram, addr::ScreenTex1 + index * 4u);
        }

        const float *depthClamp() const { return globalRecord<float[4], addr::ObjectDepthClamp>(ram); }
        const float *depthMin() const { return globalRecord<float[4], addr::StripDepthMin>(ram); }
    };
}
