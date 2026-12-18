#include "../bozo/port/sc3_live_picture.h"
#include <cassert>
#include <cstring>
#include <vector>

int main()
{
    // Two 512 x 512 CT32 pictures on the same cream paper: every row's first pixels alike, the drawings apart (#134).
    const uint32_t row = 512u * 4u, bytes = row * 512u;
    std::vector<uint8_t> memory(bytes * 2u, 0xE8u);
    for (uint32_t y = 100u; y < 400u; ++y)
        std::memset(&memory[bytes + y * row + 1024u], 0x20u, 256u);
    const auto peek = [&](uint32_t address) {
        uint64_t value;
        std::memcpy(&value, &memory[address], sizeof value);
        return value;
    };
    const sc3::live::Pieces first{{0u, bytes}}, second{{bytes, bytes}};
    assert(sc3::live::pictureHash(first, peek) != sc3::live::pictureHash(second, peek));

    // The same picture in two pieces (an upload split by the DMA chain): the same texels, the same hash.
    const sc3::live::Pieces halves{{0u, bytes / 2u}, {bytes / 2u, bytes / 2u}};
    assert(sc3::live::pictureHash(halves, peek) == sc3::live::pictureHash(first, peek));

    // One texel changed anywhere: decoded again.
    const uint64_t before = sc3::live::pictureHash(second, peek);
    memory[bytes + 300u * row + 2000u] ^= 1u;
    assert(sc3::live::pictureHash(second, peek) != before);
    return 0;
}
