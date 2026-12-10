#!/usr/bin/env python3
"""Soulcalibur III (port): converts the HD textures of the texture_pack folder to BC7 DDS, beside the PNGs.

    python sc3_dds.py <texture_pack folder> [number of processes]

- For each <id>.png, writes <id>.dds: BC7 with all its mipmap levels down to 1x1 (the port sends them as they are to
  the graphics card, without decoding, and cannot compute them for a compressed texture).
- The port takes the .dds when there is one, else the .png. The PNGs are not touched.
- Levels: each level is half the one before, each pixel the mean of four (the same as the port computes).
- Transparency: kept as it is (the PS2's scale, 128 = opaque, as in the PNGs).
- Goes on where it stopped: a .dds newer than its .png is not made again.
- Needs numpy, pillow and etcpak (pip install etcpak in the upscale's environment).
"""
import os
import struct
import sys
import time
from multiprocessing import Pool

import numpy as np
from PIL import Image

import etcpak

DXGI_BC7_UNORM = 98


def halve(img):
    """Half of each side, each pixel the mean of four (+2, rounded as the port does)."""
    h, w = img.shape[:2]
    nh, nw = max(1, h // 2), max(1, w // 2)
    ys0 = np.minimum(np.arange(nh) * 2, h - 1)
    ys1 = np.minimum(np.arange(nh) * 2 + 1, h - 1)
    xs0 = np.minimum(np.arange(nw) * 2, w - 1)
    xs1 = np.minimum(np.arange(nw) * 2 + 1, w - 1)
    a = img.astype(np.uint32)
    s = a[ys0][:, xs0] + a[ys0][:, xs1] + a[ys1][:, xs0] + a[ys1][:, xs1] + 2
    return (s // 4).astype(np.uint8)


def bc7(img, params):
    """A level's BC7 blocks (padded to a multiple of 4 by repeating the edge)."""
    h, w = img.shape[:2]
    ph, pw = (-h) % 4, (-w) % 4
    if ph or pw:
        img = np.pad(img, ((0, ph), (0, pw), (0, 0)), mode='edge')
    return etcpak.compress_bc7(np.ascontiguousarray(img).tobytes(), img.shape[1], img.shape[0], params)


def header(width, height, levels, linear_size):
    flags = 0x1 | 0x2 | 0x4 | 0x1000 | 0x20000 | 0x80000  # CAPS HEIGHT WIDTH PIXELFORMAT MIPMAPCOUNT LINEARSIZE
    caps = 0x1000 | 0x400000 | 0x8                         # TEXTURE MIPMAP COMPLEX
    pixel_format = struct.pack('<II4sIIIII', 32, 0x4, b'DX10', 0, 0, 0, 0, 0)
    dds = struct.pack('<4sIIIIIII', b'DDS ', 124, flags, height, width, linear_size, 0, levels)
    dds += b'\0' * 44 + pixel_format + struct.pack('<IIIII', caps, 0, 0, 0, 0)
    dds += struct.pack('<IIIII', DXGI_BC7_UNORM, 3, 0, 1, 0)  # BC7_UNORM, 2D, one picture
    return dds


def convert(job):
    src, dst = job
    try:
        img = np.asarray(Image.open(src).convert('RGBA'))
        h, w = img.shape[:2]
        params = etcpak.BC7CompressBlockParams()
        levels = [bc7(img, params)]
        while img.shape[0] > 1 or img.shape[1] > 1:
            img = halve(img)
            levels.append(bc7(img, params))
        tmp = dst + '.tmp'
        with open(tmp, 'wb') as out:
            out.write(header(w, h, len(levels), len(levels[0])))
            for level in levels:
                out.write(level)
        os.replace(tmp, dst)
        return None
    except Exception as e:  # noqa: BLE001
        return f'{os.path.basename(src)}: {e}'


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    folder = sys.argv[1]
    procs = int(sys.argv[2]) if len(sys.argv) > 2 else os.cpu_count() or 1
    jobs = []
    for name in sorted(os.listdir(folder)):
        stem, ext = os.path.splitext(name)
        if ext.lower() != '.png' or len(stem) != 16:
            continue
        src, dst = os.path.join(folder, name), os.path.join(folder, stem + '.dds')
        if os.path.exists(dst) and os.path.getmtime(dst) >= os.path.getmtime(src):
            continue
        jobs.append((src, dst))
    print(f'{len(jobs)} textures to convert with {procs} processes', flush=True)
    start, errors = time.time(), []
    with Pool(procs) as pool:
        for n, err in enumerate(pool.imap_unordered(convert, jobs, chunksize=4), 1):
            if err:
                errors.append(err)
                print('ERROR', err, flush=True)
            if n % 200 == 0 or n == len(jobs):
                spent = time.time() - start
                left = spent / n * (len(jobs) - n)
                print(f'{n}/{len(jobs)}  {spent / 60:.1f} min, {left / 60:.1f} min left', flush=True)
    print(f'done: {len(jobs) - len(errors)} made, {len(errors)} errors, {(time.time() - start) / 60:.1f} min', flush=True)


if __name__ == '__main__':
    main()
