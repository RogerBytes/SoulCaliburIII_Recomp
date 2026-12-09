#!/usr/bin/env python3
"""Soulcalibur III (portage) : un pack HD léger, pour le télécharger plus vite.

    python3 sc3_pack_leger.py <texture_pack> <textures (l'export)> <dossier du pack léger>

Chaque DDS du pack garde toutes ses tailles (4x, puis la moitié, ... jusqu'à 1x1). Le pack léger est le même, sans
la plus grande taille des textures upscalées en 4x : elles y sont en 2x (deux fois moins fines, quatre fois plus
légères ; le portage accepte 1x, 2x, 4x et 8x avec la chaîne complète jusqu'à 1x1). Les textures qui ne sont pas en
4x par rapport à leur original (les très grandes, en 2x ; les retouches à la main à une autre taille) sont copiées
telles quelles, comme celles dont l'original n'est pas retrouvé dans l'export.

- Le pack complet n'est pas touché : le léger est écrit dans un autre dossier.
- La taille d'origine de chaque texture est lue dans l'export (textures, textures/2d, textures/3d : <identité>.png).
- Ne refait rien : relancer le script recopie tout (quelques minutes).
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
    """Le DDS sans son niveau 0 (la plus grande taille) ; False s'il n'est pas un BC7 complet."""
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
    struct.pack_into('<II', head, 12, nh, nw)                       # hauteur, largeur
    struct.pack_into('<I', head, 20, level_bytes(nw, nh, 0))        # taille du premier niveau
    struct.pack_into('<I', head, 28, count - 1)                     # niveaux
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
    print(f'terminé : {halved} textures passées en 2x, {copied} copiées telles quelles ; '
          f'{before / 1e9:.1f} Go -> {after / 1e9:.1f} Go, dans {out}')


if __name__ == '__main__':
    main()
