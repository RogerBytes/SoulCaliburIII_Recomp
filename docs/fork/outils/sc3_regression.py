#!/usr/bin/env python3
"""Soulcalibur III (portage) : le test de non-régression. Compare les captures de deux passages du robot.

    python sc3_regression.py [dossier robot_captures] [seuil]

- Lit robot_captures/precedente et robot_captures/derniere (Robot.bat range les captures du passage d'avant dans
  « precedente »), les images de même nom (frame_NNNNNN.png : la même image du parcours, le jeu en mode déterministe).
- Pour chaque paire : l'écart moyen (0 à 255) et la part des pixels qui ont changé de plus de 24.
- Écrit robot_captures/regression.txt (toutes les paires, les plus changées d'abord) et robot_captures/regression.png
  (les 12 plus changées au-delà du seuil : avant, après, et les pixels changés en rouge).
- Seuil (défaut 2.0) : l'écart moyen au-delà duquel une image est signalée.
- Besoin : numpy, pillow (l'environnement de l'upscale).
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
    before, after = os.path.join(root, 'precedente'), os.path.join(root, 'derniere')
    if not os.path.isdir(before) or not os.path.isdir(after):
        sys.exit('il faut %s et %s (deux passages de Robot.bat)' % (before, after))
    names = sorted(set(os.listdir(before)) & set(os.listdir(after)))
    names = [n for n in names if n.endswith('.png')]
    if not names:
        sys.exit('aucune capture commune')
    rows = []
    for name in names:
        a, b = load(os.path.join(before, name)), load(os.path.join(after, name))
        if a.shape != b.shape:
            rows.append((255.0, 1.0, name, 'tailles différentes'))
            continue
        d = np.abs(a - b).max(axis=2)
        rows.append((float(d.mean()), float((d > 24).mean()), name, ''))
    rows.sort(reverse=True)
    flagged = [r for r in rows if r[0] > limit]
    with open(os.path.join(root, 'regression.txt'), 'w') as f:
        f.write('%d captures comparées, %d au-delà du seuil %.1f\n\n' % (len(rows), len(flagged), limit))
        for mean, part, name, note in rows:
            f.write('%s  écart moyen %6.2f  pixels changés %5.1f %%  %s\n' % (name, mean, part * 100.0, note))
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
            draw.text((4, y + 4), '%s : écart %.2f, %.1f %% des pixels   (avant | après | changé en rouge) %s' % (name, mean, part * 100.0, note),
                      fill=(255, 255, 255))
        sheet.save(os.path.join(root, 'regression.png'))
    print('%d captures comparées, %d signalées (seuil %.1f) : %s' % (len(rows), len(flagged), limit, os.path.join(root, 'regression.txt')))


if __name__ == '__main__':
    main()
