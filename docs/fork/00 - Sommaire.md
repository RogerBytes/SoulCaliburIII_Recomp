# Documentation du fork (RogerBytes/SoulCaliburIII_Recomp)

Documentation de travail de Harry sur son fork du portage de Soulcalibur III : tout ce que le fork ajoute, comment le
compiler, le régler, faire les packs HD et diagnostiquer. Elle reste sur la branche `rae-support` et n'entre jamais
dans les branches de PR vers le projet principal (TheBozos/SoulCaliburIII_Recomp).

**Règle : à chaque modification du fork, le fichier concerné et le journal (13) sont mis à jour dans le même commit.**

| Fichier | Contenu |
|---|---|
| 01 - Le fork | Branches, règles de travail, PR vers le projet principal, ce qui est à remonter dans BozoEngine |
| 02 - Compiler et installer | La VM, le kit, le bloc de compilation, les correctifs du moteur, le dossier du jeu, les réglages |
| 03 - R-AE | La prise en charge du mod R-AE, son code ajouté, le projet « R-AE dans le portage » |
| 04 - Interface Moderne et Standard | Les deux modes, les règles de design (barres d'aide…), les écrans retouchés |
| 05 - Boutons et croix HD | Les boutons de manette HD (Kenney), leurs modèles vectoriels, leur régénération |
| 06 - Textures HD | Faire le pack de textures HD (export, upscale IA, polices AnimeSharp) |
| 07 - Dictionnaire des textures | Les textures identifiées une à une (retouchées, polices, manquantes, replacées en 16:9) |
| 08 - Vidéos HD | Faire les vidéos HD (extraction, upscale Real-ESRGAN, vérification) |
| 09 - Outils de capture | F12, F8, F10, relevés 2D, export de textures, lanceurs de test |
| 10 - Outils de mesure | Fluidité et optimisation (`Surveillance.bat`, `[sc3:cost]`…) |
| 11 - À conserver | Ce qui ne se supprime jamais (dossier du jeu, préfixe, VM, dépôt) |
| 12 - Netplay et contenu perso | Le plan d'action (netplay, persos/armes/arènes perso) ; 12b : sa version courte en anglais |
| 13 - Journal | Le suivi daté des changements |
| 14 - À faire | Les prochaines missions, dans l'ordre |
| `outils/` | Copies des scripts et lanceurs de `SC3 RAE 03/outils` (upscale, polices, DDS, export) |

Les fichiers 06 à 11 viennent de `SC3 RAE 03/outils` (dossier du jeu), où ils ont été écrits au fil du travail. **Le
dépôt est désormais la référence** : on modifie ici, puis on recopie dans `outils/` si besoin.
