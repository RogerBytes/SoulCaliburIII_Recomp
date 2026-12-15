// The recolouring of an HD texture's texels (sc3_recolour.cpp), on its own: no engine, so a test includes it alone.
// The base's texels name the palette entries it uses (their colours as decoded: the first palette's); each HD texel takes
// the nearest of those entries' first colours and moves by that entry's change to the game's colour: the upscale's
// shading and detail kept over the new colour.
#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace sc3::recolour
{
    inline int channel(uint32_t c, int i) { return static_cast<int>((c >> (i * 8)) & 0xFFu); }

    // The entries of `from` the base's texels use, in order (none: nothing to recolour).
    inline std::vector<uint32_t> usedEntries(const std::vector<uint32_t> &baseRgba, const std::vector<uint32_t> &from)
    {
        std::vector<bool> used(from.size(), false);
        std::unordered_map<uint32_t, uint32_t> entryOf;
        for (uint32_t e = 0; e < from.size(); ++e)
            entryOf.emplace(from[e], e);
        for (uint32_t c : baseRgba)
            if (const auto it = entryOf.find(c); it != entryOf.end())
                used[it->second] = true;
        std::vector<uint32_t> entries;
        for (uint32_t e = 0; e < used.size(); ++e)
            if (used[e])
                entries.push_back(e);
        return entries;
    }

    // `hd` recoloured in place from `from` to `to` through `entries` (not empty). The nearest entry is looked up by the
    // texel's quantised colour (5 bits a colour, 4 of alpha), alpha weighing twice.
    inline void recolourTexels(std::vector<uint32_t> &hd, const std::vector<uint32_t> &from, const std::vector<uint32_t> &to,
                               const std::vector<uint32_t> &entries)
    {
        std::vector<int16_t> nearest(size_t(1) << 19, int16_t(-1));
        const auto entryFor = [&](uint32_t c)
        {
            const uint32_t q = ((c >> 3) & 0x1Fu) | (((c >> 11) & 0x1Fu) << 5) | (((c >> 19) & 0x1Fu) << 10) | (((c >> 28) & 0xFu) << 15);
            int16_t &e = nearest[q];
            if (e < 0)
            {
                long best = -1;
                for (uint32_t i : entries)
                {
                    const uint32_t p = from[i];
                    long d = 0;
                    for (int ch = 0; ch < 4; ++ch)
                    {
                        const long v = channel(c, ch) - channel(p, ch);
                        d += v * v * (ch == 3 ? 2 : 1);
                    }
                    if (best < 0 || d < best)
                        best = d, e = static_cast<int16_t>(i);
                }
            }
            return static_cast<uint32_t>(e);
        };
        for (uint32_t &c : hd)
        {
            const uint32_t e = entryFor(c), was = from[e], now = to[e];
            uint32_t out = 0;
            for (int ch = 0; ch < 4; ++ch)
                out |= static_cast<uint32_t>(std::clamp(channel(now, ch) + channel(c, ch) - channel(was, ch), 0, 255)) << (ch * 8);
            c = out;
        }
    }
}
