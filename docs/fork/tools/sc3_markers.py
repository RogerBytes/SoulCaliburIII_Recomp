#!/usr/bin/env python3
"""Soulcalibur III (port): redraws as true circles the round markers that the AI upscale made octagonal.

    python3 sc3_markers.py <texture_pack folder> <output folder>

- Reads each DDS concerned in the pack, clears the area, paints its markers in place, and writes the new DDS in the
  output folder (the pack is not touched: copy them in afterwards).
- Only the BC7 blocks that touch a marker are compressed again, at each mipmap level; the rest of the texture keeps
  its original bytes.
- Also writes a preview <id>_before_after.png (before on the left, after on the right, on a grey background).
- Transparency on the PS2's scale (128 = opaque), as in the rest of the pack.
- Needs numpy, pillow, scipy, etcpak and texture2ddecoder.
- The same drawing as the port's own (bozo/port/sc3_markers.cpp), which draws them with the modern fonts: this pack
  is only for the game without them.

The markers (found with F12's draw list on 10/12, see 07 - Dictionnaire des textures):
- fe3870246d82ebd8: the weapon select's points (an orange ball in a khaki ring), 64x64;
- f8ee1bc78d819edf: the two pearls of a fight's top frame (the round markers: purple = won, dark = not);
- 8cec30bd92fa7140: the big dot of the titles' font, the arenas' marker on the map.
"""
import os
import struct
import sys

import etcpak
import numpy as np
from scipy.ndimage import distance_transform_edt
import texture2ddecoder
from PIL import Image

SS = 4  # supersampling of the drawing (a sharp, smooth edge)

# Each marker: its middle (x, y) and outer radius in the pack's pixels; an outline (width, colour) or none; a ring
# (width, lit colour, dark colour) or None; a thin line (width, colour); the ball (low, high, glint colours); glass:
# the lens gem of a fight's pearls (a plain grey setting). `clear`: the boxes made transparent before painting (the
# upscale's halo).
MARKERS = {
    'fe3870246d82ebd8': dict(clear=[(0, 0, 64, 64)], markers=[
        dict(c=(32.0, 32.0), r=24.0, outline=(1.0, (0x08, 0x08, 0x0A)), ring=(4.5, (0xA6, 0x9C, 0x74), (0x76, 0x6E, 0x50)),
             line=(2.6, (0x2C, 0x22, 0x15)), ball=((0xD8, 0x6C, 0x2C), (0xF8, 0x9C, 0x4C), (0xFF, 0xE6, 0x98))),
    ]),
    'f8ee1bc78d819edf': dict(clear=[(1356, 0, 1508, 96)], markers=[
        dict(c=(1396.5, 40.5), r=29.5, outline=(1.5, (0x08, 0x08, 0x0A)), ring=(4.5, (0xC8, 0xD2, 0xD8), (0x48, 0x50, 0x58)),
             line=(0.0, (0x10, 0x0C, 0x16)), glass=True, ball=((0x24, 0x06, 0x8C), (0xA0, 0x78, 0xFF), (0xF4, 0xF0, 0xFF))),
        dict(c=(1466.5, 40.5), r=29.5, outline=(1.5, (0x08, 0x08, 0x0A)), ring=(4.5, (0xC8, 0xD2, 0xD8), (0x48, 0x50, 0x58)),
             line=(0.0, (0x10, 0x10, 0x12)), glass=True, ball=((0x10, 0x12, 0x16), (0x9C, 0xA4, 0xB0), (0xEC, 0xF0, 0xF4))),
    ]),
    '8cec30bd92fa7140': dict(clear=[(270, 1716, 344, 1792)], markers=[
        dict(c=(306.5, 1753.5), r=26.8, ring=None, line=(3.5, (0x30, 0x30, 0x30)),
             ball=((0xA8, 0xA8, 0xA8), (0xDC, 0xDC, 0xDC), (0xFF, 0xFF, 0xFF))),
    ]),
}


def clear(img, box):
    x0, y0, x1, y1 = box
    img[y0:y1, x0:x1] = 0


def paint(img, marker):
    """Paints a marker on img (H x W x 4, uint8, PS2 alpha); returns the box (x0, y0, x1, y1) it touched."""
    cx, cy = marker['c']
    r = marker['r']
    h, w = img.shape[:2]
    x0, y0 = max(0, int(np.floor(cx - r - 2))), max(0, int(np.floor(cy - r - 2)))
    x1, y1 = min(w, int(np.ceil(cx + r + 2))), min(h, int(np.ceil(cy + r + 2)))
    ys = (np.arange((y1 - y0) * SS) + 0.5) / SS + y0
    xs = (np.arange((x1 - x0) * SS) + 0.5) / SS + x0
    X, Y = np.meshgrid(xs, ys)
    dx, dy = X - cx, Y - cy
    d = np.sqrt(dx * dx + dy * dy)
    rgb = np.zeros(X.shape + (3,))
    edge = r
    shrink = 1.0
    if marker.get('outline'):
        # A thin black line all round; the rest shrunk on its middle to make room for it (same proportions).
        width, colour = marker['outline']
        zone = (d <= edge) & (d > edge - width)
        rgb[zone] = np.array(colour, float)
        shrink = (edge - width) / edge
        edge -= width
    if marker['ring']:
        width, lit, dark = marker['ring']
        width *= shrink
        zone = (d <= edge) & (d > edge - width)
        if marker.get('glass'):
            # The setting: a plain grey.
            col = np.broadcast_to(np.array((0xA0, 0xA8, 0xAE), float), X.shape + (3,))
        else:
            # Flat, only a little lighter high on the left; a light thread in the middle of a thick ring.
            t = np.clip(0.5 - (dx + dy) / (2.0 * edge), 0, 1)
            col = np.array(dark, float) * (1 - t)[..., None] + np.array(lit, float) * t[..., None]
            if width >= 3.5:
                u = np.abs(d - (edge - width * 0.45)) / (width * 0.22)
                col = col + (np.clip(1 - u, 0, 1) * 0.35 * t)[..., None] * (255 - col)
        rgb[zone] = col[zone]
        edge -= width
    width, colour = marker['line']
    zone = (d <= edge) & (d > edge - width)
    rgb[zone] = np.array(colour, float)
    edge -= width
    low, high, glint = (np.array(v, float) for v in marker['ball'])
    inside = d <= edge
    nx, ny = dx / edge, dy / edge
    if not marker.get('glass'):
        # From the bottom (dark) to the top (light), the edge a little darker; a soft, long glint above the middle.
        t = np.clip(0.5 - ny * 0.6, 0, 1)
        col = low * (1 - t)[..., None] + high * t[..., None]
        rr = np.sqrt(nx * nx + ny * ny)
        col *= (1 - 0.18 * np.clip((rr - 0.75) / 0.25, 0, 1))[..., None]
        ex, ey = (nx + 0.12) / 0.46, (ny + 0.46) / 0.30
        spot = np.clip(1 - np.sqrt(ex * ex + ey * ey), 0, 1) ** 1.2
        col = col * (1 - spot[..., None]) + glint * spot[..., None]
    else:
        # A glass gem that works as a lens, no black line: the lens makes the edge itself. A ring of light, smaller and
        # nearly centred, stronger low on the right; between it and the setting the glass is dark (the depth); inside,
        # a plain colour, a little black in the middle and a sharp glint high on the left.
        col = np.broadcast_to(low * 0.72 + high * 0.28, X.shape + (3,)).copy()
        d2 = np.sqrt((nx + 0.05) ** 2 + (ny + 0.07) ** 2)
        lens = 0.70
        side = np.clip(0.5 + (nx * 0.6 + ny * 0.8) * 0.75, 0, 1)
        depth = np.clip((d2 - lens) / 0.10, 0, 1) * (0.35 + 0.35 * side)
        col = col * (1 - depth)[..., None]
        dm = np.sqrt((nx + 0.04) ** 2 + (ny + 0.22) ** 2)
        middle = 0.62 * np.clip(1 - dm / (lens * 0.80), 0, 1) ** 1.1
        col = col * (1 - middle)[..., None]
        ring = 0.55 * np.clip(1 - np.abs(d2 - lens) / (0.05 + 0.07 * side), 0, 1) * (0.25 + 0.75 * side)
        light = high + 0.30 * (glint - high)
        col = col * (1 - ring[..., None]) + light * ring[..., None]
        ex, ey = (nx + 0.28) / 0.28, (ny + 0.38) / 0.18
        sharp = 0.42 * np.clip(1 - np.sqrt(ex * ex + ey * ey), 0, 1) ** 0.6  # the glint at 42 % opacity
        col = col * (1 - sharp[..., None]) + glint * sharp[..., None]
    rgb[inside] = col[inside]
    covered = (d <= r).astype(float)
    k = SS
    hh, ww = (y1 - y0), (x1 - x0)
    cov = covered.reshape(hh, k, ww, k).mean(axis=(1, 3))
    total = (rgb * covered[..., None]).reshape(hh, k, ww, k, 3).sum(axis=(1, 3))
    n = covered.reshape(hh, k, ww, k).sum(axis=(1, 3))
    mean = total / np.maximum(n, 1e-6)[..., None]
    area = img[y0:y1, x0:x1].astype(float)
    a_marker = cov * 128.0
    a_under = area[..., 3]
    a_out = a_marker + a_under * (1 - cov)
    rgb_out = (mean * a_marker[..., None] + area[..., :3] * (a_under * (1 - cov))[..., None]) / np.maximum(a_out, 1e-6)[..., None]
    area[..., :3] = np.where(a_out[..., None] > 0, rgb_out, area[..., :3])
    area[..., 3] = a_out
    img[y0:y1, x0:x1] = np.clip(np.rint(area), 0, 255).astype(np.uint8)
    return x0, y0, x1, y1


def read_dds(path):
    data = open(path, 'rb').read()
    h, w = struct.unpack_from('<II', data, 12)
    count = max(1, struct.unpack_from('<I', data, 28)[0])
    head = 128 + (20 if data[84:88] == b'DX10' else 0)
    off = head
    levels = []
    lw, lh = w, h
    for _ in range(count):
        size = max(1, (lw + 3) // 4) * max(1, (lh + 3) // 4) * 16
        levels.append((lw, lh, bytearray(data[off:off + size])))
        off += size
        lw, lh = max(1, lw // 2), max(1, lh // 2)
    return data[:head], levels


def decode(lw, lh, blocks):
    pw, ph = max(4, (lw + 3) // 4 * 4), max(4, (lh + 3) // 4 * 4)
    bgra = texture2ddecoder.decode_bc7(bytes(blocks), pw, ph)
    return np.frombuffer(bgra, np.uint8).reshape(ph, pw, 4)[:lh, :lw][..., [2, 1, 0, 3]].copy()


def halve(img):
    h, w = img.shape[:2]
    nh, nw = max(1, h // 2), max(1, w // 2)
    ys0 = np.minimum(np.arange(nh) * 2, h - 1)
    ys1 = np.minimum(np.arange(nh) * 2 + 1, h - 1)
    xs0 = np.minimum(np.arange(nw) * 2, w - 1)
    xs1 = np.minimum(np.arange(nw) * 2 + 1, w - 1)
    a = img.astype(np.uint32)
    s = a[ys0][:, xs0] + a[ys0][:, xs1] + a[ys1][:, xs0] + a[ys1][:, xs1] + 2
    return (s // 4).astype(np.uint8)


def recompress(img, blocks, lw, lh, box, params):
    """Compresses again the blocks of img that touch box (x0, y0, x1, y1) and puts them back in blocks."""
    bx0, by0 = box[0] // 4, box[1] // 4
    bx1, by1 = (box[2] + 3) // 4, (box[3] + 3) // 4
    blocks_wide = max(1, (lw + 3) // 4)
    pw, ph = max(4, (lw + 3) // 4 * 4), max(4, (lh + 3) // 4 * 4)
    full = np.pad(img, ((0, ph - lh), (0, pw - lw), (0, 0)), mode='edge')
    part = np.ascontiguousarray(full[by0 * 4:by1 * 4, bx0 * 4:bx1 * 4]).copy()
    # The transparent pixels take the colour of the nearest visible one: otherwise their black mixes with the edge in
    # the same BC7 block and the marker's edge is bent (up to a pixel out, measured on 10/12).
    empty = part[..., 3] == 0
    if empty.any() and not empty.all():
        _, (iy, ix) = distance_transform_edt(empty, return_indices=True)
        part[empty, :3] = part[iy[empty], ix[empty], :3]
    made = etcpak.compress_bc7(part.tobytes(), part.shape[1], part.shape[0], params)
    n = bx1 - bx0
    for j in range(by1 - by0):
        for i in range(n):
            src = (j * n + i) * 16
            dst = ((by0 + j) * blocks_wide + bx0 + i) * 16
            blocks[dst:dst + 16] = made[src:src + 16]


def process(pack, out_folder, ident, texture):
    markers = texture['markers']
    head, levels = read_dds(os.path.join(pack, ident + '.dds'))
    params = etcpak.BC7CompressBlockParams()
    # Linear weights, the alpha counted four times: the marker's edge stays sharp and round.
    params.init_linear_weights()
    params.m_weights = [1, 1, 1, 4]
    params.m_perceptual = False
    params.m_uber_level = 4
    lw, lh, blocks = levels[0]
    before = decode(lw, lh, blocks)
    img = before.copy()
    for box in texture['clear']:
        clear(img, box)
    boxes = list(texture['clear']) + [paint(img, m) for m in markers]
    for box in boxes:
        recompress(img, blocks, lw, lh, box, params)
    previous = img
    for k in range(1, len(levels)):
        lw, lh, blocks = levels[k]
        current = decode(lw, lh, blocks)
        remade = halve(previous)
        smaller = []
        for (x0, y0, x1, y1) in boxes:
            x0, y0, x1, y1 = x0 // 2, y0 // 2, min(lw, (x1 + 1) // 2 + 1), min(lh, (y1 + 1) // 2 + 1)
            current[y0:y1, x0:x1] = remade[y0:y1, x0:x1]
            smaller.append((x0, y0, x1, y1))
        for box in smaller:
            recompress(current, blocks, lw, lh, box, params)
        boxes = smaller
        previous = current
    os.makedirs(out_folder, exist_ok=True)
    with open(os.path.join(out_folder, ident + '.dds'), 'wb') as out:
        out.write(head)
        for _, _, b in levels:
            out.write(b)
    # Preview: before | after, on a grey background, PS2 alpha brought to 255.
    after = decode(levels[0][0], levels[0][1], levels[0][2])
    x0 = min(m['c'][0] - m['r'] for m in markers) - 6
    x1 = max(m['c'][0] + m['r'] for m in markers) + 6
    y0 = min(m['c'][1] - m['r'] for m in markers) - 6
    y1 = max(m['c'][1] + m['r'] for m in markers) + 6
    box = tuple(int(v) for v in (max(0, x0), max(0, y0), min(after.shape[1], x1), min(after.shape[0], y1)))

    def view(im):
        z = im[box[1]:box[3], box[0]:box[2]].astype(float)
        a = np.clip(z[..., 3] / 128.0, 0, 1)[..., None]
        grey = np.full(z[..., :3].shape, 96.0)
        return Image.fromarray(np.uint8(z[..., :3] * a + grey * (1 - a)))
    left, right = view(before), view(after)
    scale = max(1, 256 // max(left.size))
    left = left.resize((left.size[0] * scale, left.size[1] * scale), Image.LANCZOS)
    right = right.resize(left.size, Image.LANCZOS)
    sheet = Image.new('RGB', (left.size[0] * 2 + 16, left.size[1]), (40, 40, 40))
    sheet.paste(left, (0, 0))
    sheet.paste(right, (left.size[0] + 16, 0))
    sheet.save(os.path.join(out_folder, ident + '_before_after.png'))
    print(ident, 'done')


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    for ident, texture in MARKERS.items():
        process(sys.argv[1], sys.argv[2], ident, texture)


if __name__ == '__main__':
    main()
