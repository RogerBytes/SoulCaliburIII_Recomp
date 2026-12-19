#include "sc3_dds.h"

#include "bozo/render/texture_upscale.h"

#define BCDEC_IMPLEMENTATION
#define BCDECDEF static inline
#include "third_party/bcdec.h"

#include <algorithm>
#include <bit>
#include <fstream>

namespace sc3
{
    bool readDds(const std::string &path, uint32_t &width, uint32_t &height, std::vector<std::vector<uint8_t>> &blocks,
                 std::vector<uint32_t> &rgba, std::vector<std::vector<uint32_t>> &levels, std::string &why, bool keepCompressed)
    {
        std::ifstream in(path, std::ios::binary);
        uint32_t header[37] = {};
        why = "invalid DDS header";
        if (!in.read(reinterpret_cast<char *>(header), 128) || header[0] != 0x20534444 || header[1] != 124 ||
            header[19] != 32 || !(header[20] & 4) || (header[28] & 0x20fe00))
            return false;
        uint32_t format = 0;
        switch (header[21])
        {
        case 0x31545844: format = 71; break;
        case 0x33545844: format = 74; break;
        case 0x35545844: format = 77; break;
        case 0x30315844:
            if (!in.read(reinterpret_cast<char *>(header + 32), 20) || header[33] != 3 || (header[34] & 4) || header[35] != 1)
                return false;
            format = header[32];
            break;
        }
        void (*decode)(const void *, void *, int);
        switch (format)
        {
        case 71: case 72: decode = bcdec_bc1; break;
        case 74: case 75: decode = bcdec_bc2; break;
        case 77: case 78: decode = bcdec_bc3; break;
        case 98: case 99: decode = bcdec_bc7; break;
        default:
            why = "expected a BC1, BC2, BC3 or BC7 texture";
            return false;
        }
        width = header[4];
        height = header[3];
        const uint32_t count = std::max(1u, header[7]), chain = std::bit_width(std::max(width, height));
        if (!width || !height || std::max(width, height) > bozo::render::kUpscaleMaxSide || count > chain)
        {
            why = "invalid DDS dimensions or mip count";
            return false;
        }
        const bool compressed = keepCompressed && decode == bcdec_bc7 && count == chain;
        const unsigned bytes = decode == bcdec_bc1 ? 8 : 16;
        why = "truncated DDS";
        for (unsigned n = 0; n < count; ++n)
        {
            const unsigned w = std::max(1u, width >> n), h = std::max(1u, height >> n);
            const size_t size = ((w + 3) / 4) * ((h + 3) / 4) * bytes;
            std::vector<uint8_t> data(size);
            if (!in.read(reinterpret_cast<char *>(data.data()), size))
                return false;
            if (compressed)
            {
                blocks.push_back(std::move(data));
                continue;
            }
            auto &pixels = n ? levels.emplace_back() : rgba;
            pixels.resize(size_t(w) * h);
            const auto *block = data.data();
            for (unsigned y = 0; y < h; y += 4)
                for (unsigned x = 0; x < w; x += 4, block += bytes)
                {
                    alignas(8) uint32_t tile[16];
                    decode(block, tile, 16);
                    for (unsigned row = 0; row < std::min(h - y, 4u); ++row)
                        std::copy_n(tile + row * 4, std::min(w - x, 4u), pixels.data() + (y + row) * w + x);
                }
        }
        why.clear();
        return true;
    }
}
