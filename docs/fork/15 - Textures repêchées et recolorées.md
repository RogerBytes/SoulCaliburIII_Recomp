# Textures repêchées et recolorées (09/12)

Deux mécanismes du portage pour que rien ne manque à l'écran et que le pack HD reste petit, et ce qu'ils écrivent
dans `erreur.txt`.

## 1. Les textures repêchées (3D absentes du pack)

**Le problème.** Le portage ne lit pas les textures 3D dans la mémoire graphique (il n'y en a pas) : il les prend
dans le pack fabriqué depuis le disque (`scripts/sc3_texture_pack.py`). Le script ne gardait une texture que si un
matériau du **même modèle** la choisissait ; certaines sont envoyées avec un modèle et dessinées par un autre (des
morceaux de personnages 64×8, 16×8, une texture 64×68 de la carte des Chroniques) : absentes du pack, les morceaux
n'étaient pas dessinés (le « bras en partie vide »).

**Le repêchage (`sc3_textures.cpp`).** Une texture qu'aucune clé du pack ne donne est lue dans les listes d'envoi
que le jeu a appelées cette image : leurs envois sont rejoués dans un modèle de la mémoire graphique de la PS2 (le
même arrangement que le script du pack, vérifié identique sur 3000 cas), puis la texture y est lue comme la PS2 la
lirait (T4, T8 et leurs formes hautes avec leur CLUT, CSA ; CT32). Gardée ensuite, relue toutes les 5 s (une couleur
que le jeu change) ; introuvable : recherchée de nouveau toutes les 10 s.

**Dans `erreur.txt`.**
- `[sc3:textures] tex0 … not in the pack: read from the game's uploads in RAM` : une texture repêchée (toujours
  écrit, une fois par texture) ;
- avec la détection, `[sc3:textures] tex0 … not found: … near its pages: …` : une texture toujours introuvable, avec
  ce que l'image a envoyé près de sa page (pour trouver pourquoi).

**Le pack complété.** Les textures relevées manquantes (`[sc3:missing] 3d`) vont dans
`scripts/sc3_texture_extra.txt` (TEX0, largeur, hauteur) : le script les cherche dans chaque liste qui écrit leur
page, et les ajoute au pack (refait à la compilation quand ce fichier change). Le repêchage reste en filet.

## 2. Les textures recolorées

**Le problème.** Le jeu garde le dessin d'une texture et réécrit ses couleurs (sa palette) : le créateur de
personnage (une nouvelle texture à chaque couleur choisie), les costumes de la sélection, les armées des
Chroniques ; en 2D, les pages dessinées dans une autre de leurs couleurs (portraits, jauges, polices bleues,
orange…). Chaque couleur est une texture différente : impossible de toutes les upscaler.

**La recoloration (`sc3_recolour.cpp`, moteur : `bozoengine-recolour.patch`).** Pour une telle texture sans fichier
HD à elle, le portage prend la HD de ses **premières couleurs** (le `<empreinte>.png` de la texture dans la palette
du disque, dans `texture_pack`) et la recolore : chaque texel HD est rapporté à l'entrée la plus proche de la
première palette, porté à la même entrée de la palette du jeu, l'écart gardé (l'ombrage et le détail de l'upscale).
Fait sur un fil à part, à basse priorité : en attendant, la texture est dessinée telle quelle.

- Il faut le **DDS** (ou, à défaut, le PNG) de la base dans `texture_pack` : depuis le 09/12, la recoloration lit le
  `.dds` (BC7 décodé par `bozo/port/third_party/bcdec.h`, licence MIT ou domaine public ; écart moyen 0,39/255 avec
  le PNG d'origine, mesuré), puis le `.png` s'il n'y a pas de DDS. Les PNG ayant leur DDS peuvent donc être supprimés
  (18 Go sur 31 chez Harry), une fois la recoloration vérifiée en jeu.
- Un fichier HD propre à une couleur (un portrait upscalé depuis `sans_hd`) passe avant la recoloration.
- Les recolorations ne vont plus dans `sans_hd` : le détecteur y met leur base.
- `[sc3:recolour] <empreinte> : its HD texture recoloured` (les 20 premières) dans `erreur.txt`.

## 3. Ce qui reste à upscaler

Les bases seulement : l'export (`Export.bat`) écrit chaque texture 3D du pack et chaque page 2D dans sa propre
palette ; les autres couleurs des pages 2D sont listées dans `textures/variantes_2d.txt`, pas écrites (voir 06,
« Compléter le pack »).
