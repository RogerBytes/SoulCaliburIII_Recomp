// SC3_2D_DUMP's key: F10 held asks for one frame's relevé (sc3_material.cpp's wideFrame looks at it every frame).
// Windows builds only (the window's own key events belong to BozoEngine); elsewhere the releve.txt file alone asks.
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace sc3::draw
{
    bool dumpKeyDown()
    {
#ifdef _WIN32
        return (GetAsyncKeyState(VK_F10) & 0x8000) != 0;
#else
        return false;
#endif
    }
}
