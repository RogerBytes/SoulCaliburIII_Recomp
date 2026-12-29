#include "sc3_load_request.h"

#include <cassert>

int main()
{
    using namespace sc3;
    using namespace sc3::loads;
    constexpr uint32_t last = kRamBytes - sectorBytes;
    const DiscRead exact(40, 1, last | 0x80000000u);
    assert(exact.fits() && exact.bytes() == 2048 && exact.buffer == last);
    assert(DiscRead(0, kRamBytes / sectorBytes, 0).fits());
    assert(!DiscRead(0, 1, last + 1).fits());
    assert(!DiscRead(0, 0x200000, 0).fits());
    assert(!DiscRead(0, ~0u, 0).fits());
    if constexpr (kRamBytes > 0x2000000u)
    {
        const DiscRead upper(40, 1, 0xa2001000u);
        assert(upper.buffer == 0x2001000 && upper.fits());
        assert(ModelCopy(0x82001000, 0x82002000, 4096).from == 0x2002000);
    }

    OlkIndex index;
    index.request({2, 0, last});
    index.locate(exact);
    assert(!index.pending && !index.offset(exact));
    index.request({1, 1, last});
    index.locate(exact);
    assert(!index.offset(exact));
    index.request({1, 2 * sectorBytes, last | 0x80000000u});
    assert(index.destination == (last | 0x80000000u));
    index.locate({40, 1, last - sectorBytes});
    index.locate({40, 0, last});
    index.locate({40, 2, last});
    assert(!index.offset(exact));
    index.locate({1, 1, last});
    assert(!index.offset(exact));
    index.locate({40, 1, last});
    assert(index.firstSector == 38 && index.offset(exact) == 4096);
    index.request({1, 0, 0});
    assert(index.firstSector == 38 && index.position == 4096);
    assert(!index.offset({37, 1, 0}));
    assert(index.offset({38, 1, 0}) == 0);
    assert(!index.offset({38, 0, 0}));
    assert(!index.offset({38, 2, last}));
    assert(index.offset({~0u, 1, 0}) == (uint64_t{0xffffffff} - 38) * sectorBytes);

    const uint32_t end = kRamBytes - 4096;
    assert(ModelCopy(end, 0x80001000, 4096).tracked());
    assert(ModelCopy(0xa0001000, end, 4096).tracked());
    assert(!ModelCopy(0, 0, 4095).tracked());
    assert(!ModelCopy(end + 1, 0, 4096).tracked());
    assert(!ModelCopy(0, end + 1, 4096).tracked());
    assert(!ModelCopy(0, 0, ~0u).tracked());
}
