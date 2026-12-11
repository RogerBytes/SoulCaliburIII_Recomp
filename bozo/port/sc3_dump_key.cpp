// SC3_2D_DUMP's keys: F10 or F12 (BozoEngine's screenshot: the picture and its draw list together) asks for one frame's draw list (sc3_material.cpp's wideFrame looks at it every frame).
// Windows builds only (the window's own key events belong to BozoEngine); elsewhere the draws.txt file alone asks.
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
        return (GetAsyncKeyState(VK_F10) & 0x8000) != 0 || (GetAsyncKeyState(VK_F12) & 0x8000) != 0;
#else
        return false;
#endif
    }

    // F4 (test, SC3_2D_DUMP): the next texture of the sky and far scenery's routine (0xC18) hidden (sc3_meshes.cpp).
    bool hideTextureKeyDown()
    {
#ifdef _WIN32
        return (GetAsyncKeyState(VK_F4) & 0x8000) != 0;
#else
        return false;
#endif
    }

    // F1 (test, SC3_FIGHT_TRACE; F7 is BozoEngine's state load): a mark in the fight's trace (the moment a sound glitch was heard).
    bool markKeyDown()
    {
#ifdef _WIN32
        return (GetAsyncKeyState(VK_F1) & 0x8000) != 0;
#else
        return false;
#endif
    }

    // F3 (test, SC3_2D_DUMP): the next kind of 3D part hidden (sc3_meshes.cpp), to find which one a glitch is.
    bool hideKeyDown()
    {
#ifdef _WIN32
        return (GetAsyncKeyState(VK_F3) & 0x8000) != 0;
#else
        return false;
#endif
    }
}
