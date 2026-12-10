#!/usr/bin/env python3
"""Soulcalibur III (portage) : redessine en vrais cercles les ronds que l'upscale par IA a rendus octogonaux.
    python3 sc3_ronds.py <dossier texture_pack> <dossier de sortie>
- Lit chaque DDS concerné du pack, efface la zone, peint ses ronds (le style des points d'origine du jeu) à leur place,
  et écrit le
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
from scipy.ndimage import distance_transform_edt
import texture2ddecoder
from PIL import Image

SS = 4  # suréchantillonnage du dessin (bord net et doux)

# Le style : celui des points d'origine du jeu (capture du 04/12, avant le pack HD) : un anneau plat kaki (ou aucun), un
# fin cercle sombre, une bille de couleur éclaircie vers le haut avec un reflet doux, sans relief marqué ni métal.
# Chaque rond : centre (x, y), rayon extérieur, l'anneau (épaisseur, clair, sombre) ou None, le cercle sombre (épaisseur,
# couleur), la bille (bas, haut, reflet). `vider` : les boîtes remises transparentes avant de peindre (le halo de l'IA).
RONDS = {
    'fe3870246d82ebd8': dict(vider=[(0, 0, 64, 64)], ronds=[
        dict(c=(32.0, 32.0), r=24.0, anneau=(4.5, (0xA6, 0x9C, 0x74), (0x76, 0x6E, 0x50)), trait=(2.6, (0x2C, 0x22, 0x15)),
             bille=((0xD8, 0x6C, 0x2C), (0xF8, 0x9C, 0x4C), (0xFF, 0xE6, 0x98))),
    ]),
    'f8ee1bc78d819edf': dict(vider=[(1356, 0, 1508, 96)], ronds=[
        dict(c=(1396.5, 40.5), r=29.5, anneau=(4.5, (0xC8, 0xD2, 0xD8), (0x48, 0x50, 0x58)), trait=(0.0, (0x10, 0x0C, 0x16)), verre=True,
             bille=((0x24, 0x06, 0x8C), (0xA0, 0x78, 0xFF), (0xF4, 0xF0, 0xFF))),
        dict(c=(1466.5, 40.5), r=29.5, anneau=(4.5, (0xC8, 0xD2, 0xD8), (0x48, 0x50, 0x58)), trait=(0.0, (0x10, 0x10, 0x12)), verre=True,
             bille=((0x10, 0x12, 0x16), (0x9C, 0xA4, 0xB0), (0xEC, 0xF0, 0xF4))),
    ]),
    '8cec30bd92fa7140': dict(vider=[(270, 1716, 344, 1792)], ronds=[
        dict(c=(306.5, 1753.5), r=26.8, anneau=None, trait=(3.5, (0x30, 0x30, 0x30)),
             bille=((0xA8, 0xA8, 0xA8), (0xDC, 0xDC, 0xDC), (0xFF, 0xFF, 0xFF))),
    ]),
}


def vider(img, boite):
    x0, y0, x1, y1 = boite
    img[y0:y1, x0:x1] = 0


def peindre(img, rond):
    """Peint un rond sur img (H x W x 4, uint8, alpha PS2) ; renvoie la boîte (x0, y0, x1, y1) touchée."""
    cx, cy = rond['c']
    r = rond['r']
    h, w = img.shape[:2]
    x0, y0 = max(0, int(np.floor(cx - r - 2))), max(0, int(np.floor(cy - r - 2)))
    x1, y1 = min(w, int(np.ceil(cx + r + 2))), min(h, int(np.ceil(cy + r + 2)))
    ys = (np.arange((y1 - y0) * SS) + 0.5) / SS + y0
    xs = (np.arange((x1 - x0) * SS) + 0.5) / SS + x0
    X, Y = np.meshgrid(xs, ys)
    dx, dy = X - cx, Y - cy
    if rond.get('miroir'):
        dx = -dx  # le dessin retourné gauche-droite
    d = np.sqrt(dx * dx + dy * dy)
    rgb = np.zeros(X.shape + (3,))
    bord = r
    if rond['anneau']:
        epaisseur, clair, sombre = rond['anneau']
        zone = (d <= bord) & (d > bord - epaisseur)
        # Plat, juste un peu plus clair en haut à gauche.
        t = np.clip(0.5 - (dx + dy) / (2.0 * bord), 0, 1)
        col = np.array(sombre, float) * (1 - t)[..., None] + np.array(clair, float) * t[..., None]
        # Un filet clair au milieu de l'anneau (le reflet du métal) ; plus marqué sur un anneau épais.
        if rond.get('verre'):
            # Du métal poli (chrome) : l'anneau est un tube arrondi éclairé d'en haut à droite (biseau), et son
            # éclairage passe par une courbe en anneau (le « contour brillant » des logiciels de dessin) qui crée les
            # bandes claires et sombres très contrastées des reflets du métal. Teinte froide, comme l'interface.
            u = (bord - d) / epaisseur  # 0 au bord extérieur, 1 au bord intérieur
            pente = np.cos(np.pi * u)  # le tube : penche vers l'extérieur dehors, vers l'intérieur dedans
            rx, ry = dx / np.maximum(d, 1e-6), dy / np.maximum(d, 1e-6)
            nx_, ny_ = rx * pente * 0.85, ry * pente * 0.85
            nz = np.sqrt(np.clip(1 - nx_ ** 2 - ny_ ** 2, 0, 1))
            lx, ly, lz = 0.14, -0.18, 0.97  # la lumière : surtout de face (l’anneau pareil partout), un peu en haut à droite
            eclaire = np.clip(nx_ * lx + ny_ * ly + nz * lz, 0, 1)
            v = 0.5 - 0.5 * np.cos(1.7 * np.pi * eclaire)  # la courbe en anneau : les bandes du chrome
            v = 0.25 + 0.75 * v
            fonce, clair_m = np.array((0x1E, 0x24, 0x2A), float), np.array((0xF6, 0xF9, 0xFC), float)
            col = 0.925 * (fonce * (1 - v)[..., None] + clair_m * v[..., None])  # un peu assombri (10/12)
            rgb[zone] = col[zone]
            bord -= epaisseur
            epaisseur = 0  # déjà peint
        if epaisseur >= 3.5:
            u = np.abs(d - (bord - epaisseur * 0.45)) / (epaisseur * 0.22)
            col = col + (np.clip(1 - u, 0, 1) * 0.35 * t)[..., None] * (255 - col)
        rgb[zone] = col[zone]
        bord -= epaisseur
    epaisseur, couleur = rond['trait']
    zone = (d <= bord) & (d > bord - epaisseur)
    rgb[zone] = np.array(couleur, float)
    bord -= epaisseur
    bas, haut, reflet = (np.array(v, float) for v in rond['bille'])
    s = d <= bord
    nx, ny = dx / bord, dy / bord
    # Du bas (sombre) au haut (clair), le bord à peine assombri.
    t = np.clip(0.5 - ny * 0.6, 0, 1)
    col = bas * (1 - t)[..., None] + haut * t[..., None]
    rr = np.sqrt(nx * nx + ny * ny)
    col *= (1 - 0.18 * np.clip((rr - 0.75) / 0.25, 0, 1))[..., None]
    # Le reflet : une tache douce, allongée, au-dessus du centre.
    ex, ey = (nx + 0.12) / 0.46, (ny + 0.46) / 0.30
    tache = np.clip(1 - np.sqrt(ex * ex + ey * ey), 0, 1) ** 1.2
    col = col * (1 - tache[..., None]) + reflet * tache[..., None]
    if rond.get('verre'):
        # Une gemme en verre qui fait loupe, sans trait noir : l'effet de lentille fait lui-même le contour. Un cercle
        # de lumière, plus petit et presque centré, plus marqué en bas à droite ; entre lui et l'écrin, le verre est
        # sombre (la profondeur) ; dedans, la couleur uniforme et un reflet net en haut à gauche.
        base = bas * 0.72 + haut * 0.28
        col = np.broadcast_to(base, X.shape + (3,)).copy()
        d2 = np.sqrt((nx + 0.05) ** 2 + (ny + 0.07) ** 2)
        rayon = 0.70
        cote = np.clip(0.5 + (nx * 0.6 + ny * 0.8) * 0.75, 0, 1)
        profondeur = np.clip((d2 - rayon) / 0.10, 0, 1) * (0.35 + 0.35 * cote)
        col = col * (1 - profondeur)[..., None]
        # Un peu de noir au milieu du cercle (le fond de la lentille).
        dm = np.sqrt((nx + 0.04) ** 2 + (ny + 0.22) ** 2)
        milieu = 0.62 * np.clip(1 - dm / (rayon * 0.80), 0, 1) ** 1.1
        col = col * (1 - milieu)[..., None]
        cercle = 0.55 * np.clip(1 - np.abs(d2 - rayon) / (0.05 + 0.07 * cote), 0, 1) * (0.25 + 0.75 * cote)
        lumiere = haut + 0.30 * (reflet - haut)
        col = col * (1 - cercle[..., None]) + lumiere * cercle[..., None]
        ex, ey = (nx + 0.28) / 0.28, (ny + 0.38) / 0.18
        net = 0.42 * np.clip(1 - np.sqrt(ex * ex + ey * ey), 0, 1) ** 0.6  # le reflet à 42 % d’opacité
        col = col * (1 - net[..., None]) + reflet * net[..., None]
    rgb[s] = col[s]
    couv = (d <= r).astype(float)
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
    sous = np.ascontiguousarray(plein[by0 * 4:by1 * 4, bx0 * 4:bx1 * 4]).copy()
    # Les pixels transparents prennent la couleur du pixel visible le plus proche : sinon leur noir se mélange au
    # bord dans le même bloc BC7 et le bord du rond se déforme (jusqu'à un pixel d'écart, mesuré le 10/12).
    vide = sous[..., 3] == 0
    if vide.any() and not vide.all():
        _, (iy, ix) = distance_transform_edt(vide, return_indices=True)
        sous[vide, :3] = sous[iy[vide], ix[vide], :3]
    neufs = etcpak.compress_bc7(sous.tobytes(), sous.shape[1], sous.shape[0], params)
    n = bx1 - bx0
    for j in range(by1 - by0):
        for i in range(n):
            src = (j * n + i) * 16
            dst = ((by0 + j) * largeur_blocs + bx0 + i) * 16
            blocs[dst:dst + 16] = neufs[src:src + 16]


def traiter(pack, sortie, ident, texture):
    ronds = texture['ronds']
    src = os.path.join(pack, ident + '.dds')
    entete, niveaux = lire_dds(src)
    params = etcpak.BC7CompressBlockParams()
    # Poids linéaires, l'alpha compté quatre fois : le contour du rond reste net et circulaire.
    params.init_linear_weights()
    params.m_weights = [1, 1, 1, 4]
    params.m_perceptual = False
    params.m_uber_level = 4
    lw, lh, blocs = niveaux[0]
    avant = decoder(lw, lh, blocs)
    img = avant.copy()
    for b in texture['vider']:
        vider(img, b)
    boites = list(texture['vider']) + [peindre(img, rond) for rond in ronds]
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
    for ident, texture in RONDS.items():
        traiter(sys.argv[1], sys.argv[2], ident, texture)


if __name__ == '__main__':
    main()
