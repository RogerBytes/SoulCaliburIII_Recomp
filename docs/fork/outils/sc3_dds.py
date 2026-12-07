#!/usr/bin/env python3
"""Soulcalibur III (portage) : convertit les textures HD du dossier texture_pack en DDS BC7, à côté des PNG.

    python sc3_dds.py <dossier texture_pack> [nombre de processus]

- Pour chaque <id>.png, écrit <id>.dds : BC7 avec tous ses niveaux de mipmap jusqu'à 1x1 (le portage les envoie tels
  quels à la carte graphique, sans décodage, et ne peut pas les calculer sur une texture compressée).
- Le portage prend le .dds quand il existe, sinon le .png. Les PNG ne sont pas touchés.
- Niveaux : chaque niveau est la moitié du précédent, chaque pixel la moyenne de quatre (le même calcul que le portage).
- Transparence : gardée telle quelle (l'échelle PS2, 128 = opaque, comme dans les PNG).
- Reprend là où il s'est arrêté : un .dds plus récent que son .png n'est pas refait.
- Besoin : numpy, pillow, etcpak (pip install etcpak dans l'environnement de l'upscale).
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
    """Moitié de chaque côté, chaque pixel la moyenne de quatre (+2, arrondi comme le portage)."""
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
    """Blocs BC7 d'un niveau (bordé jusqu'à un multiple de 4 en répétant le bord)."""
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
    dds += struct.pack('<IIIII', DXGI_BC7_UNORM, 3, 0, 1, 0)  # BC7_UNORM, 2D, une image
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
        return f'{os.path.basename(src)} : {e}'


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
    print(f'{len(jobs)} textures à convertir avec {procs} processus', flush=True)
    start, errors = time.time(), []
    with Pool(procs) as pool:
        for n, err in enumerate(pool.imap_unordered(convert, jobs, chunksize=4), 1):
            if err:
                errors.append(err)
                print('ERREUR', err, flush=True)
            if n % 200 == 0 or n == len(jobs):
                spent = time.time() - start
                left = spent / n * (len(jobs) - n)
                print(f'{n}/{len(jobs)}  {spent / 60:.1f} min, encore {left / 60:.1f} min', flush=True)
    print(f'terminé : {len(jobs) - len(errors)} faites, {len(errors)} erreurs, {(time.time() - start) / 60:.1f} min', flush=True)


if __name__ == '__main__':
    main()
