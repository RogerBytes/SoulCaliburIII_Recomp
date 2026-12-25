// The clipped triangles of 0x114018's strips (sc3_2d.cpp), on their own: a test includes it alone.
// Positions are the GS's coordinates times w, so an edge is cut before the division.
#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace sc3::twoD
{
    constexpr float kStripNearW = 0.08f;
    constexpr float kStripRange = 65535.0f / 16.0f;

    struct StripClipVertex
    {
        std::array<float, 2> st{};
        std::array<float, 4> colour{};
        std::array<float, 4> position{};
    };

    // The strip's triangles that have one of `clipped` (ascending places), each once, by their first vertex.
    inline std::vector<uint32_t> clippedStripTriangles(const std::vector<uint32_t> &clipped, uint32_t count)
    {
        std::vector<uint32_t> out;
        uint32_t next = 0;
        for (const uint32_t vertex : clipped)
            for (uint32_t first = std::max(next, vertex < 2u ? 0u : vertex - 2u); first <= vertex && first + 2u < count; ++first)
            {
                out.push_back(first);
                next = first + 1u;
            }
        return out;
    }

    // The part of a triangle in front of the view and on the GS's range: a fan, empty when nothing is left.
    inline std::vector<StripClipVertex> clipStripTriangle(const std::array<StripClipVertex, 3> &triangle)
    {
        const auto distance = [](const StripClipVertex &v, int plane)
        {
            const float w = v.position[3];
            switch (plane)
            {
            case 0:
                return w - kStripNearW;
            case 1:
                return v.position[0];
            case 2:
                return kStripRange * w - v.position[0];
            case 3:
                return v.position[1];
            default:
                return kStripRange * w - v.position[1];
            }
        };
        const auto between = [](const StripClipVertex &a, const StripClipVertex &b, float t)
        {
            StripClipVertex v;
            for (size_t i = 0; i < v.st.size(); ++i)
                v.st[i] = a.st[i] + (b.st[i] - a.st[i]) * t;
            for (size_t i = 0; i < v.colour.size(); ++i)
                v.colour[i] = a.colour[i] + (b.colour[i] - a.colour[i]) * t;
            for (size_t i = 0; i < v.position.size(); ++i)
                v.position[i] = a.position[i] + (b.position[i] - a.position[i]) * t;
            return v;
        };
        std::vector<StripClipVertex> fan(triangle.begin(), triangle.end());
        for (int plane = 0; plane < 5 && !fan.empty(); ++plane)
        {
            std::vector<StripClipVertex> kept;
            for (size_t i = 0; i < fan.size(); ++i)
            {
                const StripClipVertex &a = fan[i], &b = fan[(i + 1u) % fan.size()];
                const float da = distance(a, plane), db = distance(b, plane);
                if (da >= 0.0f)
                    kept.push_back(a);
                if ((da >= 0.0f) != (db >= 0.0f))
                    kept.push_back(between(a, b, da / (da - db)));
            }
            fan = std::move(kept);
        }
        if (fan.size() < 3u)
            fan.clear();
        return fan;
    }
}
