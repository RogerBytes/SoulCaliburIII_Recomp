"""scripts/sc3_mesh_pack.py's chain parts: a list's REFs are relative to the model it sits in, found by its header,
whose second byte differs from model to model (Soul Calibur in Tales of Souls' cutscenes: 09 0b 1c 0b)."""
import struct
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
import sc3_mesh_pack as pack

MODEL = 0x400
BLOCK = 0x100


def vu_block(qwc):
    return struct.pack('<II', pack.STCYCL_11, 0x6C008000 | (qwc - 1) << 16) + bytes(16 * qwc - 8)


def chain_list(address, qwc):
    ref = struct.pack('<II', pack.TAG_REF << 28 | qwc, address) + bytes(8)
    cnt = struct.pack('<I', pack.TAG_CNT << 28) + bytes(12)
    return ref + cnt + struct.pack('<I', pack.TAG_RET << 28) + bytes(12)


def leaf(second):
    d = bytearray(0x800)
    d[0:4] = bytes((0x09, 0x0E, 0x1C, 0x0B))
    d[MODEL:MODEL + 4] = bytes((0x09, second, 0x1C, 0x0B))
    d[MODEL + BLOCK:MODEL + BLOCK + 0x40] = vu_block(4)
    lst = chain_list(BLOCK, 4)
    d[MODEL + 0x200:MODEL + 0x200 + len(lst)] = lst
    return bytes(d)


class ModelStarts(unittest.TestCase):
    def test_any_second_byte_starts_a_model(self):
        for second in (0x08, 0x0A, 0x0B, 0x0E, 0x0F):
            with self.subTest(second=hex(second)):
                self.assertIn(MODEL, pack.model_starts(leaf(second)))

    def test_chain_list_relative_to_its_model(self):
        self.assertEqual(pack.chain_parts(leaf(0x0B)), [(MODEL + 0x200, [(MODEL + BLOCK, 4)])])

    def test_other_words_are_not_models(self):
        d = bytearray(0x40)
        d[0x10:0x14] = bytes((0x09, 0x0B, 0x1D, 0x0B))
        d[0x20:0x24] = bytes((0x08, 0x0B, 0x1C, 0x0B))
        self.assertEqual(pack.model_starts(bytes(d)), [0])


def material():
    ad = [(0x14, 0), (0x06, 0x2007A486A930BD28), (0x08, 0), (0x42, 0x44), (0x47, 0x5002D)]
    tag = struct.pack('<QQ', 1 << 60 | 0x8000 | len(ad), 0x004000800001020E)
    return tag + b''.join(struct.pack('<QQ', value, reg) for reg, value in ad)


class StrandOnlyModels(unittest.TestCase):
    def convert(self, magic, blocks=True):
        d = bytearray(0x200)
        d[0:4] = magic
        if blocks:
            d[0x100:0x100 + len(material())] = material()
        with tempfile.TemporaryDirectory() as folder:
            olk = Path(folder) / 'ROOT.OLK'
            olk.write_bytes(bytes(16) + d)
            return pack.convert_leaf((str(olk), '/5/290', 16, len(d)))[3:], bytes(d)

    def test_character_keeps_its_materials(self):
        encoded, d = self.convert(bytes((0x09, 0x0B, 0x1C, 0x0B)))
        expected = pack.mesh.MeshFile('/5/290', d)
        expected.add_register_block(0x100, pack.register_blocks(d)[0][1])
        self.assertEqual(encoded, (expected.encode(), True))

    def test_other_files_without_parts_stay_out(self):
        self.assertEqual(self.convert(struct.pack('<I', pack.MODEL_MAGIC))[0], (None, False))
        self.assertEqual(self.convert(bytes((0x09, 0x0B, 0x1C, 0x0B)), blocks=False)[0], (None, False))


if __name__ == '__main__':
    unittest.main()
