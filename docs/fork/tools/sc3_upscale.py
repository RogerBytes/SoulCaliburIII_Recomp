#!/usr/bin/env python3
"""Soulcalibur III (port): upscales the exported textures with an AI model into the game's texture_pack folder.

    python sc3_upscale.py <textures folder> <texture_pack folder> <model .pth> [2d]

- With 2d at the end: only the interface (the root of <textures> and 2d/), to make it again with another model.

- Reads <textures>/2d, <textures>/3d and the PNGs at the root; writes flat into texture_pack, under the same name.
- Transparency: the PS2's scale (128 = opaque) is doubled before the model, then put back on the PS2's scale.
- Size: 4x, or 2x if 4x would go past 8192 pixels a side (the port refuses other sizes).
- Edges: each texture is padded before the model, tiled if its opposite edges join (floors, walls), mirrored
  otherwise (sheets of parts), then cut back: no seams where they join.
- Small textures (under 16 pixels a side): enlarged without the model.
- Goes on where it stopped: a file already in texture_pack is not made again.
"""
import os
import sys
import time

import numpy as np
from PIL import Image

PAD = 8          # border pixels before the model
TILE = 256       # 256-pixel pieces for the large textures (the graphics card's memory)
MAX_SIDE = 8192
SMALL = 16


def border_mode(rgba):
    """'wrap' if the opposite edges join as the inside of the picture does, else 'reflect'."""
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
        print(f'model {os.path.basename(model_path)} x{self.scale} on {self.device}', flush=True)

    def _run(self, rgb):
        """rgb float32 HxWx3 in [0,1] -> HsxWsx3."""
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
    ps2_scale = alpha.max() <= 128          # above 128: PS2 values > 1.0, kept as they are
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
    print(f'{len(todo)} textures to make, into {dst}', flush=True)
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
        except Exception as error:  # an unreadable texture does not stop the others
            failed += 1
            print(f'{name}: {error}', flush=True)
        done += 1
        if done % 200 == 0 or done == len(todo):
            spent = time.time() - start
            left = spent / done * (len(todo) - done)
            print(f'{done}/{len(todo)}  ({failed} failed)  about {left / 60:.0f} min left', flush=True)
    print('done', flush=True)


if __name__ == '__main__':
    main()
