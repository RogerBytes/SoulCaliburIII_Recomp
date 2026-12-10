#!/usr/bin/env python3
"""Soulcalibur III (port): finds the font textures and puts their AnimeSharp version in texture_pack.

    python sc3_fonts.py <textures> <interface_hd> <texture_pack> <sheet.png>          # finds them, makes the sheet
    python sc3_fonts.py <textures> <interface_hd> <texture_pack> <sheet.png> copy     # then copies them

A font: a good part of the picture transparent, everything visible of one light colour (the game colours the letters
when it draws them), and dozens of separate shapes the size of a character. Only those textures are copied; the rest
of the pack is left as it is.
"""
import os
import shutil
import sys

import numpy as np
from PIL import Image

MIN_SIDE = 16
MIN_TRANSPARENT = 0.30   # share of the fully transparent pixels
MAX_SPREAD = 8.0         # standard deviation of the visible colours (out of 255)


def components(mask):
    """Number and sizes of the 8-connected blobs of a boolean mask (two passes, union-find)."""
    h, w = mask.shape
    labels = np.zeros((h, w), np.int32)
    parent = [0]

    def find(a):
        while parent[a] != a:
            parent[a] = parent[parent[a]]
            a = parent[a]
        return a

    nxt = 1
    for y in range(h):
        row = mask[y]
        if not row.any():
            continue
        for x in np.flatnonzero(row):
            near = []
            if x > 0 and labels[y, x - 1]:
                near.append(labels[y, x - 1])
            if y > 0:
                for dx in (-1, 0, 1):
                    if 0 <= x + dx < w and labels[y - 1, x + dx]:
                        near.append(labels[y - 1, x + dx])
            if not near:
                parent.append(nxt)
                labels[y, x] = nxt
                nxt += 1
            else:
                roots = sorted({find(n) for n in near})
                labels[y, x] = roots[0]
                for r in roots[1:]:
                    parent[r] = roots[0]
    roots = np.array([find(i) for i in range(nxt)], np.int32)
    sizes = np.bincount(roots[labels[mask]])
    sizes = sizes[sizes > 0]
    return len(sizes), sizes


def is_font(path):
    rgba = np.asarray(Image.open(path).convert('RGBA')).astype(np.float32)
    h, w = rgba.shape[:2]
    if min(h, w) < 64:
        return False
    alpha = rgba[..., 3]
    if (alpha == 0).mean() < MIN_TRANSPARENT:
        return False
    visible = rgba[..., :3][alpha > 16]
    if len(visible) < 64 or float(visible.std(axis=0).max()) > MAX_SPREAD:
        return False
    # Letters: many separate shapes, the size of a character (neither specks nor large silhouettes), light.
    if float(visible.max(axis=1).mean()) < 100:
        return False
    count, sizes = components(alpha > 16)
    if count < 40:
        return False
    median = float(np.median(sizes))
    return 12 <= median <= 0.01 * h * w


def thumbnail(path, size=128):
    img = np.asarray(Image.open(path).convert('RGBA')).astype(np.float32)
    img[..., 3] = np.clip(img[..., 3] * 2, 0, 255)          # the PS2's opacity (128 = opaque) for showing
    im = Image.fromarray(img.astype(np.uint8), 'RGBA')
    im.thumbnail((size, size))
    tile = Image.new('RGBA', (size, size), (60, 60, 90, 255))
    tile.alpha_composite(im, ((size - im.width) // 2, (size - im.height) // 2))
    return tile.convert('RGB')


def main():
    if len(sys.argv) not in (5, 6) or (len(sys.argv) == 6 and sys.argv[5] not in ('copy', 'copier')):
        print(__doc__)
        sys.exit(1)
    src, hd, pack, sheet = sys.argv[1:5]
    fonts = []
    for sub in ('', '2d'):
        folder = os.path.join(src, sub)
        for name in sorted(os.listdir(folder)):
            if len(name) == 20 and name.endswith('.png') and os.path.exists(os.path.join(hd, name)):
                if is_font(os.path.join(folder, name)):
                    fonts.append((os.path.join(folder, name), name))
    print(f'{len(fonts)} font textures found')
    if not fonts:
        return
    cols = 12
    rows = (len(fonts) + cols - 1) // cols
    board = Image.new('RGB', (cols * 130, rows * 130), (20, 20, 20))
    for i, (path, _) in enumerate(fonts):
        board.paste(thumbnail(path), ((i % cols) * 130 + 1, (i // cols) * 130 + 1))
    board.save(sheet)
    print(f'sheet: {sheet}')
    with open(os.path.splitext(sheet)[0] + '.txt', 'w') as out:
        out.write('\n'.join(n for _, n in fonts) + '\n')
    if len(sys.argv) == 6:
        for _, name in fonts:
            shutil.copy2(os.path.join(hd, name), os.path.join(pack, name))
        print(f'{len(fonts)} textures copied into {pack}')


if __name__ == '__main__':
    main()
