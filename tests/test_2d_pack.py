"""scripts/sc3_2d_pack.py's page textures on a small texture file: two CALL lists upload to the same TBP, the CALL table
gives each its page (Custom Character Creation's male and female face portraits)."""
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
import sc3_2d_pack as pack
from sc3_mesh_pack import register_blocks
from sc3_texture_pack import PSM_CT32, PSM_T8, addr32

TBP, CBP = 0x100, 0x200
SIDE = 8
RED, BLUE = 0x800000FF, 0x80FF0000
TEX0 = TBP | 1 << 14 | PSM_T8 << 20 | 3 << 26 | 3 << 30 | CBP << 37


def qword(lo, hi=0):
    return struct.pack('<QQ', lo, hi)


def tag(qwc, tid, address=0):
    return qword(qwc | tid << 28 | address << 32)


def transfer(dbp, psm, w, h, data, last):
    """A CNT of BITBLTBUF..TRXDIR and an IMAGE tag, then the data in a CNT (a RET when last)."""
    return (tag(6, 1) + qword(4 | 1 << 60, 0xE) + qword(dbp << 32 | 1 << 48 | psm << 56, 0x50) + qword(0, 0x51)
            + qword(w | h << 32, 0x52) + qword(0, 0x53) + qword(len(data) // 16 | 1 << 15 | 2 << 58)
            + tag(len(data) // 16, 6 if last else 1) + data)


def upload(colour):
    """An upload unit: the page's T8 texels (all index 0), then its CLUT (entry 0 the colour)."""
    clut = struct.pack('<256I', colour, *[0] * 255)
    return (transfer(TBP, PSM_T8, SIDE, SIDE, bytes(SIDE * SIDE), False)
            + transfer(CBP, PSM_CT32, 16, 16, clut, True))


def texture_file(counts):
    """A texture file whose CALL table entry i owns counts[i] pages: list 1 uploads red, list 2 blue, both at TBP."""
    units = {0x200: upload(RED), 0xA00: upload(BLUE)}
    pages = [0x100, 0x140]
    d = bytearray(0x1200)
    struct.pack_into('<IBBBBII', d, 0, pack.MODEL_MAGIC, 2, len(pages), 0, 0, 0x60, 0x90)
    d[0x20:0x40] = tag(0, 5, 0x200) + tag(0, 6)
    d[0x40:0x60] = tag(0, 5, 0xA00) + tag(0, 6)
    for i, (at, count) in enumerate(zip((0x20, 0x40), counts)):
        struct.pack_into('<IIHH', d, 0x60 + 20 * i, at, 0, count, TBP)
    for i, block in enumerate(pages):
        struct.pack_into('<I', d, 0x90 + 4 * i, block | 3)
        d[block:block + 32] = qword(1 | 1 << 15 | 1 << 60, 0xE | SIDE << 32 | SIDE << 48) + qword(TEX0, 0x06)
    for at, unit in units.items():
        d[at:at + len(unit)] = unit
    return bytes(d)


def first_texel(texture):
    texels, palette = texture[3:5]
    return palette[texels[0]] & 0xFFFFFF


class PageTextures(unittest.TestCase):
    def textures(self, counts):
        d = texture_file(counts)
        return pack.page_textures(d, register_blocks(d))

    def test_split_gallery_transfer(self):
        for counts in ((5, 3), (3, 3, 2)):
            with self.subTest(counts=counts):
                pixels = struct.pack('<32I', *range(32))
                stream = transfer(TBP, PSM_CT32, 8, 4, pixels, True)[16:96]
                offsets = list(range(0, 80, 16))
                start = 0
                expected = []
                for i, count in enumerate(counts):
                    stream += qword(count | 2 << 58) + pixels[start:start + count * 16]
                    start += count * 16
                    base = 0x400 * (i + 1)
                    offsets.extend([0] + list(range(base, base + count * 16, 16)))
                    expected.extend(range(base, base + count * 16, 4))
                gs = pack.GsMemory()
                self.assertEqual(pack.play_gif(gs, stream, offsets), 1)
                for i in range(32):
                    address = addr32(TBP, 1, i % 8, i // 8)
                    self.assertEqual(struct.unpack_from('<I', gs.mem, address)[0], i)
                    self.assertEqual(gs.src[address >> 2], expected[i])

    def test_each_page_has_its_lists_texels(self):
        pages = self.textures((1, 1))
        self.assertEqual(first_texel(pages[0x100]), RED & 0xFFFFFF)
        self.assertEqual(first_texel(pages[0x140]), BLUE & 0xFFFFFF)

    def test_a_table_that_does_not_split_the_pages_keeps_the_last_upload(self):
        pages = self.textures((2, 1))
        self.assertEqual(first_texel(pages[0x100]), BLUE & 0xFFFFFF)
        self.assertEqual(first_texel(pages[0x140]), BLUE & 0xFFFFFF)


if __name__ == '__main__':
    unittest.main()
