#pragma once

#include "sc3_asset_range.h"
#include "sc3_draw_data.h"
#include "sc3_live_picture.h"

#include <algorithm>

namespace sc3::memory
{
    class PictureSource : private DrawData<const uint8_t>
    {
        // The A+D writes after a BITBLTBUF: TRXPOS at the page's origin and TRXREG of the page's size.
        bool wholePage(uint32_t q, uint32_t size, uint32_t w, uint32_t h) const
        {
            bool sized = false;
            for (uint32_t r = q; r < q + 48u && r + 16 <= size; r += 16u)
            {
                const uint64_t value = field<uint64_t>(r), reg = field<uint64_t>(r + 8u);
                if (reg == 0x51u && (value & 0x07FF07FF00000000ull) != 0u)
                    return false;
                if (reg == 0x52u)
                {
                    if ((value & 0xFFFu) != w || ((value >> 32) & 0xFFFu) != h)
                        return false;
                    sized = true;
                }
                if (reg != 0x51u && reg != 0x52u && reg != 0x53u)
                    break;
            }
            return sized;
        }

    public:
        PictureSource(const uint8_t *ram, uint32_t address) : DrawData(ram, address) {}

        static uint32_t byteCount(uint32_t w, uint32_t h)
        {
            return w && h <= kRamBytes / 4 / w ? w * h * 4 : 0;
        }

        live::Pieces upload(uint32_t size, uint32_t tbp, uint32_t w, uint32_t h) const
        {
            live::Pieces pieces;
            const uint32_t want = byteCount(w, h);
            if (!want || !AssetRange::fits(base, size))
                return {};
            uint32_t got = 0;
            bool found = false;
            for (uint32_t q = 0; q + 16u <= size && got < want; q += 16u)
            {
                const uint64_t lo = field<uint64_t>(q), hi = field<uint64_t>(q + 8u);
                if (!found)
                {
                    found = (hi & 0xFFu) == 0x50u && ((lo >> 32) & 0x3FFFu) == tbp && ((lo >> 56) & 0x3Fu) == 0u && wholePage(q + 16u, size, w, h);
                    continue;
                }
                if (((lo >> 58) & 3u) != 2u || (lo & 0x7FFFu) == 0u)
                    continue;
                const uint32_t n = static_cast<uint32_t>(lo & 0x7FFFu) * 16u;
                if (size - q < 32)
                    return {};
                const uint64_t next = field<uint64_t>(q + 16u);
                if (((next >> 28) & 7u) == 3u && (next & 0xFFFFu) * 16u == n)
                {
                    const auto pixels = assetOffset(static_cast<uint32_t>(next >> 32));
                    if (!AssetRange::fits(pixels, n))
                        return {};
                    pieces.push_back({pixels, n});
                    q += 16u; // past the REF
                }
                else
                {
                    if (n > size - q - 16u)
                        return {};
                    pieces.push_back({base + q + 16u, n});
                    q += n;
                }
                got += n;
            }
            if (got < want)
                pieces.clear();
            return pieces;
        }

        std::vector<uint8_t> texels(const live::Pieces &pieces, uint32_t want) const
        {
            std::vector<uint8_t> texels;
            texels.reserve(want);
            for (const auto &[at, bytes] : pieces)
            {
                const auto pixels = assetOffset(at);
                if (bytes > kRamBytes - pixels)
                    return {};
                const uint32_t start = static_cast<uint32_t>(texels.size());
                const uint32_t count = std::min(bytes, want - start);
                texels.resize(start + count);
                read(ram, pixels, texels.data() + start, count);
                if (texels.size() >= want)
                    break;
            }
            return texels;
        }

        uint64_t hash(const live::Pieces &pieces) const
        {
            return live::pictureHash(pieces, [this](uint32_t at) { return load<uint64_t>(ram, fieldOffset<8>(at)); });
        }
    };
}
