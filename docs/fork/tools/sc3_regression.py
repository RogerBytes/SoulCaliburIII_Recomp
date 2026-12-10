#!/usr/bin/env python3
"""Soulcalibur III (port): the regression test. Compares the screenshots of two robot runs.

    python sc3_regression.py [robot_captures folder] [threshold]

- Reads robot_captures/previous and robot_captures/latest (Robot.bat moves the previous run's screenshots into
  "previous"), the pictures of the same name (frame_NNNNNN.png: the same frame of the route, the game in deterministic
  mode).
- For each pair: the mean difference (0 to 255) and the share of pixels that changed by more than 24.
- Writes robot_captures/regression.txt (every pair, the most changed first) and robot_captures/regression.png (the 12
  most changed beyond the threshold: before, after, and the changed pixels in red).
- Threshold (default 2.0): the mean difference beyond which a picture is flagged.
- Needs numpy and pillow (the upscale's environment).
"""
import os
import sys

import numpy as np
from PIL import Image, ImageDraw

THUMB = 480


def load(path):
    return np.asarray(Image.open(path).convert('RGB'), dtype=np.int16)


def main():
    root = sys.argv[1] if len(sys.argv) > 1 else 'robot_captures'
    limit = float(sys.argv[2]) if len(sys.argv) > 2 else 2.0
    before, after = os.path.join(root, 'previous'), os.path.join(root, 'latest')
    if not os.path.isdir(before) or not os.path.isdir(after):
        sys.exit('%s and %s are needed (two runs of Robot.bat)' % (before, after))
    names = sorted(set(os.listdir(before)) & set(os.listdir(after)))
    names = [n for n in names if n.endswith('.png')]
    if not names:
        sys.exit('no screenshot in common')
    rows = []
    for name in names:
        a, b = load(os.path.join(before, name)), load(os.path.join(after, name))
        if a.shape != b.shape:
            rows.append((255.0, 1.0, name, 'sizes differ'))
            continue
        d = np.abs(a - b).max(axis=2)
        rows.append((float(d.mean()), float((d > 24).mean()), name, ''))
    rows.sort(reverse=True)
    flagged = [r for r in rows if r[0] > limit]
    with open(os.path.join(root, 'regression.txt'), 'w') as f:
        f.write('%d screenshots compared, %d beyond the threshold %.1f\n\n' % (len(rows), len(flagged), limit))
        for mean, part, name, note in rows:
            f.write('%s  mean difference %6.2f  pixels changed %5.1f %%  %s\n' % (name, mean, part * 100.0, note))
    if flagged:
        shown = flagged[:12]
        sheet = Image.new('RGB', (THUMB * 3, (THUMB * 9 // 16 + 20) * len(shown)), (30, 30, 30))
        draw = ImageDraw.Draw(sheet)
        for i, (mean, part, name, note) in enumerate(shown):
            y = i * (THUMB * 9 // 16 + 20)
            a = Image.open(os.path.join(before, name)).convert('RGB')
            b = Image.open(os.path.join(after, name)).convert('RGB')
            if a.size == b.size:
                diff = np.abs(np.asarray(a, dtype=np.int16) - np.asarray(b, dtype=np.int16)).max(axis=2) > 24
                red = np.asarray(b).copy() // 3
                red[diff] = (255, 40, 40)
                c = Image.fromarray(red.astype(np.uint8))
            else:
                c = Image.new('RGB', b.size, (80, 0, 0))
            for k, img in enumerate((a, b, c)):
                img = img.copy()
                img.thumbnail((THUMB, THUMB * 9 // 16))
                sheet.paste(img, (k * THUMB, y + 20))
            draw.text((4, y + 4), '%s: difference %.2f, %.1f %% of the pixels   (before | after | changed in red) %s' % (name, mean, part * 100.0, note),
                      fill=(255, 255, 255))
        sheet.save(os.path.join(root, 'regression.png'))
    print('%d screenshots compared, %d flagged (threshold %.1f): %s' % (len(rows), len(flagged), limit, os.path.join(root, 'regression.txt')))


if __name__ == '__main__':
    main()
