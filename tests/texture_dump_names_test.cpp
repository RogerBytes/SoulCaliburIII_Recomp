#include "../bozo/port/sc3_texture_dump_names.h"
#include <cassert>

int main()
{
    using namespace sc3::texture_dump::names;
    uint64_t identity = 0;
    assert(finished("0123456789abcdef.png", identity) && identity == 0x0123456789abcdefull);
    assert(finished("FFFFFFFFFFFFFFFF.png", identity) && identity == ~0ull);
    // Not a dump's: another length, another extension, a letter that is not a hex digit, a sign strtoull took.
    assert(!finished("0123456789abcde.png", identity));
    assert(!finished("0123456789abcdef.jpg", identity));
    assert(!finished("0123456789abcdeg.png", identity));
    assert(!finished("-123456789abcdef.png", identity));
    assert(!finished("0123456789abcdef.png.tmp", identity));
    assert(unfinished("0123456789abcdef.png.tmp"));
    assert(!unfinished("0123456789abcdef.png"));
    assert(!unfinished("0123456789abcdeg.png.tmp"));
    assert(!unfinished("0123456789abcdef.bmp.tmp"));
    return 0;
}
