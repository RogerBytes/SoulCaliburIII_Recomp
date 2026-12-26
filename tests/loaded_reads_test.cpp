#include "../bozo/port/sc3_loaded_reads.h"
#include <cassert>
#include <initializer_list>
#include <tuple>

using sc3::textures::noteRead;
using sc3::textures::Reads;

static bool holds(const Reads &reads, std::initializer_list<std::tuple<uint32_t, uint32_t, uint64_t>> expected)
{
    if (reads.size() != expected.size())
        return false;
    auto it = reads.begin();
    for (const auto &[from, end, olk] : expected)
    {
        if (it->first != from || it->second.end != end || it->second.olk != olk)
            return false;
        ++it;
    }
    return true;
}

int main()
{
    // Zasalamel's second costume (#146): two pieces, then another file over the end of the second.
    Reads reads;
    noteRead(reads, 0xDBF000, 0xEBF000, 0x35BBD800);
    noteRead(reads, 0xEBF000, 0xF2D000, 0x35CBD800);
    noteRead(reads, 0xF2A100, 0xFCD900, 0x37FBB800);
    assert(holds(reads, {{0xDBF000, 0xEBF000, 0x35BBD800}, {0xEBF000, 0xF2A100, 0x35CBD800}, {0xF2A100, 0xFCD900, 0x37FBB800}}));

    // Inside one read: what is before and after it stays, the part after at its own place in the archive.
    reads.clear();
    noteRead(reads, 0x1000, 0x5000, 0x10000);
    noteRead(reads, 0x2000, 0x3000, 0x90000);
    assert(holds(reads, {{0x1000, 0x2000, 0x10000}, {0x2000, 0x3000, 0x90000}, {0x3000, 0x5000, 0x12000}}));

    // Over the end of one, all of the next and the start of a third.
    noteRead(reads, 0x1800, 0x3800, 0xA0000);
    assert(holds(reads, {{0x1000, 0x1800, 0x10000}, {0x1800, 0x3800, 0xA0000}, {0x3800, 0x5000, 0x12800}}));

    // The same place again, exactly; and neighbours that only touch.
    noteRead(reads, 0x1800, 0x3800, 0xB0000);
    noteRead(reads, 0x5000, 0x6000, 0xC0000);
    noteRead(reads, 0x0800, 0x1000, 0xD0000);
    assert(holds(reads, {{0x0800, 0x1000, 0xD0000}, {0x1000, 0x1800, 0x10000}, {0x1800, 0x3800, 0xB0000},
                         {0x3800, 0x5000, 0x12800}, {0x5000, 0x6000, 0xC0000}}));
}
