// The texture dump's file names (sc3_texture_dump.cpp): <identity>.png, the 16 hex digits of
// bozo::render::textureIdentity, and <identity>.png.tmp while it is written. A header of its own for the tests.
#pragma once

#include <cstdint>
#include <string>

namespace sc3::texture_dump::names
{
    // A written texture's name: true and its identity, for any other name false.
    inline bool finished(const std::string &name, uint64_t &identity)
    {
        if (name.size() != 20 || name.compare(16, 4, ".png") != 0)
            return false;
        uint64_t value = 0;
        for (size_t i = 0; i < 16; ++i)
        {
            const char c = name[i];
            const int digit = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
            if (digit < 0)
                return false;
            value = value << 4 | static_cast<uint64_t>(digit);
        }
        identity = value;
        return true;
    }

    // A write a quit cut short (removed at the next start).
    inline bool unfinished(const std::string &name)
    {
        uint64_t identity = 0;
        return name.size() == 24 && name.compare(20, 4, ".tmp") == 0 && finished(name.substr(0, 20), identity);
    }
}
