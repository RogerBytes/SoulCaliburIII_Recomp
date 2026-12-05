// The picture's options the player sets: the PS2's anti-flicker filter on the display copy and the stage materials' mip
// levels, both on as the console draws them. Read on the game's thread, set from the settings window's.
#include "sc3_port.h"

#include <atomic>
#include <cstdlib>

namespace sc3::options
{
    namespace
    {
        std::atomic<bool> g_deflicker = []
        {
            const char *setting = std::getenv("SC3_NO_DEFLICKER");
            return !(setting && *setting != '\0' && *setting != '0');
        }();
        std::atomic<bool> g_mipmaps = []
        {
            const char *setting = std::getenv("SC3_MIPMAPS");
            return !(setting && *setting == '0');
        }();
    }

    bool deflicker() { return g_deflicker.load(std::memory_order_relaxed); }
    void setDeflicker(bool on) { g_deflicker.store(on, std::memory_order_relaxed); }
    bool mipmaps() { return g_mipmaps.load(std::memory_order_relaxed); }
    void setMipmaps(bool on) { g_mipmaps.store(on, std::memory_order_relaxed); }
}
