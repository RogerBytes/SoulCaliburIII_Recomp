#!/usr/bin/env python3
"""Soulcalibur III (port): a light HD pack, quicker to download.

    python3 sc3_light_pack.py <texture_pack> <textures (the export)> <light pack folder>

Each DDS of the pack keeps all its sizes (4x, then half, ... down to 1x1). The light pack is the same without the
largest size of the textures upscaled 4x: they are 2x there (half as sharp, four times lighter; the port takes 1x,
2x, 4x and 8x with the whole chain down to 1x1). The textures that are not 4x their original (the very large ones,
2x; the ones retouched by hand at another size) are copied as they are, as are those whose original is not found
in the export.

- The full pack is not touched: the light one is written in another folder.
- Each texture's original size is read in the export (textures, textures/2d, textures/3d: <identity>.png).
- Keeps nothing from a previous run: running it again copies everything again (a few minutes).
"""
import os
import shutil
import struct
import sys


def png_size(path):
    with open(path, 'rb') as f:
        head = f.read(24)
    if len(head) < 24 or head[:8] != b'\x89PNG\r\n\x1a\n':
        return None
    return struct.unpack('>II', head[16:24])


def chain(width, height):
    n, side = 1, max(width, height)
    while side > 1:
        side >>= 1
        n += 1
    return n


def level_bytes(width, height, n):
    w, h = max(1, width >> n), max(1, height >> n)
    return ((w + 3) // 4) * ((h + 3) // 4) * 16


def halve_dds(src, dst):
    """The DDS without its level 0 (the largest size); False if it is not a whole BC7 chain."""
    with open(src, 'rb') as f:
        data = f.read()
    if len(data) < 148 or data[:4] != b'DDS ' or data[84:88] != b'DX10' or struct.unpack_from('<I', data, 128)[0] not in (98, 99):
        return False
    height, width = struct.unpack_from('<II', data, 12)
    count = max(1, struct.unpack_from('<I', data, 28)[0])
    if count != chain(width, height) or count < 2:
        return False
    first = level_bytes(width, height, 0)
    total = sum(level_bytes(width, height, n) for n in range(count))
    if len(data) < 148 + total:
        return False
    nw, nh = max(1, width >> 1), max(1, height >> 1)
    head = bytearray(data[:148])
    struct.pack_into('<II', head, 12, nh, nw)                       # height, width
    struct.pack_into('<I', head, 20, level_bytes(nw, nh, 0))        # the first level's size
    struct.pack_into('<I', head, 28, count - 1)                     # levels
    tmp = dst + '.tmp'
    with open(tmp, 'wb') as out:
        out.write(head)
        out.write(data[148 + first:148 + total])
    os.replace(tmp, dst)
    return True


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    pack, export, out = sys.argv[1:4]
    os.makedirs(out, exist_ok=True)
    originals = {}
    for sub in ('', '2d', '3d'):
        folder = os.path.join(export, sub)
        if os.path.isdir(folder):
            for name in os.listdir(folder):
                if len(name) == 20 and name.endswith('.png'):
                    originals.setdefault(name[:16], os.path.join(folder, name))
    names = sorted(n for n in os.listdir(pack) if n.lower().endswith('.dds') and len(n) == 20)
    halved = copied = 0
    before = after = 0
    for i, name in enumerate(names, 1):
        src, dst = os.path.join(pack, name), os.path.join(out, name)
        before += os.path.getsize(src)
        done = False
        original = originals.get(name[:16])
        size = png_size(original) if original else None
        if size:
            with open(src, 'rb') as f:
                f.seek(12)
                height, width = struct.unpack('<II', f.read(8))
            ow, oh = size
            if width == ow * 4 and height == oh * 4:
                done = halve_dds(src, dst)
        if done:
            halved += 1
        else:
            shutil.copy2(src, dst)
            copied += 1
        after += os.path.getsize(dst)
        if i % 2000 == 0:
            print(f'{i}/{len(names)}', flush=True)
    print(f'done: {halved} textures made 2x, {copied} copied as they are; '
          f'{before / 1e9:.1f} GB -> {after / 1e9:.1f} GB, in {out}')


if __name__ == '__main__':
    main()
