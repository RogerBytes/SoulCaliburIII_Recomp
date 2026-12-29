#pragma once

#include <cstdint>

#ifdef BOZO_EE_RAM_MB
#include "bozo/ram_size.h"
#endif

namespace sc3
{
#ifdef BOZO_EE_RAM_MB
    constexpr uint32_t kRamBytes = bozo::kRamSize;
#else
    constexpr uint32_t kRamBytes = 0x02000000u;
#endif
    constexpr uint32_t kRamMask = kRamBytes - 1u;

    namespace memory
    {
        constexpr uint32_t ramOffset(uint32_t address) { return address & kRamMask; }
    }
}
