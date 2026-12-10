# Soulcalibur III (portage) : dictionnaire des textures

Les textures du jeu identifiées une à une : celles retouchées à la main, celles traitées à part, celles qui manquent au
pack. Le nom d'une texture est l'empreinte de ses pixels (16 chiffres hexadécimaux, nom du fichier dans `textures` et
`texture_pack`) : il ne dépend ni de la compilation ni de la langue.

À compléter à chaque texture identifiée ou modifiée.

## 1. Retouchées à la main (après l'upscale)

Version upscalée corrigée à la main, puis remise dans `texture_pack` à la place de celle de l'IA.

| Texture | Ce que c'est | Taille HD | Retouche |
|---|---|---|---|
| `86db1d287a442a26` | Page des icônes de boutons PS2 (▶, ■, △ ○ ✕ □, R1, R2, L1, L2, R3, L3, sticks R et L, croix) | 512 × 256 | corrigée à la main (détail de la retouche non retrouvé) |
| `f8ee1bc78d819edf` | Cadre ornemental fin en haut de l'écran de combat, avec deux petites perles | 1536 × 128 | corrigée à la main (détail non retrouvé) |
| `fe3870246d82ebd8` | Petit rond orange cerclé d'or (marque ronde) | 64 × 64 | corrigée à la main (détail non retrouvé) |
| `8cec30bd92fa7140` | Page de la grande police des titres (A, B, C…) : son gros point « · », qui sert aussi de repère des arènes sur la carte de la sélection d'arène | 2048 × 3584 | 6 déc. 2026 : le point, devenu un octogone irrégulier à l'upscale, redessiné en vrai cercle (contour sombre de 4 px, moitié haute-gauche claire, moitié basse-droite grise) aux pixels x 272..342, y 1720..1790. Original et version retouchée dans `tools/retouched/` |

### Les ronds redessinés par programme (10/12)

Les retouches à la main de `fe3870246d82ebd8`, `f8ee1bc78d819edf` et `8cec30bd92fa7140` avaient été perdues le 09/12 (le
pack régénéré en DDS depuis les PNG de l'IA). Elles sont refaites par `tools/sc3_markers.py` (sphères ombrées, anneau,
bord adouci, au pixel près, seuls les blocs BC7 touchés recompressés à chaque niveau) et gardées dans
`tools/retouched/markers/` (avec `sheet.png`, avant/après). Repérées au relevé F12 du 10/12 :
- `fe3870246d82ebd8` : les points de la sélection d'arme (rangée de ronds orange sous l'arme) ;
- `f8ee1bc78d819edf` : les ronds des rounds en combat (les deux perles du cadre du haut : violette = round gagné,
  grise = non) ;
- `8cec30bd92fa7140` : les repères des arènes sur la carte (le gros point de la police des titres ; la retouche plate du
  6 déc. dans `tools/retouched/`, la sphère du 10 déc. dans `tools/retouched/markers/`).

**Dessinés par le jeu (10/12)** : avec les polices modernes, le portage dessine lui-même ces trois ronds
(`bozo/port/sc3_markers.cpp`, le même dessin que `sc3_markers.py`, validé en jeu par Harry) à la place de la texture du jeu
ou du pack : ils ne dépendent plus du pack ni de l'upscale. Le style retenu :
- sélection d'arme : fin contour noir (1,0), anneau kaki plat, fin cercle sombre, bille orange éclairée d'en haut avec un reflet doux (le look du
  jeu d'origine, capture du 04/12) ;
- rounds : fin contour noir (1,5), écrin gris uni (#A0A8AE), gemme en verre qui fait loupe (cercle de lumière plus marqué
  en bas à droite, verre sombre entre lui et l'écrin, un peu de noir au milieu, reflet net en haut à gauche à 42 %) ;
- carte des arènes : bille grise dans un cercle sombre (le « · » des titres, plus remplacé par la police moderne : il
  dessinait un octogone à encoche).

Sans les polices modernes, c'est le pack qui compte : recopier `tools/retouched/markers/*.dds` dans `texture_pack` après
toute régénération (ou relancer `sc3_markers.py`, qui garde aussi le bord net à la compression BC7 : couleur des pixels
transparents prolongée, alpha pesé 4 fois).

## 2. Examinées, sans retouche retrouvée

Sorties du pack pour être regardées ; aucune version corrigée retrouvée.

| Texture | Ce que c'est | Taille HD |
|---|---|---|
| `06994fa6a79040d6` | Jauge ronde jaune (disque avec une encoche en haut) | 512 × 512 |
| `8ca7d41c6f2b7e13` | Jauge ronde verte, même forme | 512 × 512 |
| `b33542778d294ee6` | Jauge ronde rose, même forme | 512 × 512 |
| `ba8391cb0e1abbfb` | Jauge ronde orange, même forme | 512 × 512 |

## 3. Polices upscalées avec 4x-AnimeSharp

Le reste du pack est fait avec 4x-UltraSharp ; ces quatre polices le sont avec 4x-AnimeSharp, plus net sur les lettres
(méthode : « Soulcalibur III - textures HD.md », section 5 bis).

| Texture | Ce que c'est |
|---|---|
| `467ef047e092d047` | police |
| `f440726d42c00f32` | police |
| `3698a3dcb0ccf890` | police |
| `8b78e804f1898892` | police |

## 4. Absentes du pack (à exporter et upscaler plus tard)

Le filtre d'export de base ne les a pas sorties : elles s'affichent en définition d'origine. Ce sont surtout des
variantes de couleur d'une même police.

| Texture | Ce que c'est | Où elle se voit |
|---|---|---|
| `ada977b274bfeb3d` | Police orange (planche complète : majuscules, minuscules, chiffres, logo namco, icônes) | « Match suivant » |
| `8b6c93440dc3b7f8` | Police rouge | aussi le « J1 » du tournoi |
| `c37de5e371b2b857` | Police bleue | écran Bonus de la compétition |
| `16b87225481d636f` | Police d'icônes bleue | ligue |
| `1df07b0e99f6f6b5` | Police verte | |
| `af97374ad66dfabe` | Police jaune | « Évaluation » (résultat de la Chronique) |
| `bff9a978736163dc` | Page des petits portraits | à côté des barres de vie en combat ; essayer d'en retrouver tous les portraits |

## 5. Interface replacée ou redimensionnée par le portage (16:9)

Textures que le portage dessine autrement que le jeu en 16:9. Empreinte (`id`) = nom du fichier ; clé (`tex`) = ce que
le code du portage reconnaît (`sc3_material.cpp`, `wideRules`).

| Texture (id) | Clé (tex) | Ce que c'est | Ce qu'on lui fait |
|---|---|---|---|
| `8fa4f469cb0df5a0` | `000027c4400877d0` | Carte du monde de la sélection d'arène (560 × 240 dans le jeu) | Étirée sur toute la largeur, comme avant le passage aux proportions d'origine (demande de Harry, 6 déc. 2026) |
| `8cec30bd92fa7140` | `001340efdc000900` | Repères des arènes sur cette carte (le gros point de la police des titres) | Gardent leur place sur la carte étirée, rendus ronds : rétrécis autour de leur centre puis élargis de 11 % (le jeu affiche la case du point plus étroite que haute : 40 × 45 px mesurés sans cela) ; leur dessin redessiné rond dans le pack (section 1). Validé le 6 déc. 2026 |
| `2a450a76f36b70d3` | `000027b790087710` | Ornement du mur bleu des sélections (ailes et gemme rouge au milieu) | Forme d'origine rendue, centré (il était laissé étiré sur toute la largeur) |
| `c8f84409723f52bc` (lettres), `467ef047e092d047` (ombres) | `001340eff8000900`, `001340eff0000900` | Noms des combattants, sélection de personnage (profondeur 13359974) et écran VS | Chaque nom centré au quart de son côté, ombres comprises ; un nom très long reste dans l'écran |
| `c8f84409723f52bc` | `001340eff8000900` | Bandeau défilant du Tournoi mondial (rounds et arènes, y 92) | Chaque mot défile sur toute la largeur, lettres aux bonnes proportions : plus de saut au bord |
| (police des infos) | profondeur 16153014 | Démonstration des coups : nom du coup, boutons et commande dans le cadre du haut | Laissés dans leur cadre (le portage les prenait pour la liste des coups et les descendait) ; ligne du haut 2 plus bas, commande 2 plus haut et alignée sur le nom |
| `63c62377d081318b` | `001340efc0000900` | Page des boutons : lettres cerclées (H, A, M, B…), boutons allongés (AP, SP…), carrés A/B/K et flèches de direction | Dans les cartes de la liste des coups et le cadre de la démonstration : élargis de 7 % autour de leur centre (ronds ; ils ressortaient 60 × 64 px) |
| (cartes de la liste des coups) | profondeur 16153014 | Nom du coup, lettre cerclée à droite, commande en bas de chaque carte | Ligne du haut 3 plus bas, commande 3 plus haut et alignée sur le nom (14 plus à droite) |
| `63c62377d081318b`, `86db1d287a442a26` | profondeur 15990420 | Démonstration des coups : ligne d'aide (Activer / Désactiver les infos, Retour) | Descendue à la hauteur habituelle de l'aide (le jeu ne dessine pas de bandeau ici) |
| `05559e625a3a3d14` | `001315b8a0008990` | Boîte de dialogue de la Chronique | 60 unités plus large à gauche (deux fois 30, 6 déc. 2026) ; ses lignes partent de son bord gauche (28 unités de retrait) au lieu d'être calées à droite : plus de réplique qui déborde |
| `0dfa5e53e194d0ec` | `001315b200008910` | Cadre rond de la Chronique (portrait du dialogue, blason de la fiche d'unité), et ce qu'il contient (portrait `0012ebc0b8000180`, blason `d186c0cca6ddff06` / `001180c0b8000180`) | Élargis de 7 % autour du centre du cadre : ronds (ils ressortaient ovales, 267 × 288 px) |
| `2fea7079529a7bbe`, `05559e625a3a3d14` | `001315b390008950`, `001315b8a0008990` | Fiche d'unité de la Chronique : cartouche du nom et boîte des caractéristiques (FOR, VIT, AGI) | Resserrées de 20 % depuis le bord droit du cadre rond, textes rapprochés d'autant (lettres inchangées) ; boutons L1 / R1 (`86db1d287a442a26`) à leur largeur d'origine + 7 %, flèches suivent |
| `46062a2ebdbceca1` | `001144b700000180` | Carte de l'épisode (image 4:3 de 320 × 224) : fiche d'unité de la Chronique et écran de chargement avant combat | Remise en 4:3 d'après sa hauteur (le jeu la rétrécit pour le 16:9) : bord gauche gardé sur la fiche, centrée au chargement ; marques, chiffres et soldats déplacés avec elle, forme gardée ; au chargement, les deux bannières écartées d'autant |
| `494e2ee9a6cd862e` | `001159bc40000180` | Mini-carte du terrain (même image, texture 140 × 120) | Remise en 4:3 d'après sa hauteur, bord droit gardé ; ses marques suivent |
| `4b5e3e7d23d0f740`, `aa20f8d6e698d32c`, `7fdc89154fd92f85` | `001315bc…`, `001315bd…` | Icônes à gauche des noms dans la liste des unités | Carrées, aussi hautes que leur barre, bord droit gardé contre elle |
| `4d3e93ef43122404` | `001315c0d0031d00` | Sélecteur du terrain (ses quatre coins bleus) | Chaque coin carré ; les colonnes rapprochées pour que l'ensemble soit carré |
| `e189c6559f05639c` | `001315c10c031e40` | Points orange de l'itinéraire tracé sur le terrain (Chronique) | Replacés comme le sélecteur (le jeu les resserre vers le milieu pour le 16:9) : ils suivent les chemins ; taille inchangée |
| (marques de l'écran de chargement) | sans texture | Carrés et triangles sur la carte de l'écran de chargement | Largeur rendue (le jeu les rétrécit pour le 16:9) ; les deux noms sous la carte suivent ses bords |
| (écran entier, profondeur < 2 850 000) | `000070…` | Création de personnage : cadre du personnage, tableau des pièces, ses barres et cadres | Mise en page du jeu pour le 16:9 (vanilla, sur toute la largeur), demande de Harry du 6 déc. 2026 ; textes à leur place, lettres aux bonnes proportions depuis le début de leur ligne |
| `050158387d216450`, `a6607247f5958629`, `87eef973f9705d42`, `d85d2a7b7672ba74`, `2e060c772c81d067`, `6dddfccd7ca3a8d2` (repères), `d3f54b80eaee994f`, `52a303ac057682ec` | `000070b7…`, `000070b998001bc0`, `000070bad0001c80`, `000070c4…` | Création : blasons des onglets, halo de l'onglet choisi, repères et + / − de la jauge | Ronds : rétrécis autour de leur centre |
| `63c62377d081318b`, `86db1d287a442a26` | `001340efc0000900`, `001341d718000180` | Création : flèches et L1 / R1 du tableau | À l'intérieur du tableau, juste dans son cadre ; L1 / R1 à leur largeur d'origine + 7 % ; la bande d'aide n'est pas touchée |
| `1bea0da86019a561` + police des menus + traits | `000070b930001b40`, `001340efc0000900` | Création : liste des pièces (noms, valeurs, traits, barre de la ligne choisie) | Resserrée et centrée entre L1 et R1 (ses traits de x 280 à 600 au lieu de 256 à 620), 3 plus bas (les blasons agrandis touchaient la première ligne), lettres aux bonnes proportions ; la sous-liste (parchemin) n'est pas touchée |
| `80804a6fe9ec9b12` + remplissage sans texture | `000070b9b8001c00` | Création, pages des couleurs : rectangles de couleur (cadre et fond) ; portrait du visage `64a9d5ce0e52b920`, son numéro, le nom de la voix | Rectangles : bord gauche avec les valeurs, bord droit à la fin des traits (plus sous R1) ; portrait, numéro et voix décalés avec leur bord gauche |
| `fa61df03248f08d5` | `00001faf30001240` | Création : barre de défilement de la sous-liste | À sa place de la mise en page vanilla (au bord droit du parchemin), rétrécie autour de son milieu |
| `050158387d216450`, `a6607247f5958629`, `87eef973f9705d42`, `d85d2a7b7672ba74`, `2e060c772c81d067` | `000070b7…`, `000070b998001bc0` | Création : blasons des onglets et halo de l'onglet choisi | Ronds et agrandis de 25 % |
| (police des menus) | profondeur de la fenêtre | Menu Unité ouvert sur la fiche d'unité (FERMER…) | Ses mots ne sont plus pris pour ceux de la fiche : centrés |

## 6. Vidéos HD

Pas des textures, mais rangées au même endroit : `movie_pack`, à côté de `texture_pack`. Les 22 vidéos de
`MOVIE.AFS`, nommées `<numéro>_<empreinte>.mp4`.

| Vidéos | Ce que c'est | Upscale |
|---|---|---|
| `00` à `07` | Grandes vidéos plein écran (640 × 448 → 1440 × 1080) ; `00` = intro | Real-ESRGAN realesr-animevideov3 |
| `08` à `21` | Aperçus animés du menu des modes (256 × 384 → 1024 × 1536 ; `08` : 128 × 192 → 512 × 768), image en haut, transparence en bas | Real-ESRGAN realesr-animevideov3 sur l'image (d'abord fait avec realesrgan-x4plus, refait le 6 déc. 2026), agrandissement simple sur la transparence |

Les vidéos d'origine (`.sfd`) sont gardées dans `~/sc3-movies` : c'est la base pour tout nouvel upscale.
