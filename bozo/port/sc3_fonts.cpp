// Modern fonts (test, the Game tab's "Modern fonts (test)", off by default; SC3_TTF_FONTS=1): the mode menu's labels and
// its books' lists (Solo...) written with a TrueType font (Forum, embedded: sc3_font_forum.cpp) in place of the game's
// letters. The game draws a line as one draw of sprites, a letter each, from its font page (001340ef: the white letters
// with their black outline, or the same cells black for a shadow); the port reads each sprite's cell back to its
// character, then draws the whole line at once from a picture made here once per line: Forum's own advances and its
// pair adjustments (GPOS, as HarfBuzz applies them: sc3_font_forum_pairs.h), every letter at one size on one baseline,
// a thin black outline. Placed on the game's line as the 2D's rules left it: its first letter's ink where theirs starts,
// its baseline on theirs, its capitals as high as theirs. A line with anything it cannot read (an icon, a symbol) is
// left to the game.
#include "sc3_fonts.h"
#include "sc3_font_forum_pairs.h"

#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "third_party/stb_truetype.h"

#include <algorithm>
#include <atomic>
#include <iterator>
#include <utility>
#include <cmath>
#include <cstdlib>
#include <map>
#include <mutex>
#include <thread>
#include <tuple>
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

        // The word's picture: kScale texels a game texel (the font page's; about the screen's own at 1440 lines, the GPU's
        // levels below it). Measured on the page (the H): its white rows 1 to 18 of its cell's 25 (17 high, its foot on
        // row 18). The font as drawn (no bolder stroke); a thin black outline round it (0.65 of a game texel: Forum's
        // strokes are thin, a thicker one filled the gaps between letters); the shadow (the black page's draw) the letter
        // itself, a quarter of a game texel fuller, its edge soft (spread over a game texel).
        constexpr float kScale = 4.0f;
        constexpr float kCellBaseline = 18.0f, kCapHeight = 17.0f;
        constexpr float kOutline = 2.6f, kShadow = 1.0f, kShadowSoft = 4.0f; // picture texels (the shadow's edge spread over 4)
        constexpr int kPad = 6;                          // picture texels round each letter (its distance field's reach)
        constexpr float kEdge = 180.0f, kPerTexel = kEdge / kPad;
        // Forum's own underline (its post table): 75 units under the baseline, 50 thick.
        constexpr float kUnderlinePosition = -75.0f, kUnderlineThickness = 50.0f;

        stbtt_fontinfo &font()
        {
            static stbtt_fontinfo info;
            static std::once_flag once;
            std::call_once(once, [] { stbtt_InitFont(&info, kForum, stbtt_GetFontOffsetForIndex(kForum, 0)); });
            return info;
        }

        // The font's scale in the picture: the H as high as the game's 17 white rows.
        float pictureScale()
        {
            static const float scale = []
            {
                int x0, y0, x1, y1;
                stbtt_GetCodepointBox(&font(), 'H', &x0, &y0, &x1, &y1);
                return kCapHeight * kScale / static_cast<float>(y1 - y0);
            }();
            return scale;
        }

        // The space between two letters (font units): Forum's own pair adjustments (sc3_font_forum_pairs.h).
        int pairAdjust(char32_t first, char32_t second)
        {
            const Pair *begin = std::begin(kForumPairs), *end = std::end(kForumPairs);
            const Pair *it = std::lower_bound(begin, end, std::make_pair(first, second), [](const Pair &p, const std::pair<char32_t, char32_t> &k)
                                              { return p.first != k.first ? p.first < k.first : p.second < k.second; });
            return it != end && it->first == first && it->second == second ? it->adjust : 0;
        }

        // A letter's distance field (inside high), made once.
        struct Field
        {
            std::vector<uint8_t> values;
            int width = 0, height = 0, x = 0, y = 0;
        };
        std::mutex g_fieldsMutex;
        std::map<char32_t, Field> g_fields;
        const Field &field(char32_t letter)
        {
            {
                std::lock_guard<std::mutex> lock(g_fieldsMutex);
                auto it = g_fields.find(letter);
                if (it != g_fields.end())
                    return it->second;
            }
            Field f;
            if (unsigned char *sdf = stbtt_GetCodepointSDF(&font(), pictureScale(), static_cast<int>(letter), kPad, static_cast<unsigned char>(kEdge),
                                                           kPerTexel, &f.width, &f.height, &f.x, &f.y))
            {
                f.values.assign(sdf, sdf + static_cast<size_t>(f.width) * f.height);
                stbtt_FreeSDF(sdf, nullptr);
            }
            std::lock_guard<std::mutex> lock(g_fieldsMutex);
            return g_fields.emplace(letter, std::move(f)).first->second; // a map's elements stay where they are
        }

        // The menus' letters' fields made beforehand, in the background, once the option is on: a screen's lines are then
        // put together at once (each letter's field made in the draw took a tenth of a second, the screen hung).
        void warm()
        {
            static std::once_flag once;
            std::call_once(once, []
                           {
                               std::thread([]
                                           {
                                               for (const char32_t *row : kMenuRows)
                                                   for (const char32_t *c = row; *c; ++c)
                                                       if (*c != U'\1')
                                                           field(*c);
                                           })
                                   .detach();
                           });
        }

        Word make(const std::u32string &text, bool shadow, bool underline)
        {
            stbtt_fontinfo &info = font();
            const float scale = pictureScale();
            int ascent, descent, gap;
            stbtt_GetFontVMetrics(&info, &ascent, &descent, &gap);
            const int baseline = static_cast<int>(std::ceil(ascent * scale)) + kPad;
            const int height = baseline + static_cast<int>(std::ceil(-descent * scale)) + kPad;
            // The pen along the word (the advances and the font's pair adjustments): each letter's place on it.
            std::vector<int> pens;
            float pen = static_cast<float>(kPad);
            for (size_t i = 0; i < text.size(); ++i)
            {
                pens.push_back(static_cast<int>(std::lround(pen)));
                int advance, bearing;
                stbtt_GetCodepointHMetrics(&info, static_cast<int>(text[i]), &advance, &bearing);
                if (i + 1 < text.size())
                    advance += pairAdjust(text[i], text[i + 1]);
                pen += advance * scale;
            }
            const int w = static_cast<int>(std::ceil(pen)) + kPad;
            // The letters' distance fields, joined: the nearest letter's at each texel.
            std::vector<uint8_t> joined(static_cast<size_t>(w) * height, 0);
            for (size_t i = 0; i < text.size(); ++i)
            {
                const Field &f = field(text[i]);
                for (int y = 0; y < f.height; ++y)
                    for (int x = 0; x < f.width; ++x)
                    {
                        const int xx = pens[i] + f.x + x, yy = baseline + f.y + y;
                        if (xx >= 0 && xx < w && yy >= 0 && yy < height)
                        {
                            uint8_t &d = joined[static_cast<size_t>(yy) * w + xx];
                            d = std::max(d, f.values[static_cast<size_t>(y) * f.width + x]);
                        }
                    }
            }
            // Underlined (the menus' chosen line): the font's own underline across the line (its first letter's origin to
            // its last advance), joined to the letters' fields as one of them (the same outline, the same edges).
            if (underline)
            {
                const float top = baseline - (kUnderlinePosition + kUnderlineThickness * 0.5f) * scale;
                const float foot = baseline - (kUnderlinePosition - kUnderlineThickness * 0.5f) * scale;
                const float left = static_cast<float>(kPad), right = pen;
                for (int y = std::max(0, static_cast<int>(top) - kPad); y < std::min(height, static_cast<int>(foot) + kPad + 1); ++y)
                    for (int x = std::max(0, static_cast<int>(left) - kPad); x < std::min(w, static_cast<int>(right) + kPad + 1); ++x)
                    {
                        const float cx = x + 0.5f, cy = y + 0.5f;
                        const float dx = std::max(left - cx, cx - right), dy = std::max(top - cy, cy - foot);
                        // Signed distance to the bar (inside positive): the nearest edge inside, the corner's distance outside.
                        const float inside = dx <= 0.0f && dy <= 0.0f ? std::min(-dx, -dy)
                                                                     : -std::sqrt(std::max(dx, 0.0f) * std::max(dx, 0.0f) + std::max(dy, 0.0f) * std::max(dy, 0.0f));
                        const float value = std::clamp(kEdge + inside * kPerTexel, 0.0f, 255.0f);
                        uint8_t &d = joined[static_cast<size_t>(y) * w + x];
                        d = std::max(d, static_cast<uint8_t>(std::lround(value)));
                    }
            }
            // White inside the letter, black out to the outline's edge (the shadow: black, the letter a little fuller),
            // the edges smoothed over a texel.
            auto texture = std::make_shared<bozo::render::Texture>();
            texture->width = static_cast<uint32_t>(w), texture->height = static_cast<uint32_t>(height);
            texture->rgba.resize(static_cast<size_t>(w) * height);
            int inkLeft = w, inkRight = 0;
            for (int y = 0; y < height; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const size_t i = static_cast<size_t>(y) * w + x;
                    const float d = (static_cast<float>(joined[i]) - kEdge) / kPerTexel; // texels inside the letter's edge
                    const float white = shadow ? 0.0f : std::clamp(d + 0.5f, 0.0f, 1.0f);
                    const float cover = shadow ? std::clamp((d + kShadow) / kShadowSoft + 0.5f, 0.0f, 1.0f)
                                               : std::clamp(d + kOutline + 0.5f, 0.0f, 1.0f);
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
    void setOn(bool enabled)
    {
        g_on.store(enabled, std::memory_order_relaxed);
        if (enabled)
            warm();
    }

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

    const Word *menuWord(const std::u32string &text, bool shadow, bool underline)
    {
        static std::mutex mutex;
        static std::map<std::tuple<std::u32string, bool, bool>, Word> words;
        warm();
        std::lock_guard<std::mutex> lock(mutex);
        const auto key = std::make_tuple(text, shadow, underline);
        auto it = words.find(key);
        if (it == words.end())
            it = words.emplace(key, make(text, shadow, underline)).first;
        return &it->second;
    }
}
