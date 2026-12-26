#include "../bozo/port/sc3_strip_clip.h"
#include <cassert>
#include <cmath>

using namespace sc3::twoD;

namespace
{
    StripClipVertex at(float x, float y, float w, float s = 0.0f)
    {
        StripClipVertex v;
        v.st = {s, 0.0f};
        v.colour = {s * 128.0f, 0.0f, 0.0f, 128.0f};
        v.position = {x * w, y * w, 0.0f, w};
        return v;
    }

    bool inside(const std::vector<StripClipVertex> &fan)
    {
        for (const StripClipVertex &v : fan)
        {
            const float w = v.position[3], x = v.position[0] / w, y = v.position[1] / w;
            if (w < kStripNearW * 0.999f || x < -0.01f || x > kStripRange + 0.01f || y < -0.01f || y > kStripRange + 0.01f)
                return false;
        }
        return true;
    }
}

int main()
{
    using Places = std::vector<uint32_t>;
    assert(clippedStripTriangles({}, 8u).empty());
    assert((clippedStripTriangles({0u}, 8u) == Places{0u}));
    assert((clippedStripTriangles({3u}, 8u) == Places{1u, 2u, 3u}));
    assert((clippedStripTriangles({3u, 4u}, 8u) == Places{1u, 2u, 3u, 4u}));
    assert((clippedStripTriangles({1u, 6u, 7u}, 8u) == Places{0u, 1u, 4u, 5u}));
    assert(clippedStripTriangles({0u, 1u}, 2u).empty());

    const auto whole = clipStripTriangle({at(2000, 2000, 1), at(2100, 2000, 1), at(2000, 2100, 1)});
    assert(whole.size() == 3u && whole[1].position[0] == 2100.0f);

    const auto behind = clipStripTriangle({at(2000, 2000, -1), at(2100, 2000, 0.01f), at(2000, 2100, -2)});
    assert(behind.empty());

    StripClipVertex back = at(2000, 2000, 1, 1.0f);
    back.position = {-2000.0f, -2000.0f, 0.0f, -1.0f};
    const auto crossing = clipStripTriangle({at(2000, 2000, 1), at(2100, 2000, 1), back});
    assert(crossing.size() >= 3u && inside(crossing));
    for (const StripClipVertex &v : crossing)
        assert(std::fabs(v.colour[0] - v.st[0] * 128.0f) < 0.01f);

    const auto wide = clipStripTriangle({at(-5000, 2000, 1), at(9000, 2000, 1), at(2000, 9000, 1)});
    assert(wide.size() > 3u && inside(wide));
    assert(clipStripTriangle({at(5000, 10, 1), at(6000, 10, 1), at(5000, 90, 1)}).empty());
    return 0;
}
