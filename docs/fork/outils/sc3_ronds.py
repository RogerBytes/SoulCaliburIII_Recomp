#!/usr/bin/env python3
"""Soulcalibur III (portage) : redessine en vrais cercles les ronds que l'upscale par IA a rendus octogonaux.
    python3 sc3_ronds.py <dossier texture_pack> <dossier de sortie>
- Lit chaque DDS concerné du pack, peint ses ronds (sphère ombrée, anneau, bord adouci) à leur place, et écrit le
  nouveau DDS dans le dossier de sortie (le pack n'est pas touché : on copie ensuite).
- Seuls les blocs BC7 qui touchent un rond sont recompressés, à chaque niveau de mipmap ; le reste de la texture garde
  ses octets d'origine.
- Écrit aussi un aperçu <id>_avant_apres.png (avant à gauche, après à droite, sur fond gris).
- Transparence à l'échelle PS2 (128 = opaque), comme le reste du pack.
- Besoin : numpy, pillow, etcpak, texture2ddecoder.

Les ronds (repérés au relevé F12 du 10/12, voir 07 - Dictionnaire des textures) :
- fe3870246d82ebd8 : les points de la sélection d'arme (rond orange cerclé d'or), 64x64 ;
- f8ee1bc78d819edf : les deux perles du cadre du haut en combat (les ronds des rounds : violet = gagné, gris = non) ;
- 8cec30bd92fa7140 : le gros point de la police des titres, repère des arènes sur la carte.
"""
import os
import struct
import sys

import etcpak
import numpy as np
import texture2ddecoder
from PIL import Image

SS = 4  # suréchantillonnage du dessin (bord net et doux)

# Chaque rond : centre (x, y), rayon extérieur, et ses couches de l'extérieur vers l'intérieur.
# anneau : (épaisseur, couleur claire, couleur sombre) ; puis la sphère : (couleur de base, reflet, lueur du bas).
RONDS = {
    'fe3870246d82ebd8': [
        dict(c=(32.0, 32.0), r=24.0,
             anneaux=[(4.5, (0xC8, 0xB0, 0x78), (0x6A, 0x58, 0x38)), (2.5, (0x2A, 0x1C, 0x10), (0x18, 0x10, 0x08))],
             sphere=((0xE2, 0x6E, 0x2E), (0xFF, 0xE6, 0xA0), (0xF0, 0x96, 0x50)), reflet=0.42),
    ],
    'f8ee1bc78d819edf': [
        dict(c=(1396.5, 40.5), r=29.0,
             anneaux=[(3.5, (0xC4, 0xD4, 0xD8), (0x5A, 0x64, 0x6A)), (2.0, (0x08, 0x06, 0x0C), (0x04, 0x02, 0x06))],
             sphere=((0x34, 0x04, 0x8C), (0xB0, 0x8C, 0xFF), (0x86, 0x75, 0xFF))),
        dict(c=(1466.5, 40.5), r=29.0,
             anneaux=[(3.5, (0xC4, 0xD4, 0xD8), (0x5A, 0x64, 0x6A)), (2.0, (0x08, 0x06, 0x0C), (0x04, 0x02, 0x06))],
             sphere=((0x22, 0x24, 0x28), (0x9A, 0x9E, 0xA6), (0x80, 0x88, 0x90))),
    ],
    '8cec30bd92fa7140': [
        dict(c=(306.5, 1753.5), r=26.8,
             anneaux=[(4.0, (0x50, 0x50, 0x50), (0x30, 0x30, 0x30))],
             sphere=((0xB4, 0xB4, 0xB4), (0xFF, 0xFF, 0xFF), (0xD8, 0xD8, 0xD8))),
    ],
}


def peindre(img, rond):
    """Peint un rond sur img (H x W x 4, uint8, alpha PS2) ; renvoie la boîte (x0, y0, x1, y1) touchée."""
    cx, cy = rond['c']
    r = rond['r']
    x0, y0 = int(np.floor(cx - r - 2)), int(np.floor(cy - r - 2))
    x1, y1 = int(np.ceil(cx + r + 2)), int(np.ceil(cy + r + 2))
    h, w = img.shape[:2]
    x0, y0, x1, y1 = max(0, x0), max(0, y0), min(w, x1), min(h, y1)
    ys = (np.arange((y1 - y0) * SS) + 0.5) / SS + y0
    xs = (np.arange((x1 - x0) * SS) + 0.5) / SS + x0
    X, Y = np.meshgrid(xs, ys)
    dx, dy = X - cx, Y - cy
    d = np.sqrt(dx * dx + dy * dy)
    rgb = np.zeros(X.shape + (3,))
    # Lumière venue du haut à gauche, un peu de face.
    lum = np.array([-0.45, -0.6, 0.66])
    lum /= np.linalg.norm(lum)
    bord = r
    for epaisseur, clair, sombre in rond['anneaux']:
        dedans = bord - epaisseur
        zone = (d <= bord) & (d > dedans)
        # Anneau : clair en haut à gauche, sombre en bas à droite.
        t = np.clip(0.5 - (dx * lum[0] + dy * lum[1]) / max(bord, 1e-6) * 0.9, 0, 1)
        col = np.array(sombre) * (1 - t)[..., None] + np.array(clair) * t[..., None]
        rgb[zone] = col[zone]
        bord = dedans
    base, reflet, lueur = (np.array(v, dtype=float) for v in rond['sphere'])
    s = d <= bord
    nx, ny = dx / bord, dy / bord
    nz = np.sqrt(np.clip(1 - nx * nx - ny * ny, 0, 1))
    diffus = np.clip(nx * lum[0] + ny * lum[1] + nz * lum[2], 0, 1)
    col = base * (0.45 + 0.75 * diffus)[..., None]
    # Lueur du bas (la lumière renvoyée dans la bille), puis le reflet net en haut à gauche.
    bas = np.clip((ny - 0.35) / 0.65, 0, 1) * np.clip(1 - np.abs(nx) * 1.4, 0, 1)
    col = col * (1 - 0.6 * bas[..., None]) + lueur * (0.6 * bas)[..., None]
    hx, hy = nx + 0.38, ny + 0.45
    spec = np.clip(1 - np.sqrt(hx * hx + hy * hy) / rond.get('reflet', 0.32), 0, 1) ** 1.3
    col = col * (1 - spec[..., None]) + reflet * spec[..., None]
    rgb[s] = col[s]
    couv = (d <= r).astype(float)
    # Moyenne des sous-pixels : couleur pondérée par la couverture, couverture -> alpha.
    k = SS
    hh, ww = (y1 - y0), (x1 - x0)
    cov = couv.reshape(hh, k, ww, k).mean(axis=(1, 3))
    somme = (rgb * couv[..., None]).reshape(hh, k, ww, k, 3).sum(axis=(1, 3))
    n = couv.reshape(hh, k, ww, k).sum(axis=(1, 3))
    moyen = somme / np.maximum(n, 1e-6)[..., None]
    zone = img[y0:y1, x0:x1].astype(float)
    a_rond = cov * 128.0
    a_fond = zone[..., 3]
    a_out = a_rond + a_fond * (1 - cov)
    rgb_out = (moyen * a_rond[..., None] + zone[..., :3] * (a_fond * (1 - cov))[..., None]) / np.maximum(a_out, 1e-6)[..., None]
    zone[..., :3] = np.where(a_out[..., None] > 0, rgb_out, zone[..., :3])
    zone[..., 3] = a_out
    img[y0:y1, x0:x1] = np.clip(np.rint(zone), 0, 255).astype(np.uint8)
    return x0, y0, x1, y1


def lire_dds(path):
    data = open(path, 'rb').read()
    h, w = struct.unpack_from('<II', data, 12)
    levels = max(1, struct.unpack_from('<I', data, 28)[0])
    off = 128 + (20 if data[84:88] == b'DX10' else 0)
    niveaux = []
    lw, lh = w, h
    for _ in range(levels):
        taille = max(1, (lw + 3) // 4) * max(1, (lh + 3) // 4) * 16
        niveaux.append((lw, lh, bytearray(data[off:off + taille])))
        off += taille
        lw, lh = max(1, lw // 2), max(1, lh // 2)
    return data[:128 + (20 if data[84:88] == b'DX10' else 0)], niveaux


def decoder(lw, lh, blocs):
    pw, ph = max(4, (lw + 3) // 4 * 4), max(4, (lh + 3) // 4 * 4)
    bgra = texture2ddecoder.decode_bc7(bytes(blocs), pw, ph)
    img = np.frombuffer(bgra, np.uint8).reshape(ph, pw, 4)[:lh, :lw][..., [2, 1, 0, 3]].copy()
    return img


def moitie(img):
    h, w = img.shape[:2]
    nh, nw = max(1, h // 2), max(1, w // 2)
    ys0 = np.minimum(np.arange(nh) * 2, h - 1)
    ys1 = np.minimum(np.arange(nh) * 2 + 1, h - 1)
    xs0 = np.minimum(np.arange(nw) * 2, w - 1)
    xs1 = np.minimum(np.arange(nw) * 2 + 1, w - 1)
    a = img.astype(np.uint32)
    s = a[ys0][:, xs0] + a[ys0][:, xs1] + a[ys1][:, xs0] + a[ys1][:, xs1] + 2
    return (s // 4).astype(np.uint8)


def recompresser(img, blocs, lw, lh, boite, params):
    """Recompresse les blocs de img qui touchent boite (x0, y0, x1, y1) et les remet dans blocs."""
    bx0, by0 = boite[0] // 4, boite[1] // 4
    bx1, by1 = (boite[2] + 3) // 4, (boite[3] + 3) // 4
    largeur_blocs = max(1, (lw + 3) // 4)
    pw, ph = max(4, (lw + 3) // 4 * 4), max(4, (lh + 3) // 4 * 4)
    plein = np.pad(img, ((0, ph - lh), (0, pw - lw), (0, 0)), mode='edge')
    sous = np.ascontiguousarray(plein[by0 * 4:by1 * 4, bx0 * 4:bx1 * 4])
    neufs = etcpak.compress_bc7(sous.tobytes(), sous.shape[1], sous.shape[0], params)
    n = bx1 - bx0
    for j in range(by1 - by0):
        for i in range(n):
            src = (j * n + i) * 16
            dst = ((by0 + j) * largeur_blocs + bx0 + i) * 16
            blocs[dst:dst + 16] = neufs[src:src + 16]


def traiter(pack, sortie, ident, ronds):
    src = os.path.join(pack, ident + '.dds')
    entete, niveaux = lire_dds(src)
    params = etcpak.BC7CompressBlockParams()
    lw, lh, blocs = niveaux[0]
    avant = decoder(lw, lh, blocs)
    img = avant.copy()
    boites = [peindre(img, rond) for rond in ronds]
    for b in boites:
        recompresser(img, blocs, lw, lh, b, params)
    precedent = img
    for k in range(1, len(niveaux)):
        lw, lh, blocs = niveaux[k]
        courant = decoder(lw, lh, blocs)
        refait = moitie(precedent)
        nouvelles = []
        for (x0, y0, x1, y1) in boites:
            x0, y0, x1, y1 = x0 // 2, y0 // 2, min(lw, (x1 + 1) // 2 + 1), min(lh, (y1 + 1) // 2 + 1)
            courant[y0:y1, x0:x1] = refait[y0:y1, x0:x1]
            nouvelles.append((x0, y0, x1, y1))
        for b in nouvelles:
            recompresser(courant, blocs, lw, lh, b, params)
        boites = nouvelles
        precedent = courant
    os.makedirs(sortie, exist_ok=True)
    with open(os.path.join(sortie, ident + '.dds'), 'wb') as out:
        out.write(entete)
        for _, _, blocs in niveaux:
            out.write(blocs)
    # Aperçu : avant | après, sur fond gris, alpha PS2 ramené à 255.
    apres = decoder(niveaux[0][0], niveaux[0][1], niveaux[0][2])
    x0 = min(r['c'][0] - r['r'] for r in ronds) - 6
    x1 = max(r['c'][0] + r['r'] for r in ronds) + 6
    y0 = min(r['c'][1] - r['r'] for r in ronds) - 6
    y1 = max(r['c'][1] + r['r'] for r in ronds) + 6
    boite = tuple(int(v) for v in (max(0, x0), max(0, y0), min(apres.shape[1], x1), min(apres.shape[0], y1)))

    def vue(im):
        z = im[boite[1]:boite[3], boite[0]:boite[2]].astype(float)
        a = np.clip(z[..., 3] / 128.0, 0, 1)[..., None]
        fond = np.full(z[..., :3].shape, 96.0)
        return Image.fromarray(np.uint8(z[..., :3] * a + fond * (1 - a)))
    g, d = vue(avant), vue(apres)
    echelle = max(1, 256 // max(g.size))
    g = g.resize((g.size[0] * echelle, g.size[1] * echelle), Image.LANCZOS)
    d = d.resize(g.size, Image.LANCZOS)
    planche = Image.new('RGB', (g.size[0] * 2 + 16, g.size[1]), (40, 40, 40))
    planche.paste(g, (0, 0))
    planche.paste(d, (g.size[0] + 16, 0))
    planche.save(os.path.join(sortie, ident + '_avant_apres.png'))
    print(ident, 'fait')


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    for ident, ronds in RONDS.items():
        traiter(sys.argv[1], sys.argv[2], ident, ronds)


if __name__ == '__main__':
    main()
