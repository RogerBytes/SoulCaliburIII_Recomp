// Modern fonts (test, the Game tab's "Modern fonts", off by default; SC3_TTF_FONTS=1): the mode menu's labels (Solo,
// Combat VS, Magasin, Options) written with a TrueType font (Forum, embedded: sc3_font_forum.cpp) in place of the game's
// letters. The game draws a label as one draw of sprites, a letter each, from its font page (001340ef, the white letters
// with their black outline); the port reads each sprite's cell in that page back to its character, then draws the whole
// word at once from a picture made here once per word: the font's own spacing and kerning, every letter at one size on
// one baseline, bold, a black outline as the game's. Placed on the game's word as the 2D's rules left it: its middle on
// theirs, its baseline on their baseline, its capitals as high as theirs. A word with anything it cannot read (an icon,
// a symbol) is left to the game.
#include "sc3_fonts.h"

#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "third_party/stb_truetype.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <map>
#include <mutex>
#include <vector>

namespace sc3::fonts
{
    extern const uint8_t kForum[];
    extern const size_t kForumSize;

    namespace
    {
        std::atomic<bool> g_on = []
        {
            const char *setting = std::getenv("SC3_TTF_FONTS");
            return setting && *setting && *setting != '0';
        }();

        // The menus' letters in the font page (001340ef), cell by cell: 22 texels apart from x 2, rows 26 apart from
        // y 462 (the white letters with their outline, under the titles' big ones). 0: an icon, a symbol (not read).
        const char32_t *const kMenuRows[] = {
            U"ABCDEFGHIJKLMNOPQRSTUVW",
            U"XYZ&1234567890!?.,-:;’",
            U"",
            U"\1\1\1\1\1\1abcdefghijklmnopq",
            U"rstuvwxyz\"#()×/=<>_\1*%~",
            U"ÇÀÈÌÒÙÉÂÊÎÔÛÄËÏÖÜÑŒß¡¿ç",
            U"àèìòùéíóúâêîôûäëïöüñœ",
            U"\1\1\1\1\1\1\1@'\1\1\1\1\1\1\1\1\1\1\1\1ÁÚ",
            U"ÓÍá",
        };

        // Each cell's ink (its letter with its outline), its first and last columns in the cell, measured on the page
        // (-1: an empty cell). Two letters of a word are drawn with their inks touching (-2.5 to 1 texel apart): 3 or more
        // apart, a space between them (5 to 6 in the game's words).
        constexpr float kInkLeft[9][23] = {
            {0.0f, 0.5f, 0.0f, 0.25f, 1.0f, 2.0f, 0.0f, 0.25f, 5.5f, 2.0f, 0.5f, 2.0f, 0.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.5f, 2.0f, 1.0f, 0.5f, 0.5f, 0.0f},
            {0.0f, 1.0f, 2.0f, 0.25f, 5.0f, 1.25f, 1.25f, 2.0f, 2.0f, 2.0f, 2.75f, 2.25f, 2.0f, 2.0f, 7.0f, 3.0f, 7.0f, 8.25f, 4.0f, 8.0f, 7.5f, 10.25f, 0.0f},
            {4.0f, 6.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.25f, 0.25f, 0.25f, 2.0f, 0.25f, 0.25f, 2.0f, 3.0f, 2.0f, 0.0f, 0.25f},
            {0.25f, 0.25f, 2.0f, 0.25f, 0.25f, 2.0f, 2.75f, 2.5f, 2.25f, 2.0f, 3.0f, 5.0f, 2.0f, 3.25f, 6.25f, 3.25f, 3.25f, 6.25f, 1.0f, 2.25f, 3.25f, 3.25f, 3.0f},
            {4.5f, 3.75f, 3.0f, 2.5f, 2.0f, 1.0f, 2.25f, 3.0f, 3.5f, 6.0f, 2.0f, 5.5f, 6.0f, 2.5f, 3.5f, 2.0f, 2.5f, 3.0f, 3.0f, 2.25f, 4.25f, 1.25f, 1.0f},
            {0.0f, 0.0f, 1.0f, 3.5f, 0.0f, 0.5f, 1.0f, 0.0f, 1.0f, 4.25f, 0.0f, 0.5f, 0.0f, 1.0f, 4.25f, 0.0f, 0.5f, 0.0f, 0.0f, 0.5f, 7.0f, 2.0f, 2.25f},
            {2.75f, 3.0f, 3.5f, 3.25f, 2.5f, 3.0f, 4.75f, 3.25f, 2.75f, 2.5f, 3.0f, 4.5f, 3.25f, 2.5f, 2.75f, 3.0f, 4.5f, 3.25f, 2.5f, 2.25f, 0.0f, 0.0f, 0.25f},
            {0.0f, 7.0f, 6.25f, 5.25f, 0.25f, 0.0f, 0.0f, 0.25f, 8.0f, 1.25f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 3.0f, 3.0f, 3.0f, 3.25f, 2.0f, 0.0f, 0.5f},
            {0.0f, 6.25f, 2.75f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.25f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f},
        };
        constexpr float kInkRight[9][23] = {
            {20.5f, 18.25f, 19.0f, 19.25f, 18.0f, 18.0f, 20.0f, 19.5f, 14.25f, 17.5f, 20.25f, 18.0f, 20.75f, 20.0f, 20.25f, 18.0f, 20.0f, 19.25f, 18.0f, 18.75f, 19.75f, 19.75f, 20.5f},
            {20.0f, 19.75f, 18.75f, 20.75f, 15.75f, 18.0f, 18.0f, 19.0f, 19.0f, 18.25f, 18.0f, 19.0f, 18.0f, 18.0f, 14.0f, 17.0f, 13.0f, 15.75f, 13.0f, 14.0f, 15.0f, 17.5f, 19.75f},
            {17.0f, 20.0f, 14.0f, 21.0f, 20.0f, 20.0f, 20.25f, 20.0f, 20.0f, 20.0f, 20.0f, 19.75f, 19.75f, 20.0f, 19.75f, 19.75f, 18.0f, 18.0f, 19.75f, 17.0f, 18.0f, 19.75f, 19.75f},
            {20.0f, 19.75f, 19.75f, 18.0f, 18.0f, 19.75f, 17.75f, 18.0f, 16.75f, 17.75f, 17.5f, 16.5f, 18.0f, 18.0f, 14.0f, 14.5f, 18.75f, 13.75f, 20.0f, 17.0f, 17.0f, 18.5f, 17.75f},
            {16.25f, 17.0f, 14.25f, 17.0f, 17.0f, 18.75f, 17.5f, 17.75f, 16.75f, 13.0f, 17.5f, 13.5f, 14.0f, 17.0f, 16.5f, 18.0f, 17.0f, 17.5f, 18.0f, 17.0f, 16.5f, 18.75f, 18.75f},
            {19.0f, 20.5f, 18.0f, 15.75f, 20.25f, 19.75f, 18.0f, 20.5f, 18.0f, 15.75f, 20.25f, 19.75f, 20.5f, 18.0f, 16.0f, 20.25f, 19.75f, 20.0f, 19.75f, 18.0f, 14.0f, 16.0f, 16.75f},
            {17.75f, 17.5f, 15.5f, 17.0f, 17.0f, 17.5f, 16.5f, 17.0f, 17.0f, 17.75f, 17.5f, 15.75f, 17.0f, 17.0f, 17.5f, 17.5f, 16.0f, 17.0f, 17.0f, 17.0f, 20.25f, 20.25f, 19.75f},
            {20.0f, 13.0f, 14.75f, 13.75f, 19.75f, 19.5f, 19.5f, 18.0f, 12.0f, 18.25f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 19.0f, 17.0f, 17.0f, 16.75f, 17.0f, 10.0f, 20.5f, 19.75f},
            {20.0f, 18.5f, 17.75f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.25f, 20.0f, 20.0f, 18.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f},
        };

        // The word's picture: kScale texels a game texel (the font page's). Measured on the page (the H): its white
        // rows 1 to 18 of its cell's 25 (17 high, its foot on row 18), its black outline a texel round it.
        constexpr float kScale = 8.0f;
        constexpr float kCellBaseline = 18.0f, kCapHeight = 17.0f;
        constexpr float kBold = 0.0f, kOutline = 9.0f;  // picture texels: the stroke made fatter, then the outline round it
        constexpr int kPad = 20;                         // picture texels round each letter (its distance field's reach)
        constexpr float kEdge = 180.0f, kPerTexel = kEdge / kPad;

        stbtt_fontinfo &font()
        {
            static stbtt_fontinfo info;
            static std::once_flag once;
            std::call_once(once, [] { stbtt_InitFont(&info, kForum, stbtt_GetFontOffsetForIndex(kForum, 0)); });
            return info;
        }

        // The font's scale in the picture: the H (its stroke made fatter) as high as the game's 17 white rows.
        float pictureScale()
        {
            int x0, y0, x1, y1;
            stbtt_GetCodepointBox(&font(), 'H', &x0, &y0, &x1, &y1);
            return (kCapHeight * kScale - 2.0f * kBold) / static_cast<float>(y1 - y0);
        }

        Word make(const std::u32string &text)
        {
            stbtt_fontinfo &info = font();
            const float scale = pictureScale();
            int ascent, descent, gap;
            stbtt_GetFontVMetrics(&info, &ascent, &descent, &gap);
            const int baseline = static_cast<int>(std::ceil(ascent * scale)) + kPad;
            const int height = baseline + static_cast<int>(std::ceil(-descent * scale)) + kPad;
            // The pen along the word (the advances, kerned): each letter's place on it.
            std::vector<int> pens;
            float pen = static_cast<float>(kPad);
            for (size_t i = 0; i < text.size(); ++i)
            {
                pens.push_back(static_cast<int>(std::lround(pen)));
                int advance, bearing;
                stbtt_GetCodepointHMetrics(&info, static_cast<int>(text[i]), &advance, &bearing);
                pen += advance * scale;
                if (i + 1 < text.size())
                    pen += stbtt_GetCodepointKernAdvance(&info, static_cast<int>(text[i]), static_cast<int>(text[i + 1])) * scale;
            }
            const int w = static_cast<int>(std::ceil(pen)) + kPad;
            // The letters' distance fields (inside high), joined: the nearest letter's at each texel.
            std::vector<uint8_t> field(static_cast<size_t>(w) * height, 0);
            for (size_t i = 0; i < text.size(); ++i)
            {
                int gw = 0, gh = 0, xoff = 0, yoff = 0;
                unsigned char *sdf = stbtt_GetCodepointSDF(&info, scale, static_cast<int>(text[i]), kPad, static_cast<unsigned char>(kEdge),
                                                           kPerTexel, &gw, &gh, &xoff, &yoff);
                if (!sdf)
                    continue;
                for (int y = 0; y < gh; ++y)
                    for (int x = 0; x < gw; ++x)
                    {
                        const int xx = pens[i] + xoff + x, yy = baseline + yoff + y;
                        if (xx >= 0 && xx < w && yy >= 0 && yy < height)
                        {
                            uint8_t &d = field[static_cast<size_t>(yy) * w + xx];
                            d = std::max(d, sdf[y * gw + x]);
                        }
                    }
                stbtt_FreeSDF(sdf, nullptr);
            }
            // White where the bold stroke is, black out to the outline's edge, both edges smoothed over a texel.
            auto texture = std::make_shared<bozo::render::Texture>();
            texture->width = static_cast<uint32_t>(w), texture->height = static_cast<uint32_t>(height);
            texture->rgba.resize(static_cast<size_t>(w) * height);
            int inkLeft = w, inkRight = 0;
            for (int y = 0; y < height; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const size_t i = static_cast<size_t>(y) * w + x;
                    const float d = (static_cast<float>(field[i]) - kEdge) / kPerTexel; // texels inside the letter's edge
                    const float white = std::clamp(d + kBold + 0.5f, 0.0f, 1.0f);
                    const float cover = std::clamp(d + kBold + kOutline + 0.5f, 0.0f, 1.0f);
                    const uint32_t grey = static_cast<uint32_t>(std::lround(16.0f + (255.0f - 16.0f) * white));
                    const uint32_t alpha = static_cast<uint32_t>(std::lround(255.0f * cover));
                    texture->rgba[i] = (alpha << 24) | (grey << 16) | (grey << 8) | grey;
                    if (alpha > 0u)
                        inkLeft = std::min(inkLeft, x), inkRight = std::max(inkRight, x + 1);
                }
            static uint64_t serial = 0;
            texture->key = 0x5454460000000000ull | ++serial, texture->version = 1;
            Word word;
            word.texture = std::move(texture);
            word.scale = kScale;
            word.baseline = static_cast<float>(baseline);
            word.inkLeft = static_cast<float>(std::min(inkLeft, inkRight));
            word.inkRight = static_cast<float>(inkRight);
            return word;
        }
    }

    bool on() { return g_on.load(std::memory_order_relaxed); }
    void setOn(bool enabled) { g_on.store(enabled, std::memory_order_relaxed); }

    char32_t menuLetter(float u, float v)
    {
        const int row = static_cast<int>(std::lround((v - 462.0f) / 26.0f));
        const int column = static_cast<int>(std::lround((u - 2.0f) / 22.0f));
        if (row < 0 || row > 8 || column < 0 || std::fabs(u - (2.0f + 22.0f * column)) > 1.5f || std::fabs(v - (462.0f + 26.0f * row)) > 1.5f)
            return 0;
        const char32_t *letters = kMenuRows[row];
        for (int i = 0; i < column; ++i)
            if (!letters[i])
                return 0;
        const char32_t letter = letters[column];
        return letter == U'\1' ? 0 : letter;
    }

    bool menuInk(float u, float v, float &left, float &right)
    {
        const int row = static_cast<int>(std::lround((v - 462.0f) / 26.0f));
        const int column = static_cast<int>(std::lround((u - 2.0f) / 22.0f));
        if (row < 0 || row > 8 || column < 0 || column > 22 || kInkLeft[row][column] < 0.0f)
            return false;
        left = kInkLeft[row][column], right = kInkRight[row][column];
        return true;
    }

    float spaceGap() { return 3.0f; }

    float capHeight() { return kCapHeight; }
    float cellBaseline() { return kCellBaseline; }

    const Word *menuWord(const std::u32string &text)
    {
        static std::mutex mutex;
        static std::map<std::u32string, Word> words;
        std::lock_guard<std::mutex> lock(mutex);
        auto it = words.find(text);
        if (it == words.end())
            it = words.emplace(text, make(text)).first;
        return &it->second;
    }
}
