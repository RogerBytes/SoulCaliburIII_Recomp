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

    // A read over part of an earlier one leaves the rest of it where it was: the game loads a file over the unused end of
    // the one before (Zasalamel's second costume, whose palettes sit in the same 1 MB piece as that end).
    inline void noteRead(Reads &reads, uint32_t buffer, uint32_t end, uint64_t olk)
    {
        auto it = reads.lower_bound(buffer);
        if (it != reads.begin() && std::prev(it)->second.end > buffer)
            --it;
        while (it != reads.end() && it->first < end)
        {
            const uint32_t from = it->first;
            const Read old = it->second;
            it = reads.erase(it);
            if (from < buffer)
                reads[from] = Read{buffer, old.olk};
            if (old.end > end)
                reads[end] = Read{old.end, old.olk + (end - from)};
        }
        reads[buffer] = Read{end, olk};
    }
}
