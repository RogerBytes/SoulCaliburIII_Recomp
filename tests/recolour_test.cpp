#include "../bozo/port/sc3_recolour_texels.h"
#include <cassert>

int main()
{
    using namespace sc3::recolour;
    // A two-colour item: entry 1 (red) and entry 3 (blue) used; entries 0 and 2 not.
    const std::vector<uint32_t> from = {0xFF000000u, 0x800000FFu, 0x8000FF00u, 0x80FF0000u};
    const std::vector<uint32_t> to = {0xFF000000u, 0x8000FFFFu, 0x80000000u, 0x80202020u};
    const std::vector<uint32_t> base = {0x800000FFu, 0x80FF0000u, 0x800000FFu, 0x12345678u};
    const std::vector<uint32_t> entries = usedEntries(base, from);
    assert((entries == std::vector<uint32_t>{1u, 3u}));
    assert(usedEntries({0x11111111u}, from).empty());

    // HD texels near red follow red's change (+FF green), keeping their own shading; near blue, blue's change.
    std::vector<uint32_t> hd = {0x800000FFu, 0x800000F0u, 0x80FF0000u, 0x80F00000u};
    recolourTexels(hd, from, to, entries);
    assert(hd[0] == 0x8000FFFFu);         // red itself: the new colour
    assert(hd[1] == 0x8000FFF0u);         // a darker red: the new colour as dark
    assert(hd[2] == 0x80202020u);         // blue itself
    assert(hd[3] == 0x80112020u);         // a darker blue (0xF0 for 0xFF): 0x20 - 0x0F in that channel
    // An unused entry never wins: a green texel goes to the nearest used one.
    std::vector<uint32_t> green = {0x8000FF00u};
    recolourTexels(green, from, to, entries);
    assert(green[0] != 0x80000000u);
    return 0;
}
