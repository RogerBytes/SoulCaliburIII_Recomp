# 05 · Boutons et croix HD

## Ce que c'est

Les icônes de boutons du jeu (page `kButtonsPage`, empreinte `86db1d287a442a26`, 128 × 64) et les croix
directionnelles de sa police (page `63c62377d081318b`) remplacées par des boutons HD selon la manette du joueur :
**PlayStation, Xbox ou Switch** (F2 → Game, clé `buttons`, variante pleine `buttons_filled`), ou ceux du jeu.

- **Origine** : *Input Prompts* de Kenney (www.kenney.nl), licence **CC0**. Le site étant inaccessible depuis la
  session de travail, on passe par le miroir GitHub `Maaack/Kenney-Input-Prompts`.
- **Style** : dessus sombre (`#2F2F2F`), symbole et anneau à la couleur du bouton (couleurs Xelu), variantes pleines.

| Manette | Triangle / Y | Rond / B | Croix / A | Carré / X |
|---|---|---|---|---|
| PlayStation | `#49DA7C` | `#E23838` | `#7EABE2` | `#D08ED2` |
| Xbox | `#EEB135` (Y) | `#E33535` (B) | `#87D638` (A) | `#4196F3` (X) |

## 1:1 avec le jeu

Chaque bouton HD remplit sa case exactement comme celui du jeu (même taille, même place, sans marge), quatre fois plus
grand : la page HD fait 512 × 256. Plus aucune compensation (ni agrandissement de 10 %, ni réduction à 75 %). Les cases
du jeu (`CELLS` de `scripts/sc3_buttons.py`), par exemple carré 43..62 × 1..20, triangle 64..83, croix 85..104,
rond 106..125.

Les **croix** sont rangées comme dans la police (à partir de x 68, une case tous les 22 texels, lignes 670 à 693 sur
l'image de 896 de haut), quatre fois plus grandes : le portage lit les texels de la police directement sur la page
HD. 8 variantes : entière, verticale, horizontale, haut, bas, gauche, droite, aucune.

## Les fichiers

| Fichier | Rôle |
|---|---|
| `bozo/buttons/vector/<style>/*.svg` | Les **modèles vectoriels** de chaque bouton et croix (recolorés), gardés dans le dépôt |
| `bozo/buttons/<style>.png`, `<style>_filled.png`, `<style>_dpad.png` | Les pages HD |
| `bozo/buttons/LICENSE.txt` | Licence CC0 de Kenney |
| `scripts/sc3_buttons.py` | Fabrique les pages (et les SVG) depuis les vecteurs de Kenney, avec `rsvg-convert` |
| `scripts/sc3_buttons_embed.py` | Embarque les pages dans `bozo/port/sc3_buttons_art.cpp` |
| `bozo/port/sc3_buttons.cpp` | Charge la page selon la manette |

## Régénérer

```
git clone https://github.com/Maaack/Kenney-Input-Prompts /tmp/kenney
python3 scripts/sc3_buttons.py /tmp/kenney
```

Le script écrit les pages et les SVG, puis embarque les pages dans `sc3_buttons_art.cpp`. Commiter le tout.
