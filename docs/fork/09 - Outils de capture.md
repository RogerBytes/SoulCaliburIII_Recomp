# Soulcalibur III (portage) : outils de capture

Les outils qui servent à repérer et sortir ce que le jeu affiche : textures, relevés 2D, captures d'écran. À compléter
au fur et à mesure.

Les variables `PS2X_…` viennent du moteur (BozoEngine) et marchent pour tout jeu construit dessus. Les variables
`SC3_…` sont propres au portage de Soulcalibur III.

## Les lanceurs (dossier du jeu)

| Fichier | À quoi il sert |
|---|---|
| `Launch.bat` | Jouer normalement. |
| `Triche.bat` | Comme `Detection.bat` (détecteurs, journaux rangés), plus l'onglet Cheats de F2 (depuis le 09/12, **toutes les triches éteintes au lancement**, Triche.bat compris : les cocher dans F2 ; rien quand la manette 2 joue). **Combats** : le combattant de gauche ne perd pas de vie (sa vie : 0x4BB724, +4 et +0xC), celui de droite à 1.0, tombe en un coup (0x4D8EA4, +4 et +0xC) ; un coup reçu à gauche met la droite KO et un ring out de la gauche devient celui de la droite (la sortie à l'adresse du combattant + 0x37CC). **Chronique de l'Épée** (sur la carte) : forteresses ennemies au premier coup, les miennes imprenables, mes unités sans perte de vie, les ennemies au premier coup (adresses : 14 - À faire, Triche). Journal `[sc3:cheat]`. F12 y donne aussi le relevé des dessins (`SC3_2D_DUMP`, `SC3_TRACE_SCENE`), comme `Stats.bat`. |
| `Detection.bat` | Les trois détecteurs (`SC3_DETECT`) : images introuvables (`[sc3:missing]`), textures 2D et 3D sans version HD (`[sc3:nohd]`, images dans `sans_hd`). Jouer normalement, sans F12 ; journal dans `erreur.txt`, rangé à chaque lancement suivant dans `journaux\journal_N.txt` (rien de perdu). Rien de tout ça dans `Launch.bat`. |
| `Stats.bat` | Version de test pour les corrections d'écran : relevés 2D avec F12, textures manquantes écrites dans `textures`, séquence de 40 images, journal dans `erreur.txt`. |
| `Test2D.bat` | Comme `Stats.bat`, sans la séquence d'images ni les statistiques. |
| `TestVideo.bat` | Comme `Test2D.bat`, sans interpolation d'images (`PS2X_FRAME_RATE=game`) : pour regarder les vidéos. |
| `outils/Export.bat` | Exporter **toutes** les textures des packs au démarrage (laisser tourner à l'écran titre, environ 3 minutes). |
| `outils/Dump.bat` | Jouer et écrire les textures affichées dans `dump`. |
| `Surveillance.bat` | Mesures de fluidité en combat (voir « outils de mesure »). |

Les réglages du jeu (langue, filtre anti-scintillement, mip levels, 16:9, boutons, démarrage) sont dans le menu F2,
onglet Game, enregistrés dans `sc3.ini`.

## Les textures

| Variable | Effet |
|---|---|
| `SC3_TEXTURE_DUMP=<dossier>` | Chaque texture décodée par le portage est écrite une fois, en `<empreinte>.png` : le nom attendu dans `texture_pack`. |
| `SC3_TEXTURE_EXPORT=1` | Avec la ligne précédente : toutes les textures des packs sont écrites au démarrage, en arrière-plan (`2d/` interface, `3d/` personnages et arènes). |

- L'empreinte est calculée sur les pixels : elle ne dépend ni de la compilation ni de la langue.
- Les PNG paraissent à moitié transparents dans une visionneuse : la PS2 note l'opacité de 0 à 128 (128 = opaque).
- Certaines textures ne sont fabriquées qu'en jeu (couleurs de costume, page avec une autre palette) : `Dump.bat`,
  puis jouer, pour les ajouter.
- Certaines polices ont échappé à l'export : voir le dictionnaire des textures, section 4.

## Les captures d'écran (moteur)

| Touche / variable | Effet |
|---|---|
| F12 | Capture de l'image (`PS2X_SCREENSHOT_DIR`, sinon `screenshots` du dossier du portage). Avec `SC3_2D_DUMP`, écrit aussi le relevé 2D de cette image. |
| F8 + `PS2X_CAPTURE_SEQUENCE=<n>` | `n` images de suite en `seq<k>_<i>.png`, avec `seq<k>.txt` (heure et image du jeu de chacune), dans `PS2X_CAPTURE_SEQUENCE_DIR`. Pour attraper un saut qui ne dure qu'une image. |
| F9 | Rafale on/off, dix captures par seconde. |
| `PS2X_CAPTURE_DIR` + `PS2X_CAPTURE_INTERVAL=<s>` | Une capture toutes les `s` secondes. |

Ne jamais utiliser F5, F6 ou F7 comme touches de test : elles servent aux sauvegardes d'état du moteur. F12 fait
scintiller l'écran : le moins possible.

## Les relevés 2D (portage)

| Variable / touche | Effet |
|---|---|
| `SC3_2D_DUMP=1` | F10 ou F12 : relevé de tous les éléments 2D de l'image dans le journal (`[sc3:2ddump]` : position d'origine, règle appliquée `rule N`, position finale, empreinte `id` de la texture ; ligne `corners` pour les aplats de couleur). |
| `[sc3:jump]` (avec `SC3_2D_DUMP`) | Détecteur de sauts : un élément 2D qui bouge pendant les 300 premières images d'un écran. |
| `SC3_TRACE_SCENE=1` | Écrit chaque changement d'écran (numéro de scène) dans le journal. |
| F3 (avec `SC3_2D_DUMP`) | Cache le type de pièce 3D suivant, pour trouver laquelle fait un défaut. |
| F4 (avec `SC3_2D_DUMP`) | Cache la texture suivante du ciel et du décor lointain. |
| `SC3_LEAF=<nom>` | Chaque lecture de ce fichier du jeu : où elle va et ce qu'elle couvre. |
| `[sc3:missing]` (avec `Detection.bat`, sans F12) | Chaque image (page de texture) que le jeu demande et que le portage ne trouve pas : le dessin qui la lisait est laissé de côté, sans rien à l'écran. Une ligne par page et par écran : la page (`tbp`, `tbw`, `psm`, taille `tw`/`th`), l'écran (`scene`), la forme dessinée et sa place. C'est ainsi qu'on trouve un effet du jeu qui manque sans le savoir (l'onde de choc du KO lisait une copie de l'image à `tbp 0x1180` que le portage ne faisait pas). Méthode : jouer avec `Detection.bat`, puis Claude lit les lignes `[sc3:missing]` d'`erreur.txt`. |
| `[sc3:missing] 3d` (avec `Detection.bat`, sans F12) | La même chose pour la 3D : chaque morceau d'un modèle (décor, personnage, effet) laissé de côté parce que sa texture est introuvable, une ligne par texture et par écran (`tex0`, taille, routine, modèle). |
| `[sc3:nohd]` (avec `Detection.bat`, sans F12) | Chaque texture 2D (`2d`), 3D (`3d`) ou morceau découpé d'une texture (`autres`) que le portage décode pour le jeu et qui n'a pas de remplacement dans le dossier du pack de textures (pas upscalée) : une ligne par texture (son identité, sa taille, l'écran où elle est apparue la première fois), et l'image écrite dans `sans_hd/2d`, `sans_hd/3d` ou `sans_hd/autres`, prête pour l'upscale. Rien n'est noté si le pack de textures n'est pas activé. Les textures déjà dans `sans_hd` (sessions précédentes) ne sont plus notées : chaque journal ne liste que les nouveautés de sa session. |
| `dropped (no texture)` (avec F12) | Le même dessin laissé de côté, dans le relevé 2D de l'image. |

Méthode de travail : lancer `Stats.bat`, faire un F12 sur chaque écran à corriger en notant l'objet en cause, puis
Claude lit `erreur.txt` et les captures dans `captures`. Toutes les corrections partent dans un seul build.

## Les vidéos

| Outil | Effet |
|---|---|
| `scripts/sc3_movies_extract.py <ISO> <dossier>` | Sort les 22 vidéos de `MOVIE.AFS` (voir « vidéos HD »). |
| Journal `[sc3:movies]` | Chaque vidéo jouée : son numéro, son empreinte, le fichier HD utilisé, sa taille, son nombre d'images. |

## Robot.bat (09/12)

Le jeu se joue tout seul : `robot_menus.txt` donne les boutons image par image (`image:BOUTON/images`, séparés par
des virgules ; START, CROSS, CIRCLE, SQUARE, TRIANGLE, UP, DOWN, LEFT, RIGHT, L1, R1…). Il joue sur une copie de la
carte mémoire (`robot_cartes`, refaite à chaque lancement depuis `resurrected-arcade-edition`) : la vraie sauvegarde
n'est jamais touchée. Détection et relevé des places des polices (`[sc3:place]`) et des écrans (`[sc3:scene]`) actifs.
La manette est ignorée pendant qu'il joue ; fermer le jeu à la fin. Le premier parcours est à calibrer sur son journal.

### Le test de non-régression (09/12)

`Robot.bat` joue en mode déterministe (`PS2X_DETERMINISTIC=1` : les mêmes images d'un passage à l'autre) et capture
une image toutes les 15 s de son parcours dans `robot_captures\derniere` ; celles du passage d'avant passent dans
`robot_captures\precedente`. `outils/sc3_regression.py` les compare (l'écart moyen de chaque paire, les pixels
changés) : `robot_captures/regression.txt` et `regression.png` (les plus changées : avant, après, changé en rouge).
Après chaque compilation, un passage du robot dit ce qui a bougé ailleurs que là où on a corrigé.

```bash
cd ~/Games/soul-calibur-3/drive_c/Games/"SC3 RAE 03" && ~/upscale-ia/bin/python outils/sc3_regression.py robot_captures
```

### L'onglet Debug de F2 (09/12, remplace l'onglet Detection)

Sans lanceur spécial, depuis `Launch.bat` ou Lutris : deux cases, **actives tout de suite** (sans relancer) et gardées
pour les lancements suivants (`debug.ini`, dossier utilisateur). Décochées, elles ne coûtent rien (un drapeau testé) :
- **Measures (as Banc.bat)** : les mesures du banc dans le journal (`PS2X_FRAME_STATS`, `SC3_TRACE_SCENE`,
  `SC3_FIGHT_TRACE`, `SC3_AUDIO_STATS`, `SC3_SLOW_FRAME_MS=18`, `BOZO_LATENCY`). Légères.
- **Texture detection (as Detection.bat)** : les détecteurs (`SC3_DETECT`, images dans `sans_hd` à côté du jeu). Ralentit
  le jeu : jamais avec les mesures. Les textures déjà à l'écran quand on la coche ne sont vues qu'au prochain chargement.

Trois autres cases, actives tout de suite elles aussi (`debug.ini`) :
- **Relevé des dessins sur F12 (as Stats.bat)** : `SC3_2D_DUMP`, F12 (ou F10) écrit aussi dans le journal chaque dessin
  2D et morceau 3D de son image et de la suivante ; F3 et F4 cachent un genre de morceau 3D (tests).
- **Textures absentes de l'export (as Stats.bat)** : `SC3_TEXTURE_DUMP`, chaque texture que le jeu décode et que le
  dossier `textures` (l'export, à côté du jeu) n'a pas y est écrite, prête pour le prochain upscale.
- **Captures F12 dans le dossier `captures` du jeu** : `PS2X_SCREENSHOT_DIR` (décochée : `screenshots` du dossier
  utilisateur).

**Où tout s'écrit (09/12)** : rien à côté du jeu. Dans le dossier utilisateur (`AppData/Roaming/SoulCaliburIII_Recomp`) :
`logs/` (les journaux de toute partie, pour tout le monde), `screenshots/` (F12) et `debug/` : `no_hd` (la détection,
l'ancien `sans_hd`), `dump` (les textures que le jeu décode), `captures` (F12, case cochée), `banc` (Banc.bat :
`banc_N.txt` ; Determinisme.bat, DeterminismeCombat.bat : `determinisme_N.txt`, `combat_N.txt`, leurs captures ;
Enregistrer.bat : `enregistrement.txt` et son journal ; Robot.bat : `robot.txt`, `robot_captures` ; la copie de la carte :
`cartes`). Export.bat écrit toujours l'export dans `textures` à côté du jeu (la matière première du pack, pas du débogage) ;
son journal : `logs/`. `sc3_verification.py` lit le match dans `debug/banc` (ou à côté du jeu, l'ancienne place).

Avec l'onglet, ces .bat ne servent plus : Detection, Triche (les triches sont dans l'onglet Cheats), Stats, Test2D,
TestVideo (`PS2X_FRAME_RATE=game` : le réglage « frame rate » de l'onglet Video), Surveillance (ses `SC3_TIMER` et
`SC3_WATCH` servaient à une enquête close) et FonduVanilla (un test ponctuel).

L'onglet montre aussi les compteurs de la détection en direct (rouge : il y en a ; vert :
aucune), et le dossier des journaux (bouton pour copier son chemin). Le journal de la session est
`logs/SoulCaliburIII_Recomp.log` (les deux d'avant : `.1.log`, `.2.log`), quel que soit le lanceur. Un lanceur qui pose
lui-même ces variables (Banc.bat, Detection.bat…) les allume au lancement ; l'onglet peut ensuite les couper. Restent en .bat ce qui enchaîne des lancements tout seul :
le banc, le déterminisme, l'enregistrement d'un match.
