// A gallery picture read from the game's memory (sc3_2d.cpp livePage), on its own: a test includes it alone.
#pragma once

#include <cstdint>
#include <utility>
#include <vector>

namespace sc3::live
{
    using Pieces = std::vector<std::pair<uint32_t, uint32_t>>; // the upload's (address, bytes)

    template <typename Peek64>
    uint64_t pictureHash(const Pieces &pieces, Peek64 &&peek64)
    {
        uint64_t hash = 0xCBF29CE484222325ull;
        for (const auto &[at, bytes] : pieces)
            for (uint32_t o = 0; o + 8u <= bytes; o += 8u)
            {
                hash = (hash ^ peek64(at + o)) * 0x100000001B3ull;
                hash ^= hash >> 29;
            }
        return hash;
    }
}
