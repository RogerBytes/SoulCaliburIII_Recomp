# 02 · Compiler et installer

## Où ça se passe

- **Compilation** : la VM Windows, terminal MSYS2. Le clone est `C:\sc3\recomp-v2` (branche `rae-support`), le kit
  de compilation `C:\sc3\kit2` (avec le FFmpeg qui lit le H.264 des films HD), le dossier de compilation
  `C:\sc3\build-rae03`.
- **ISO** : `SoulCalibur III Arcade Edition PS2 PAL v0.3.iso` sur le Bureau de la VM. **Ce chemin exact** : un autre
  chemin fait tout reconvertir, textures comprises.
- **Jeu** : le préfixe Lutris `~/Games/soul-calibur-3`, dossier unique du jeu `drive_c/Games/SC3 RAE 03`. Une mise à
  jour = remplacer `sc3.exe` (et les packs quand la compilation les a refaits : voir sous le bloc). `built_from.ini` donne le commit dont il vient. Un dossier de test à part
  existe : `drive_c/Games/SC3 TEST`.
- **Jeu sous Proton** : c'est la version Windows qui est jouée et testée (cible stable, celle des joueurs). La version
  Linux native est à recompiler de temps en temps pour vérifier qu'elle compile encore.

## Le bloc de compilation (VM, MSYS2)

```
cd /c/sc3/recomp-v2 && git fetch origin && git checkout -f rae-support && git reset --hard origin/rae-support && bash scripts/fork_build.sh
```

La ligne met la branche à jour, puis le script `scripts/fork_build.sh` fait le reste : les correctifs du moteur appliqués (chacun une
seule fois), puis la compilation. Ce qu'il contient (pour mémoire) :

```
cd /c/sc3/recomp-v2 && git fetch origin && git checkout rae-support && git reset --hard origin/rae-support
cp -r patches/fight-trace/BozoEngine/. BozoEngine/
git apply --reverse --check patches/bozoengine-quit-button.patch 2>/dev/null || git apply patches/bozoengine-quit-button.patch
git apply --reverse --check patches/bozoengine-upscale-pack.patch 2>/dev/null || git apply --reverse --check patches/bozoengine-video-options.patch 2>/dev/null || git apply patches/bozoengine-video-options.patch
git apply --reverse --check patches/bozoengine-recolour.patch 2>/dev/null || git apply patches/bozoengine-recolour.patch
git apply --reverse --check patches/bozoengine-state-dump.patch 2>/dev/null || { git apply --reverse --check patches/bozoengine-determinism.patch 2>/dev/null || { git apply --reverse --check patches/bozoengine-measures.patch 2>/dev/null || git apply patches/bozoengine-measures.patch; git apply patches/bozoengine-determinism.patch; }; git apply patches/bozoengine-state-dump.patch; }
git apply --reverse --check patches/bozoengine-speed.patch 2>/dev/null || git apply patches/bozoengine-speed.patch
git apply --reverse --check patches/bozoengine-reverb.patch 2>/dev/null || git apply patches/bozoengine-reverb.patch
git apply --reverse --check patches/bozoengine-state-reference.patch 2>/dev/null || git apply patches/bozoengine-state-reference.patch
git apply --reverse --check patches/bozoengine-live-debug.patch 2>/dev/null || git apply patches/bozoengine-live-debug.patch
git apply --reverse --check patches/bozoengine-log-sink.patch 2>/dev/null || git apply patches/bozoengine-log-sink.patch
git apply --reverse --check patches/bozoengine-upscale-pack.patch 2>/dev/null || git apply patches/bozoengine-upscale-pack.patch
git apply --reverse --check patches/bozoengine-scratchpad.patch 2>/dev/null || git apply patches/bozoengine-scratchpad.patch
git apply --reverse --check patches/bozoengine-call-cache.patch 2>/dev/null || git apply patches/bozoengine-call-cache.patch
git apply --reverse --check patches/bozoengine-restrict.patch 2>/dev/null || git apply patches/bozoengine-restrict.patch
git show ce1d054:patches/bozoengine-low-latency.patch > /tmp/ll.patch && { git apply --reverse --check /tmp/ll.patch 2>/dev/null && git apply --reverse /tmp/ll.patch; true; }
git apply --reverse --check patches/bozoengine-press-latency.patch 2>/dev/null || git apply patches/bozoengine-press-latency.patch
git show e161004:patches/bozoengine-vsync-option.patch > /tmp/vs1.patch && { git apply --reverse --check /tmp/vs1.patch 2>/dev/null && git apply --reverse /tmp/vs1.patch; true; }
git apply --reverse --check patches/bozoengine-vsync-option.patch 2>/dev/null || git apply patches/bozoengine-vsync-option.patch
git apply --reverse --check patches/bozoengine-music-trace.patch 2>/dev/null || git apply patches/bozoengine-music-trace.patch
git apply --reverse --check patches/bozoengine-heap-end.patch 2>/dev/null || git apply patches/bozoengine-heap-end.patch
git show ec8646f:patches/bozoengine-memory-cards.patch > /tmp/mc1.patch && { git apply --reverse --check /tmp/mc1.patch 2>/dev/null && git apply --reverse /tmp/mc1.patch; true; }
git show bb9d6b0:patches/bozoengine-memory-cards.patch > /tmp/mc2.patch && { git apply --reverse --check /tmp/mc2.patch 2>/dev/null && git apply --reverse /tmp/mc2.patch; true; }
git apply --reverse --check patches/bozoengine-memory-cards.patch 2>/dev/null || git apply patches/bozoengine-memory-cards.patch
ISO="/c/Users/harry/Desktop/SoulCalibur III Arcade Edition PS2 PAL v0.3.iso"
python scripts/sc3_build.py --kit C:/sc3/kit2 --disc "$ISO" --out C:/sc3/build-rae03
```

Puis copier le nouveau `sc3.exe` dans `SC3 RAE 03` (et, quand le pack 3D a été refait, `packs\sc3_textures.pack` et `packs\sc3_textures.keys` de `C:\sc3\build-rae03\SC3\packs` dans `SC3 RAE 03\packs`).

## Les correctifs du moteur (`patches/`)

Appliqués au BozoEngine récupéré à la compilation, en attendant qu'ils soient dans le moteur :

| Correctif | Effet |
|---|---|
| `fight-trace/` | Les mesures en combat (diagnostic, voir 10), copiées dans `BozoEngine/` |
| `bozoengine-quit-button.patch` | Un bouton Quitter dans le menu F2 |
| `bozoengine-video-options.patch` | Un portage peut ajouter ses options dans l'onglet Vidéo (ex. « HD movies ») |
| `bozoengine-cursor-hide.patch` | Le curseur caché en jeu |
| `bozoengine-dds-textures.patch` | Le pack de textures HD en DDS |
| `bozoengine-mapped-packs.patch` | Les packs lus en mémoire projetée |
| `bozoengine-determinism.patch` | `BOZO_STATE_HASH=<n>` : une empreinte de l'état du jeu toutes les n images (`[state] hash`), la preuve du déterminisme (`Determinism.bat`) ; par-dessus `-measures` (une seule ligne du bloc pour les deux) |
| `bozoengine-speed.patch` | Vitesse : le CRC-32 des feuilles chargées huit octets à la fois (une saccade d'environ 17 ms à chaque chargement, ramenée à 4 ms), la liste des images chargées sans celles qu'une nouvelle recouvre (elle grandissait toute la session, et chaque recherche la parcourait) |
| `bozoengine-reverb.patch` | Son : la réverbération calculée sur 64 bits — un son fort dans l'écho dépassait 32 bits, le signe s'inversait, un claquement ; il est maintenant écrêté comme sur la console. Le correctif lui-même est dans `patches/fight-trace/BozoEngine/runtime/audio/mixer.cpp` (copié à chaque compilation) ; le patch ne garde que le test audio du moteur (empreinte mise à jour : 91 cas de dépassement dans son scénario, seuls à changer) |
| `bozoengine-state-dump.patch` | Test du déterminisme : `BOZO_STATE_DUMP=<image>`, l'état du jeu écrit tel quel à cette image (comparer deux passages octet par octet). Après `bozoengine-determinism.patch` |
| `bozoengine-state-reference.patch` | Test du déterminisme sur un autre PC : `BOZO_STATE_REFERENCE=<fichier>`, chaque empreinte du passage comparée à celles d'une partie de référence ; à la fin, une ligne `[state] reference: OK …` ou l'image où ils se séparent (le jeu fait le verdict lui-même : rien d'autre à installer, Windows comme Wine). Après `bozoengine-state-dump.patch` |
| `bozoengine-live-debug.patch` | L'onglet Debug de F2 en direct : la mesure de réactivité (`[latency]`) suit `bozo/app/live_debug.h` (dans le calque `fight-trace`, avec `frame_pacer.h` et `audio_device.cpp` pour `[frame]` et `[audio]`). Après `bozoengine-state-reference.patch` |
| `bozoengine-upscale-pack.patch` | Onglet Video : « Texture upscaling » coupé et grisé quand un pack de textures est actif, si le portage le demande (`ui::setUpscaleOffWithTexturePack`, SC3 : oui, son pack a tout en HD). Après `bozoengine-live-debug.patch` |
| `bozoengine-scratchpad.patch` | Le scratchpad de la PS2 lu et écrit sans détour (environ 1 ms de moins par image en combat, deux fois moins de coupures du son). Remis le 10/12 : `DeterminismFight.bat` identique avec et sans lui (116 empreintes sur 116, mêmes écrans, même combat) |
| `bozoengine-call-cache.patch` | Les appels du jeu par pointeur de fonction gardent leur cible dans un petit cache (au lieu de la chercher à chaque appel dans deux tables). En essai depuis le 10/12 : à garder si `DeterminismFight.bat` est identique à la référence et si les mesures en combat le montrent utile ; sinon le retirer du bloc et `git apply --reverse patches/bozoengine-call-cache.patch` dans la VM |
| `bozoengine-log-sink.patch` | La ligne `[latency]` du moteur écrite par `bozo::app::debug::print` (live_debug.h, dans `fight-trace`) : comme `[frame]` et `[audio]`, elle passe par le fil du journal du portage au lieu d'écrire sur stderr depuis le fil du jeu (une image de ~17 ms de plus toutes les 2 s, 10/12) |
| `bozoengine-restrict.patch` | Le traducteur écrit les fonctions traduites avec `R5900Context *__restrict ctx` : le compilateur garde les registres de la PS2 dans ceux du PC entre deux écritures du jeu en mémoire (étape 3a du plan 16). Gardé le 10/12 : déterminisme identique à l'enregistrement, code du jeu ~0,3 à 0,5 ms plus rapide en combat |
| `bozoengine-press-latency.patch` | La latence de l'appui à l'image (avec Measures, ligne `[latency] press to picture`) : l'appui vu par la fenêtre (à l'heure de l'événement), la première lecture de la manette par le jeu qui le voit, la fin de cette image, son premier affichage (window.cpp, pad.cpp, free_host.cpp ; les compteurs dans `live_debug.h`, `fight-trace`). Ne change rien au jeu |
| `bozoengine-vsync-option.patch` | Case **VSync** de l'onglet Video de F2 (`vsync` dans `video.ini`, `PS2X_VSYNC`), appliquée avec Apply, sans relancer : coupée, le jeu n'attend plus lui-même le rafraîchissement de l'écran, le compositeur du bureau synchronise seul (sous Linux, une attente de moins). `--no-vsync` la coupe toujours. **Coupée par défaut sous Linux** (natif, ou sous Wine/Proton), activée ailleurs ; `video.ini` ne l'écrit que si elle diffère de ce défaut. Pour tous les jeux du moteur : pull request à proposer (10/12) |
| `bozoengine-music-trace.patch` | Pour la surveillance des bugs (doc 10) : la trace du son note aussi chaque morceau lu par un flux du pilote son (`snd989.cpp`), et un indicateur de niveau garde le plus fort échantillon écrit par le mélangeur depuis la dernière lecture, pour tout le son et pour la musique seule (l'entrée PCM des cœurs, par laquelle SC3 joue sa musique) (`mixer.cpp`, `trace.h`). Ne change rien au jeu |
| `bozoengine-heap-end.patch` | Le correctif du tas proposé au moteur (BozoEngine#260, branche `runtime/heap-below-stack`) : le tas de `malloc` s'arrête au bas de la pile du fil principal, comme sur la console, au lieu de la fin de la mémoire (`libraries.cpp`, `dispatcher.cpp`). Change le démarrage du jeu dès sa mesure de la mémoire libre (comme sur la console) : à retirer quand le moteur l'aura |
| `bozoengine-memory-cards.patch` | L'onglet **Memory cards** de F2 proposé au moteur (branche `tools/ps2-memcard` du fork du moteur, réponse à SoulCaliburIII_Recomp#111) : les sauvegardes des deux cartes du portage, importées depuis un fichier de carte PS2 (`.ps2`, ceux de PCSX2) ou exportées vers lui, les fichiers choisis dans les fenêtres du système. L'import ferme le jeu puis copie les sauvegardes (l'ancienne gardée dans `mc0.backup-<date>`) ; l'export ajoute les sauvegardes à une carte existante en gardant les autres jeux (copie `.bak` avant). Ici avec les boutons d'ImGui (le moteur 0.7.52 n'a pas encore ceux de la 0.7.57) : à retirer quand le moteur l'aura |
| `bozoengine-measures.patch` | Mesures pour le netplay : `BOZO_LATENCY` (lecture de la manette → fin de l'image), `BOZO_STATE_BENCH` (sauvegarde d'état en mémoire : temps, taille, ce qui change d'une image à l'autre) |
| `bozoengine-recolour.patch` | Un remplacement fait par le portage pour une texture sans fichier (les textures recolorées par le jeu : la HD de leurs premières couleurs, recolorée) |
| `bozoengine-unused-textures.patch` | Les textures inutilisées libérées |

## Les réglages (menu F2, enregistrés dans `sc3.ini`)

Le fichier est dans `drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/`, avec `video.ini`.

| Clé `sc3.ini` | Option | Variable d'environnement |
|---|---|---|
| `language` | Langue du jeu | `SC3_LANGUAGE` |
| `wide_2d` | **Interface** : Standard (celle du jeu) ou Moderne (retouchée), voir 04 | |
| `buttons`, `buttons_filled` | Style des boutons (jeu, PlayStation, Xbox, Switch) et variante pleine, voir 05 | `SC3_BUTTONS` |
| `movie_pack` | Films HD (onglet Vidéo) | `SC3_MOVIE_PACK` |
| `logo_film` | Film du logo de l'éditeur au démarrage | `SC3_LOGO_FILM` |
| `deflicker` | Filtre anti-scintillement PS2 | `SC3_NO_DEFLICKER` |
| `mipmaps` | Mip levels | `SC3_MIPMAPS` |
| `modern_start`, `wide_zoom` | Démarrage, zoom 16:9 | |

Le 16:9 se choisit dans les options du jeu (l'ancienne variable `SC3_ASPECT` n'existe plus).

## Les lanceurs (dossier du jeu)

`Launch.bat` (jouer, `SC3_LANGUAGE=fr`), `Detection.bat` (détecteurs, voir 09), `Cheats.bat` (détecteurs + triche + F12 détaillé, voir 09), `Stats.bat`, `Test2D.bat`, `TestVideo.bat` (tests, voir 09),
`Surveillance.bat` (mesures, voir 10), `tools/Export.bat` et `tools/Dump.bat` (textures, voir 06). Ils ne font pas
partie du build : les garder.

Le bloc se rejoue sans risque, quel que soit l'état du dossier (neuf, déjà compilé, compilé avec un ancien bloc) : vérifié le 09/12 sur les trois. Les lignes déterminisme et état (`measures`, `determinism`, `state-dump`) n'en font qu'une : `state-dump` modifie les mêmes lignes que `determinism`.
