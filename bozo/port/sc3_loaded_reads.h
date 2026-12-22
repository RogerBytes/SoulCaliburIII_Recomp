// Where the game holds what it read from ROOT.OLK (sc3_textures.cpp), on its own: a test includes it alone.
#pragma once

#include <cstdint>
#include <iterator>
#include <map>

namespace sc3::textures
{
    struct Read
    {
        uint32_t end = 0;
        uint64_t olk = 0;
    };

    using Reads = std::map<uint32_t, Read>; // by the read's first address

    inline void noteRead(Reads &reads, uint32_t buffer, uint32_t end, uint64_t olk)
    {
        auto it = reads.lower_bound(buffer);
        if (it != reads.begin() && std::prev(it)->second.end > buffer)
            --it;
        while (it != reads.end() && it->first < end)
            it = reads.erase(it);
        reads[buffer] = Read{end, olk};
    }
}
