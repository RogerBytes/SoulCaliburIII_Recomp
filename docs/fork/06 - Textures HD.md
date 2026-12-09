# Soulcalibur III (portage) : faire le pack de textures HD

> **Chemins à jour (déc. 2026)** : le dossier du jeu est maintenant `drive_c/Games/SC3 RAE 03` (au lieu de
> `drive_c/Games/SC3`), l'ISO est la R-AE v0.3 (`disc.iso` dans ce dossier ; dans la VM, `SoulCalibur III Arcade
> Edition PS2 PAL v0.3.iso` sur le Bureau, build dans `C:\sc3\build-rae03`), et les scripts (`sc3_upscale.py`,
> `sc3_polices.py`, `sc3_dds.py`) et lanceurs d'export sont dans `outils/`. Copies dans le dépôt : `docs/fork/outils/`.
> Dans les commandes ci-dessous, remplacer les chemins en conséquence (entre guillemets : le nom contient des espaces).

Méthode pour refaire de zéro le pack HD du portage Windows (SoulCaliburIII_Recomp) sous Lutris/Proton :
export des textures du jeu, upscale ×4 par IA, chargement par le jeu.

## Ce qu'il faut

- Le dépôt : fork `RogerBytes/SoulCaliburIII_Recomp`, branche `rae-support` (prise en charge R-AE, export des
  textures, options d'image).
- L'ISO : `SoulCalibur III Arcade Edition (Europe) (En,Ja,Fr,De,Es,It) (v0.2).iso` (R-AE v0.2, mod de SCES-53312).
- La VM Windows avec le kit de compilation (`C:\sc3\kit2`) et le clone `C:\sc3\recomp-v2`.
- Le préfixe Lutris `~/Games/soul-calibur-3`, jeu dans `drive_c/Games/SC3`.
- Une carte Nvidia (testé sur RTX 2080 Ti) pour l'upscale.

## 1. Compiler le jeu (VM, terminal MSYS2 UCRT64)

```bash
cd /c/sc3/recomp-v2 && git pull && TEMP='C:\sc3\tmp' TMP='C:\sc3\tmp' /c/sc3/kit2/python/python.exe -I scripts/sc3_build.py --kit C:/sc3/kit2 --disc "C:/Users/harry/Desktop/SoulCalibur III Arcade Edition (Europe) (En,Ja,Fr,De,Es,It) (v0.2).iso" --out C:/sc3/build-rae
```

Copier le contenu de `C:\sc3\build-rae\SC3` dans `drive_c/Games/SC3` du préfixe (écraser). Les `.bat` ne font pas
partie du build : les garder ou les recréer (section 6).

## 2. Exporter toutes les textures

Dans Lutris, exécutable : `drive_c/Games/SC3/Export.bat`. Lancer, laisser tourner à l'écran titre.

- Sortie : `drive_c/Games/SC3/textures/`, avec `2d/` (interface, polices, menus), `3d/` (personnages, arènes,
  armes) et, à la racine, les quelques textures que le jeu a affichées lui-même pendant l'export.
- Fin : le log du jeu affiche `export of the 3D texture pack done` et `export of the 2D pack done`
  (log : `drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/logs/SoulCaliburIII_Recomp.log`).
- Durée : environ 3 minutes. Résultat sur R-AE v0.2 : environ 23 000 textures uniques (44 204 textures 3D et
  35 283 pages 2D lues, les doublons ne sont écrits qu'une fois).
- Quitter le jeu.

Les PNG exportés paraissent à moitié transparents dans une visionneuse : c'est normal, la PS2 note l'opacité de 0 à
128 (128 = opaque). Le portage attend la même échelle.

## 3. (Facultatif) Compléter en jouant

Quelques textures ne sont fabriquées qu'en jeu (couleurs de costume modifiées, page affichée avec une autre
palette). Lancer `Dump.bat` et jouer : elles s'ajoutent au même dossier `textures`, sans doublon. Puis refaire
l'étape 5 : seules les nouvelles seront traitées.

## 4. Installer l'IA (une seule fois)

Tout va dans `~/upscale-ia`, hors du système et du préfixe (environ 3 Go, supprimable après).

```bash
sudo nala install python3-venv
python3 -m venv ~/upscale-ia && ~/upscale-ia/bin/pip install torch spandrel pillow numpy
wget -O ~/upscale-ia/4x-UltraSharp.pth https://huggingface.co/Kim2091/UltraSharp/resolve/main/4x-UltraSharp.pth && echo "a5812231fc936b42af08a5edba784195495d303d5b3248c24489ef0c4021fe01  $HOME/upscale-ia/4x-UltraSharp.pth" | sha256sum -c
```

La dernière commande doit afficher `OK`.

## 5. Lancer l'upscale

Le script `sc3_upscale.py` est dans `drive_c/Games/SC3`.

```bash
~/upscale-ia/bin/python ~/Games/soul-calibur-3/drive_c/Games/SC3/sc3_upscale.py ~/Games/soul-calibur-3/drive_c/Games/SC3/textures ~/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/texture_pack ~/upscale-ia/4x-UltraSharp.pth
```

- Doit afficher `sur cuda` au démarrage (carte graphique utilisée), puis la progression toutes les 200 textures
  avec le temps restant. Durée constatée : environ 2 h 30 pour 23 069 textures.
- Interrompu ? Relancer la même commande : il reprend où il s'était arrêté (un fichier déjà fait n'est pas refait).
- Ce que fait le script, sans réglage à faire :
  - opacité doublée avant l'IA puis remise à l'échelle PS2 ;
  - agrandissement ×4 (×2 si ×4 dépasserait 8192 pixels de côté, limite du portage) ;
  - bords traités en mosaïque pour les textures qui se répètent (sols, murs), en miroir sinon : pas de couture ;
  - textures de moins de 16 pixels de côté agrandies sans IA ;
  - tout écrit à plat dans `texture_pack`, sous le même nom que l'original.

Résultat : `drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/texture_pack`, que le portage charge seul
au lancement. Fin : autant de fichiers que le nombre annoncé au départ.

## 5 bis. Polices : version AnimeSharp

UltraSharp rend les lettres un peu baveuses. Le modèle 4x-AnimeSharp (même auteur) les rend nettes : on ne
l'utilise que pour les polices, le reste du pack garde UltraSharp.

1. Télécharger le modèle (une seule fois) :

   ```bash
   wget -O ~/upscale-ia/4x-AnimeSharp.pth https://huggingface.co/Kim2091/AnimeSharp/resolve/main/4x-AnimeSharp.pth
   ```

2. Upscaler l'interface (2D) avec AnimeSharp dans un dossier à part, `interface_hd` (environ 12 000 textures) :

   ```bash
   ~/upscale-ia/bin/python ~/Games/soul-calibur-3/drive_c/Games/SC3/sc3_upscale.py ~/Games/soul-calibur-3/drive_c/Games/SC3/textures ~/Games/soul-calibur-3/drive_c/Games/SC3/interface_hd ~/upscale-ia/4x-AnimeSharp.pth 2d
   ```

3. Repérer les polices et faire la planche de contrôle (rien n'est copié) :

   ```bash
   cd ~/Games/soul-calibur-3/drive_c/Games/SC3 && ~/upscale-ia/bin/python sc3_polices.py textures interface_hd ~/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/texture_pack polices_planche.png
   ```

   Ouvrir `polices_planche.png` : il ne doit y avoir que des lettres. La liste des noms est dans
   `polices_planche.txt`.

4. Si la planche est bonne, relancer la même commande avec `copier` à la fin : seules les polices sont remplacées
   dans `texture_pack`.

5. `interface_hd` peut ensuite être supprimé.

### Règle de repérage (`sc3_polices.py`)

Une texture est une police si tout est vrai :

- côté ≥ 64 pixels ;
- au moins 30 % des pixels totalement transparents ;
- tout ce qui est visible est d'une seule couleur (écart type ≤ 8 sur 255) : le jeu colore les lettres à
  l'affichage ;
- couleur claire (moyenne du canal le plus fort ≥ 100) ;
- au moins 40 formes séparées (les caractères) ;
- taille médiane d'une forme entre 12 pixels et 1 % de l'image (ni poussière, ni grande silhouette).

Une première règle sans le comptage des formes attrapait des cheveux, des sourcils et de l'herbe : le comptage est
indispensable.

### Polices repérées (R-AE v0.2)

| Texture | |
|---|---|
| `467ef047e092d047.png` | police |
| `f440726d42c00f32.png` | police |
| `3698a3dcb0ccf890.png` | police |
| `8b78e804f1898892.png` | police |

Les noms ne dépendent ni de la compilation ni de la langue : sur un autre build, si l'étape 3 trouve les mêmes
4 noms, rien à vérifier de plus.

### AnimeSharp sur le reste ? (comparaison faite, non retenue)

Comparé sur des textures 2D variées :

- blasons, motifs ornementaux : AnimeSharp plus propre (contours nets, aplats sans grain) ;
- surfaces réalistes (sol de pierre) : UltraSharp meilleur, AnimeSharp efface grain et rayures ;
- portraits : match nul (UltraSharp plus détaillé mais « croustillant », AnimeSharp plus propre mais lissé) ;
- particules (fumée, poussière) : identiques.

Aucun des deux ne gagne partout, et trier automatiquement les éléments graphiques serait peu fiable : on garde
UltraSharp partout sauf les polices.

## 6. Jouer

`Launch.bat` (exécutable Lutris) :

```bat
@echo off
rem Soulcalibur III (portage) : lance le jeu avec son ELF et son ISO, en francais, image nette (sans filtre anti-scintillement)
cd /d "%~dp0"
set SC3_LANGUAGE=fr
set SC3_NO_DEFLICKER=1
set SC3_MIPMAPS=0
set PS2X_FRAME_RATE=monitor
set SC3_TEXTURE_CACHE_GB=6
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" %*
```

`Export.bat` :

```bat
@echo off
rem Soulcalibur III (portage) : exporte toutes les textures des packs dans le dossier textures (2d et 3d), laisser tourner a l ecran titre
cd /d "%~dp0"
set SC3_LANGUAGE=fr
set SC3_NO_DEFLICKER=1
set SC3_TEXTURE_DUMP=%~dp0textures
set SC3_TEXTURE_EXPORT=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" %*
```

`Dump.bat` :

```bat
@echo off
rem Soulcalibur III (portage) : comme Launch.bat, et ajoute au dossier textures celles que le jeu fabrique en jouant
cd /d "%~dp0"
set SC3_LANGUAGE=fr
set SC3_NO_DEFLICKER=1
set SC3_TEXTURE_DUMP=%~dp0textures
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" %*
```

Les options :

| Ligne | Effet |
|---|---|
| `SC3_LANGUAGE=fr` | jeu en français (en, fr, de, es, it) |
| `SC3_NO_DEFLICKER=1` | retire le filtre anti-scintillement PS2 (flou vertical sur 3 lignes) |
| `SC3_MIPMAPS=0` | retire la nappe floue au sol (versions réduites du jeu), le lissage du portage prend le relais |
| `PS2X_FRAME_RATE=monitor` | mouvements plus fluides sur écran > 60 Hz, une image de retard aux commandes |
| `SC3_TEXTURE_CACHE_GB=6` | garde jusqu'à 6 Go de textures HD en mémoire vive (512 Mo par défaut) : moins de rechargements |
| `SC3_TEXTURE_DUMP=<dossier>` | écrit les textures affichées en jeu |
| `SC3_TEXTURE_EXPORT=1` | avec la ligne précédente : exporte toutes les textures au lancement |

`video.ini` (même dossier que `logs`), réglages utilisés : `render_scale = 2`, `anti_aliasing = 8x`,
`texture_smoothing = 16x`, `texture_filter = edge`. Le 16:9 se choisit dans les options du jeu.

## Après une mise à jour du portage

1. Recompiler (étape 1).
2. Relancer `Export.bat` : seules les textures nouvelles s'ajoutent au dossier `textures`.
3. Relancer l'upscale (étape 5) : seules celles qui manquent dans `texture_pack` sont traitées, en quelques minutes.
4. Refaire l'étape 5 bis si de nouvelles polices apparaissent.

Les textures déjà faites restent valables : leur nom est l'empreinte de leurs pixels, il ne dépend ni de la
compilation ni de la langue. Tout refaire ne serait nécessaire que si le portage changeait sa façon de décoder les
textures.

## Version PAL d'origine (SCES-53312, sans le mod)

Le pack couvre presque tout : 97,6 % des fichiers internes du jeu sont identiques entre la PAL et la R-AE. Pour
compléter : compiler avec l'ISO PAL, exporter dans le même dossier `textures`, relancer l'upscale (seules les
textures manquantes sont traitées).

## Sauvegarde

- `texture_pack` est dans le préfixe (`AppData`) : il est inclus dans l'archive du préfixe.
- Garder une copie privée ailleurs (disque externe, VPS). Ne pas le publier sur le dépôt du projet : il contient les
  images du jeu.
- Avec l'ISO, la branche `rae-support`, `sc3_upscale.py`, `sc3_polices.py` et les deux modèles, le pack se refait à
  l'identique.


## Compléter le pack (R-AE 0.3, 09/12)

Le pack HD avait été fait sur R-AE 0.2 : les personnages et costumes nouveaux de la 0.3 (les bonus), les portraits
de la sélection, les autres couleurs des jauges et des polices, les textures 3D relevées manquantes n'y étaient pas.

Ce qui n'a **pas** besoin d'être upscalé une à une : les textures que le jeu recolore (créateur de personnage,
costumes de la sélection, armées des Chroniques, et en 2D les pages dessinées dans une autre de leurs couleurs :
portraits, jauges, polices). Le portage recolore la HD de leurs premières couleurs (voir 15).

1. Compiler, copier `sc3.exe` (et `packs\sc3_textures.pack` / `.keys` quand le pack 3D a été refait) dans
   `SC3 RAE 03`.
2. Lancer `Export.bat` (à la racine de `SC3 RAE 03`) et le laisser à l'écran titre jusqu'à `export of the 2D pack
   done` et `export of the 3D texture pack done` dans `erreur.txt` : seules les textures nouvelles sont écrites dans
   `textures`. Depuis le 09/12, le 2D n'écrit que les pages dans leur propre palette, et la liste exacte de leurs
   autres couleurs dans `textures/variantes_2d.txt`.
3. **Une fois** (l'export du 09/12, arrêté à 90 000, avait écrit les variantes) : les ranger à part, rien n'est
   effacé (à faire avant l'upscale du 2D) :

   ```bash
   cd ~/Games/soul-calibur-3/drive_c/Games/"SC3 RAE 03"/textures && mkdir -p variantes_2d && python3 -c "import os; ids = set(l.strip() for l in open('variantes_2d.txt')); n = 0
   for f in os.listdir('2d'):
       if f[:-4] in ids: os.rename('2d/' + f, 'variantes_2d/' + f); n += 1
   print(n, 'variantes rangées')"
   ```

4. Upscaler (seules celles qui n'ont pas encore de HD sont faites ; le 3D seul passe par un dossier temporaire qui
   ne pointe que vers `textures/3d`, quand le 2D n'est pas encore rangé) :

   ```bash
   cd ~/Games/soul-calibur-3/drive_c/Games/"SC3 RAE 03" && ~/upscale-ia/bin/python outils/sc3_upscale.py textures ~/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/texture_pack ~/upscale-ia/4x-UltraSharp.pth && ~/upscale-ia/bin/python outils/sc3_upscale.py ~/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/debug/no_hd ~/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/texture_pack ~/upscale-ia/4x-UltraSharp.pth 2d
   ```

   Le 3D seul (ce qui a été fait le 09/12, le 2D pas encore rangé) :

   ```bash
   cd ~/Games/soul-calibur-3/drive_c/Games/"SC3 RAE 03" && mkdir -p a_upscaler && ln -sfn ../textures/3d a_upscaler/3d && ~/upscale-ia/bin/python outils/sc3_upscale.py a_upscaler ~/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/texture_pack ~/upscale-ia/4x-UltraSharp.pth && rm a_upscaler/3d && rmdir a_upscaler
   ```

5. Les convertir en DDS (seules les nouvelles) :

   ```bash
   cd ~/Games/soul-calibur-3/drive_c/Games/"SC3 RAE 03" && ~/upscale-ia/bin/python outils/sc3_dds.py ~/Games/soul-calibur-3/drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/texture_pack
   ```

   Depuis le 09/12, la recoloration (15) lit le DDS : les PNG qui ont leur DDS peuvent être supprimés (18 Go sur 31),
   après une vérification en jeu des pièces recolorées. `sc3_upscale.py` saute aussi les textures qui n'ont plus que
   leur DDS (il ne refait pas l'upscale).

6. Jouer avec la case « Texture detection » de l'onglet Debug (F2 ; l'ancien `Detection.bat`) : ce qui manque encore arrive dans `debug/no_hd` du dossier utilisateur (l'ancien `sans_hd`)
   (les recolorations n'y vont plus, seulement leur page ou texture de base).

## Le pack léger, pour le téléchargement (09/12)

`outils/sc3_pack_leger.py` écrit, à côté du pack complet (non touché), un pack où les textures upscalées en 4x
perdent leur plus grande taille : elles y sont en 2x (deux fois moins fines, quatre fois plus légères ; le portage
accepte 1x, 2x, 4x et 8x avec la chaîne complète jusqu'à 1x1). Les autres (en 2x, retouchées à la main à une autre
taille, ou sans original dans l'export) sont copiées telles quelles. Toutes les textures restent en HD, pièces
recolorées comprises. Estimation : environ 3 à 4 Go au lieu de 13. Testé le 09/12 (DDS faits par `sc3_dds.py`,
vérifiés avec les règles de lecture du moteur). Sur le PC de Harry :

```
cd ~/Games/soul-calibur-3/drive_c && python3 "Games/SC3 RAE 03/outils/sc3_pack_leger.py" "users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/texture_pack" "Games/SC3 RAE 03/textures" "users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp/texture_pack_leger"
```

Deux versions à proposer : complète (4x) et légère (2x). Pour jouer avec la légère : la mettre à la place de
`texture_pack` (le jeu ne lit que ce dossier).
