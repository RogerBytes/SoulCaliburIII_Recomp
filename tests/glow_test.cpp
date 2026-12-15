#include "../bozo/port/sc3_glow.h"
#include <cassert>

int main()
{
    using namespace sc3::offscreen;
    const GlowCopy all = glowCopy(0u); // the layer's end: the whole frame
    assert(!all.clearFirst && !all.alphaTest);
    const GlowCopy menus = glowCopy(0x28u); // a menu's glow: the bright parts only
    assert(menus.clearFirst && menus.alphaTest && menus.reference == 0x28u);
    assert(glowCopy(0xDEu).reference == 0xDEu); // above the frame's 0x80: nothing passes, as on the console
    assert(glowCopy(0x1FFu).reference == 0xFFu);
    return 0;
}
