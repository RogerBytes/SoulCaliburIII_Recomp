# Soulcalibur III (portage) : faire les vidéos HD

Méthode pour refaire de zéro les vidéos HD du portage : extraction des vidéos du disque, upscale par IA, rangement
dans `movie_pack`, où le portage les lit à la place de celles du disque.

## Ce qu'il faut

- Le dépôt : fork `RogerBytes/SoulCaliburIII_Recomp`, branche `rae-support` (le portage lit les vidéos HD depuis le
  commit `1c69a33`, les petites vidéos du menu depuis `35fa00c`).
- Le kit de compilation avec un FFmpeg qui lit le H.264 (à refaire une fois après le commit `c206aca`, dans la VM) :
  `python scripts/make_build_kit.py --out C:/sc3/kit2 --only ffmpeg`
- L'ISO du jeu, `ffmpeg` sur le PC, une carte Nvidia (testé sur RTX 2080 Ti, 11 Go).

## Comment le portage s'en sert

- Le jeu lit ses vidéos dans `MOVIE.AFS`. Avant d'en jouer une, le portage cherche `movie_pack/<numéro>_<empreinte>.mp4`
  à côté de `sc3.exe`, puis dans le dossier du portage du préfixe
  (`drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/movie_pack`, à côté de `texture_pack`).
- L'empreinte : CRC-32 des 64 premiers Ko de la vidéo puis de sa taille. La même vidéo sur une autre version du disque
  trouve le même fichier.
- Il affiche les images du fichier HD, une pour chaque image du disque. Le son reste celui du disque : la synchro ne
  change pas. Le jeu continue de voir la taille d'origine.
- Fichier absent, illisible ou trop court : les images du disque sont affichées. Petite vidéo dont la taille n'est pas
  un multiple entier de l'originale : idem, avec une ligne dans le journal.
- En jeu, le journal (`erreur.txt` avec `Stats.bat`) affiche `[sc3:movies] file N key … : …movie_pack…` quand une vidéo
  HD est trouvée.

## 1. Extraire les vidéos (VM, MSYS2)

```bash
cd /c/sc3/recomp-v2 && git fetch origin && git checkout rae-support && git reset --hard origin/rae-support
ISO="/c/Users/harry/Desktop/SoulCalibur III Arcade Edition PS2 PAL v0.3.iso"
python scripts/sc3_movies_extract.py "$ISO" C:/sc3/movies
```

Sortie : 22 fichiers `<numéro>_<empreinte>.sfd` (Sofdec : MPEG-2 + son ADX) et `movies.txt` (taille, image, images par
seconde), en quelques secondes. Copier les `.sfd` dans `~/sc3-movies` sur le PC.

Le script est aussi dans `outils/sc3_movies_extract.py` : il ne demande que Python (rien à installer) et marche aussi
sur le PC, directement sur l'ISO du dossier du jeu :

```bash
python3 "$HOME/Games/soul-calibur-3/drive_c/Games/SC3 RAE 03/outils/sc3_movies_extract.py" "$HOME/Games/soul-calibur-3/drive_c/Games/SC3 RAE 03/disc.iso" ~/sc3-movies
```

**Pour un futur upscale, toujours repartir de ces `.sfd`, jamais des .mp4** (qui sont déjà upscalés et recompressés).
`~/sc3-movies` peut être supprimé une fois les vidéos HD faites : on les ressort ainsi à tout moment.

| Vidéos | Ce que c'est | Format d'origine |
|---|---|---|
| `00` à `07` | Grandes vidéos plein écran (`00` : intro, 7303 images) | 640 × 448, affichage 4:3, sans bandes noires (sauf de fines bordures sur 00, 01, 04) |
| `08` à `21` | Aperçus animés du menu des modes | 256 × 384 (`08` : 128 × 192) : image en haut, transparence en bas (rectangle blanc aux bords flous) |

## 2. Installer l'outil (PC, une seule fois)

```bash
cd ~/sc3-movies
curl -L -o resr.zip https://github.com/xinntao/Real-ESRGAN/releases/download/v0.2.5.0/realesrgan-ncnn-vulkan-20220424-ubuntu.zip && unzip -o -q resr.zip -d resr && chmod +x resr/realesrgan-ncnn-vulkan && rm resr.zip
```

Video2X 6.4.0 (AppImage) a été essayé : il plante au démarrage sur cette machine (`vkCreateDevice failed -3`). Même
moteur et mêmes modèles de toute façon.

## 3. Upscaler

Le principe, pour chaque vidéo :

1. sortir les images par paquets de 500 (`select=between(n,…)`, `setpts=N` pour ne perdre aucune image : certaines
   images du disque ont le même horodatage) ;
2. les upscaler ×4 ;
3. encoder le paquet en H.264, effacer les images, passer au suivant (5 Go maximum sur le disque à tout moment) ;
4. assembler les paquets (`concat`, sans réencoder), puis vérifier le nombre d'images.

Réglages retenus :

| | Grandes vidéos (00 à 07) | Petites vidéos (08 à 21) |
|---|---|---|
| Modèle | `realesr-animevideov3` | `realesr-animevideov3` sur l'image du haut |
| Taille de bloc (`-t`) | 512 | 512 (l'image, 256 de large, tient en un seul bloc : pas de jointure) |
| Transparence | — | moitié basse agrandie ×4 simplement (lanczos), sans IA |
| Sortie | 1440 × 1080 (4:3 exact, pixels carrés) | 1024 × 1536 (`08` : 512 × 768), image et transparence empilées |
| Encodage | H.264, `-crf 16 -preset slow`, yuv420p, sans son, `+faststart` | idem |

Durées constatées : environ 3 minutes par paquet de 500 images pour les grandes (2 heures en tout), 30 minutes pour
les 14 petites.

La commande complète (grandes vidéos) :

```bash
cd ~/sc3-movies && rm -rf chunk up parts list.txt
OUT="$HOME/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/movie_pack"; mkdir -p "$OUT"
for f in 0[0-7]_*.sfd; do
  n="${f%.sfd}"; [ -f "refait_$n" ] && continue
  total=$(ffprobe -v error -count_frames -select_streams v:0 -show_entries stream=nb_read_frames -of csv=p=0 "$f" | tr -dc 0-9); i=0
  rm -rf parts; mkdir parts
  while [ $((i*500)) -lt "$total" ]; do
    rm -rf chunk up; mkdir chunk up
    ffmpeg -y -v error -i "$f" -an -vf "select='between(n\,$((i*500))\,$((i*500+499)))',setpts=N" -fps_mode passthrough chunk/%06d.png
    echo "$n paquet $i : $(ls chunk | wc -l) images"
    resr/realesrgan-ncnn-vulkan -i chunk -o up -n realesr-animevideov3 -s 4 -g 0 -t 512 2>/dev/null
    ffmpeg -y -v error -framerate 30 -pattern_type glob -i 'up/*.png' -vf "scale=1440:1080:flags=lanczos,setsar=1" -c:v libx264 -crf 16 -preset slow -pix_fmt yuv420p "parts/$(printf %04d $i).mkv"
    rm -rf chunk up; i=$((i+1))
  done
  printf "file '%s'\n" "$PWD"/parts/*.mkv > list.txt
  ffmpeg -y -v error -f concat -safe 0 -i list.txt -c copy -movflags +faststart "$n.new.mp4" && mv -f "$n.new.mp4" "$OUT/$n.mp4" && touch "refait_$n"
  rm -rf parts list.txt
done
```

La commande complète (petites vidéos) : l'image (moitié haute) et la transparence (moitié basse) sont sorties à part,
l'IA ne passe que sur l'image, la transparence est agrandie simplement (un dégradé flou n'a aucun détail à recréer, et
l'IA risquerait d'y en inventer), puis les deux sont remises l'une sur l'autre (`vstack`) : la jonction tombe pile à la
ligne 768 (paire), sans mélange des couleurs entre les deux moitiés.

```bash
cd ~/sc3-movies && rm -rf top bot uptop parts list.txt
OUT="$HOME/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/movie_pack"
for f in 0[89]_*.sfd 1?_*.sfd 2?_*.sfd; do
  n="${f%.sfd}"; [ -f "refait_$n" ] && continue
  total=$(ffprobe -v error -count_frames -select_streams v:0 -show_entries stream=nb_read_frames -of csv=p=0 "$f" | tr -dc 0-9); i=0
  rm -rf parts; mkdir parts
  while [ $((i*500)) -lt "$total" ]; do
    sel="select='between(n\,$((i*500))\,$((i*500+499)))',setpts=N"
    rm -rf top bot uptop; mkdir top bot uptop
    ffmpeg -y -v error -i "$f" -an -vf "$sel,crop=iw:ih/2:0:0" -fps_mode passthrough top/%06d.png
    ffmpeg -y -v error -i "$f" -an -vf "$sel,crop=iw:ih/2:0:ih/2,scale=iw*4:ih*4:flags=lanczos" -fps_mode passthrough bot/%06d.png
    echo "$n paquet $i : $(ls top | wc -l) images, $(ls bot | wc -l) transparences"
    resr/realesrgan-ncnn-vulkan -i top -o uptop -n realesr-animevideov3 -s 4 -g 0 -t 512 2>/dev/null
    ffmpeg -y -v error -framerate 30 -pattern_type glob -i 'uptop/*.png' -framerate 30 -pattern_type glob -i 'bot/*.png' -filter_complex "vstack,setsar=1" -c:v libx264 -crf 16 -preset slow -pix_fmt yuv420p "parts/$(printf %04d $i).mkv"
    rm -rf top bot uptop; i=$((i+1))
  done
  printf "file '%s'\n" "$PWD"/parts/*.mkv > list.txt
  ffmpeg -y -v error -f concat -safe 0 -i list.txt -c copy -movflags +faststart "$n.new.mp4" && mv -f "$n.new.mp4" "$OUT/$n.mp4" && touch "refait_$n"
  rm -rf parts list.txt
done
```

Dans les deux commandes, une ancienne vidéo n'est remplacée qu'une fois la nouvelle entièrement terminée, et les
fichiers `refait_*` servent seulement à reprendre la commande si elle est arrêtée : ils se suppriment une fois tout
fini.

Si la commande est arrêtée et relancée, elle reprend à la vidéo suivante. Pour une longue nuit :
`systemd-inhibit --what=sleep:idle --why="Upscale SC3" sleep 6h` dans un autre terminal, pour que le PC ne se mette pas
en veille.

## 4. Vérifier

Le nombre d'images doit être exactement le même avant et après, sinon l'image se décale par rapport au son :

```bash
cd ~/sc3-movies; OUT="$HOME/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/movie_pack"
for f in *.sfd; do n="${f%.sfd}"; a=$(ffprobe -v error -count_frames -select_streams v:0 -show_entries stream=nb_read_frames -of csv=p=0 "$f" | tr -dc 0-9); b=$(ffprobe -v error -count_frames -select_streams v:0 -show_entries stream=nb_read_frames -of csv=p=0 "$OUT/$n.mp4" | tr -dc 0-9); echo "$n $a $b"; done > verif.txt
```

Résultats du 6 déc. 2026 : les 22 vidéos identiques au premier passage, puis les 8 grandes refaites avec
`realesr-animevideov3` identiques aussi (`verif2.txt`) ; les petites refaites sont contrôlées dans `verif3.txt`. Nombres d'images (00 : 7303, 01 : 1835, 02 : 2757, 03 : 5130, 04 : 1051, 05 et 06 :
240, 07 : 300, 08 : 400, 09 à 18 : 720, 19 : 672, 20 : 30, 21 : 450).

## Ce qu'on a appris (essais du 6 déc. 2026)

- **Pas de 4K** : la copie de FFmpeg du kit est compilée sans assembleur, le décodage serait trop lent. 1080p suffit
  largement pour des vidéos de 640 × 448.
- **Ne pas recadrer** : les vidéos sont en 4:3 plein cadre ; le portage gère lui-même l'affichage en 16:9.
- **Cadrage fixe** (déc. 2026) : le portage coupe les bordures noires de chaque grande vidéo d'après une table mesurée une fois
  (`FilmBands` dans `bozo/port/sc3_movies.cpp`, lignes sur 270 : 00 bas 263, 01 et 04 de 3 à 267, 02 de 15 à 254), en
  16:9 seulement (en 4:3, l'image entière avec ses bandes). Une vidéo refaite avec d'autres bordures : remesurer et mettre la table à jour.
- **Carrés aux bords droits** : l'outil découpe l'image en blocs (200 pixels par défaut) et les jointures se voient
  dans les zones sombres et floues. Blocs plus grands : 640 et 512 plantent avec `realesrgan-x4plus` sur 11 Go, 400
  passe ; 512 passe avec `realesr-animevideov3`.
- **`realesrgan-x4plus` sur les grandes vidéos : non retenu.** Il invente du détail (textures, stries, taches) dans
  le fond sombre et transforme le flou de mise au point en netteté, ce qui scintille en mouvement.
  `realesr-animevideov3` garde le flou voulu, n'invente rien dans le noir et reste stable d'une image à l'autre.
- **Les petites vidéos d'abord faites avec `realesrgan-x4plus`** et des blocs de 200 pixels (l'image en fait 256 de
  large : jointure possible), puis refaites avec `realesr-animevideov3` en un seul bloc, comme les grandes.
- **Nettoyage avant l'upscale** (`deblock` + `hqdn3d`) : essayé, aucun gain visible.
- **Les stries verticales de l'intro sont dans l'original** (fond sombre de la scène de la main et de la fougère).
  L'upscale les atténue un peu. Idée à essayer plus tard : un débruitage qui compare les images entre elles, sur
  l'intro seulement.
- **Gain réel mais modéré** par rapport à l'original : reflets et contours plus nets, grain de compression lissé. Une
  vidéo 640 × 448 très compressée ne devient pas une vraie vidéo HD.
