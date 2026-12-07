# 03 · R-AE

## Ce que c'est

**SoulCalibur III: Resurrected Arcade Edition** (R-AE), mod PS2 de **Zephix** (8wayrun), fait sur la version PAL
(SCES-53312) : les movesets de la version Arcade (rééquilibrage, corrections des bugs de la version console), ses
costumes, Amy, Hwang et Li Long jouables, Inferno et Night Terror, restaurations et corrections. Version utilisée : la
**v0.3** (ISO de test reçue de Zephix), auparavant la v0.2.

## Ce que le fork fait pour R-AE

- **Le code ajouté par le mod.** R-AE ne change pas que des données : il ajoute des routines au programme du jeu
  (`SCES_533.12`), que la recompilation ne voit pas d'elle-même.
  - Une routine juste après `.text` (0x467290 à 0x46730C, sur le début de `.vutext`), atteinte par un saut modifié
    en 0x1E6480 : `scripts/sc3_rae_code.py` écrit une copie de l'ELF dont seules les bornes de sections changent, pour
    que la recompilation la prenne comme du code.
  - Deux routines dans `.rodata` (0x5B2000 et 0x5B2080), atteintes depuis 0x19108C et 0x2E33D8 : refaites à la main
    en C++ dans `bozo/port/sc3_rae.cpp` (elles transforment les numéros des combattants ajoutés en emplacement).
- **Le 16:9 et l'interface** du mod (branche `pr/rae03-widescreen`).
- **Les sauvegardes R-AE** à part : `resurrected-arcade-edition/` dans le dossier du portage.
- **Garde-fou d'Astaroth costume 8** (07/12, `sc3_frame.cpp`, `setMotion`, R-AE seulement) : ce costume (le Golem
  d'Urban Reign, un reste qui disparaît en 0.3 selon Zephix) a un modèle qui déborde sur les données du combattant ;
  0x1B4460 (appelée depuis 0x1DD3C8) y lit une case de mouvement absurde (-29172) et écrivait hors mémoire (plantage).
  L'appel est sauté et noté `[sc3:rae]` : plus de plantage, sa bouche ne bouge plus. À retirer quand le costume aura
  disparu.

## Le projet « R-AE dans le portage » (en discussion avec Zephix)

- Le joueur n'a besoin que de son **ISO PAL standard** ; il compile le portage **une fois**.
- Les mises à jour de **données** de R-AE (movesets, costumes, textes : ROOT.OLK et ses `.pkg`) arrivent en **petits
  patchs**, appliqués au chargement, sans recompiler.
- Les changements de **code** (comme les routines ci-dessus) demandent de recompiler : on les traduit plutôt en C++
  dans le portage (comme `sc3_rae.cpp`), livrés avec ses mises à jour.
- Une version du portage + une version des données R-AE pour tout le monde ; le netplay vérifie les deux.
- Le binaire compilé contient le code du jeu traduit : il ne se distribue pas, chacun compile depuis son disque.

Détails et questions envoyées à Zephix : 12 et 12b.
