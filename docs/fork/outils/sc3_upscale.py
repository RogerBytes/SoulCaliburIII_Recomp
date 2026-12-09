#!/usr/bin/env python3
"""Soulcalibur III (portage) : upscale par IA des textures exportées vers le dossier texture_pack du jeu.

    python sc3_upscale.py <dossier textures> <dossier texture_pack> <modèle .pth> [2d]

- Avec 2d à la fin : seulement l'interface (la racine de <textures> et 2d/), pour la refaire avec un autre modèle.

- Lit <textures>/2d, <textures>/3d et les PNG à la racine ; écrit à plat dans texture_pack, sous le même nom.
- Transparence : l'échelle PS2 (128 = opaque) est doublée avant l'IA, puis remise à l'échelle PS2.
- Taille : 4x, ou 2x si 4x dépasserait 8192 pixels de côté (le portage refuse les autres tailles).
- Bords : chaque texture est bordée avant l'IA, en mosaïque si ses bords opposés se raccordent (sols, murs),
  en miroir sinon (planches d'éléments), puis recoupée : pas de couture aux raccords.
- Petites textures (moins de 16 pixels de côté) : agrandies sans IA.
- Reprend là où il s'est arrêté : un fichier déjà dans texture_pack n'est pas refait.
"""
import os
import sys
import time

import numpy as np
from PIL import Image

PAD = 8          # pixels de bordure avant l'IA
TILE = 256       # morceaux de 256 pixels pour les grandes textures (mémoire de la carte graphique)
MAX_SIDE = 8192
SMALL = 16


def border_mode(rgba):
    """'wrap' si les bords opposés se raccordent comme l'intérieur de l'image, sinon 'reflect'."""
    img = rgba.astype(np.int32)
    h, w = img.shape[:2]
    if h < 4 or w < 4:
        return 'reflect'
    inner = (np.abs(img[:, 1:] - img[:, :-1]).mean() + np.abs(img[1:] - img[:-1]).mean()) / 2 + 1e-6
    seam = (np.abs(img[:, 0] - img[:, -1]).mean() + np.abs(img[0] - img[-1]).mean()) / 2
    return 'wrap' if seam <= inner * 1.5 else 'reflect'


class Upscaler:
    def __init__(self, model_path):
        import torch
        from spandrel import ModelLoader
        self.torch = torch
        self.device = 'cuda' if torch.cuda.is_available() else 'cpu'
        self.model = ModelLoader().load_from_file(model_path).to(self.device).eval()
        self.half = self.device == 'cuda'
        if self.half:
            self.model.model.half()
        self.scale = self.model.scale
        print(f'modèle {os.path.basename(model_path)} x{self.scale} sur {self.device}', flush=True)

    def _run(self, rgb):
        """rgb float32 HxWx3 dans [0,1] -> HsxWsx3."""
        t = self.torch.from_numpy(np.ascontiguousarray(rgb.transpose(2, 0, 1)))[None].to(self.device)
        t = t.half() if self.half else t
        with self.torch.inference_mode():
            out = self.model(t)
        return out[0].float().clamp(0, 1).cpu().numpy().transpose(1, 2, 0)

    def __call__(self, rgb):
        h, w = rgb.shape[:2]
        s = self.scale
        if h <= TILE and w <= TILE:
            return self._run(rgb)
        out = np.zeros((h * s, w * s, 3), np.float32)
        ov = 16
        for y in range(0, h, TILE):
            for x in range(0, w, TILE):
                y0, x0 = max(0, y - ov), max(0, x - ov)
                y1, x1 = min(h, y + TILE + ov), min(w, x + TILE + ov)
                part = self._run(rgb[y0:y1, x0:x1])
                ty, tx = (y - y0) * s, (x - x0) * s
                th, tw = (min(h, y + TILE) - y) * s, (min(w, x + TILE) - x) * s
                out[y * s:y * s + th, x * s:x * s + tw] = part[ty:ty + th, tx:tx + tw]
        return out


def upscale_texture(rgba, upscaler, factor):
    """rgba uint8 HxWx4 (alpha PS2) -> uint8 (H*factor)x(W*factor)x4 (alpha PS2)."""
    h, w = rgba.shape[:2]
    alpha = rgba[..., 3].astype(np.float32)
    ps2_scale = alpha.max() <= 128          # au-delà de 128 : valeurs PS2 > 1.0, gardées telles quelles
    a = np.clip(alpha * 2, 0, 255) if ps2_scale else alpha
    img = np.dstack([rgba[..., :3].astype(np.float32), a]) / 255.0

    if min(h, w) < SMALL or upscaler is None:
        pil = Image.fromarray((img * 255 + 0.5).astype(np.uint8), 'RGBA')
        big = np.asarray(pil.resize((w * factor, h * factor), Image.BICUBIC)).astype(np.float32) / 255.0
    else:
        mode = border_mode(rgba)
        padded = np.pad(img, ((PAD, PAD), (PAD, PAD), (0, 0)), mode=mode)
        s = upscaler.scale
        rgb = upscaler(padded[..., :3])
        if np.ptp(padded[..., 3]) > 0:
            al = upscaler(np.repeat(padded[..., 3:4], 3, axis=2)).mean(axis=2, keepdims=True)
        else:
            al = np.full(rgb.shape[:2] + (1,), padded[0, 0, 3], np.float32)
        big = np.concatenate([rgb, al], axis=2)[PAD * s:(PAD + h) * s, PAD * s:(PAD + w) * s]
        if s != factor:
            pil = Image.fromarray((np.clip(big, 0, 1) * 255 + 0.5).astype(np.uint8), 'RGBA')
            big = np.asarray(pil.resize((w * factor, h * factor), Image.LANCZOS)).astype(np.float32) / 255.0

    out = np.clip(big * 255 + 0.5, 0, 255)
    if ps2_scale:
        out[..., 3] = np.clip(np.floor(out[..., 3] / 2 + 0.5), 0, 128)
    return out.astype(np.uint8)


def sources(root, subs=('', '2d', '3d')):
    for sub in subs:
        folder = os.path.join(root, sub)
        if not os.path.isdir(folder):
            continue
        for name in sorted(os.listdir(folder)):
            if len(name) == 20 and name.endswith('.png'):
                yield os.path.join(folder, name), name


def main():
    if len(sys.argv) not in (4, 5) or (len(sys.argv) == 5 and sys.argv[4] != '2d'):
        print(__doc__)
        sys.exit(1)
    src, dst, model = sys.argv[1:4]
    subs = ('', '2d') if len(sys.argv) == 5 else ('', '2d', '3d')
    os.makedirs(dst, exist_ok=True)
    todo, seen = [], set()
    for p, n in sources(src, subs):  # a texture in two of the folders: once (same name, same file at the end)
        dds = os.path.join(dst, n[:-4] + '.dds')  # the .png may be gone once its .dds is made (sc3_recolour reads the .dds)
        if n not in seen and not os.path.exists(os.path.join(dst, n)) and not os.path.exists(dds):
            seen.add(n)
            todo.append((p, n))
    print(f'{len(todo)} textures à faire, vers {dst}', flush=True)
    upscaler = Upscaler(model) if model != '-' else None
    start, done, failed = time.time(), 0, 0
    for path, name in todo:
        try:
            rgba = np.asarray(Image.open(path).convert('RGBA'))
            h, w = rgba.shape[:2]
            factor = 4 if max(h, w) * 4 <= MAX_SIDE else 2 if max(h, w) * 2 <= MAX_SIDE else 1
            if factor == 1:
                continue
            out = upscale_texture(rgba, upscaler, factor)
            tmp = os.path.join(dst, name + '.tmp')
            Image.fromarray(out, 'RGBA').save(tmp, format='PNG', compress_level=6)
            os.replace(tmp, os.path.join(dst, name))
        except Exception as error:  # une texture illisible n'arrête pas les autres
            failed += 1
            print(f'{name}: {error}', flush=True)
        done += 1
        if done % 200 == 0 or done == len(todo):
            spent = time.time() - start
            left = spent / done * (len(todo) - done)
            print(f'{done}/{len(todo)}  ({failed} en échec)  reste environ {left / 60:.0f} min', flush=True)
    print('terminé', flush=True)


if __name__ == '__main__':
    main()
