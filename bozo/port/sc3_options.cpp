// The picture's options the player sets: the PS2's anti-flicker filter on the display copy and the stage materials' mip
// levels, both on as the console draws them.
#include "sc3_port.h"

#include <cstdlib>

namespace sc3::options
{
    bool deflicker()
    {
        static const bool on = []
        {
            const char *setting = std::getenv("SC3_NO_DEFLICKER");
            return !(setting && *setting != '\0' && *setting != '0');
        }();
        return on;
    }

    bool mipmaps()
    {
        static const bool on = []
        {
            const char *setting = std::getenv("SC3_MIPMAPS");
            return !(setting && *setting == '0');
        }();
        return on;
    }
}
