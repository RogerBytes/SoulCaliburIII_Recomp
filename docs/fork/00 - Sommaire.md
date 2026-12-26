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
| 06 - Textures HD | Faire le pack de textures HD (export, upscale IA, polices AnimeSharp), le compléter (R-AE 0.3) |
| 07 - Dictionnaire des textures | Les textures identifiées une à une (retouchées, polices, manquantes, replacées en 16:9) |
| 08 - Vidéos HD | Faire les vidéos HD (extraction, upscale Real-ESRGAN, vérification) |
| 09 - Outils de capture | L'onglet Debug de F2 (mesures, détection, relevé F12, dump, captures), le dossier `debug/`, F12, F8, F10, relevés 2D, export de textures, robot (`Robot.bat`) |
| 10 - Outils de mesure | Fluidité et optimisation (case Measures de F2, `Bench.bat`, `[sc3:cost]`, réactivité, sauvegarde d'état, ce que les mesures ont trouvé) |
| 11 - À conserver | Ce qui ne se supprime jamais (dossier du jeu, préfixe, VM, dépôt) |
| 12 - Netplay et contenu perso | Le plan d'action (netplay, persos/armes/arènes perso) ; 12b : sa version courte en anglais |
| 13 - Journal | Le suivi daté des changements |
| 14 - À faire | Les prochaines missions, dans l'ordre (dont l'optimisation et le rollback) |
| 16 - Plan d'optimisation | L'ordre des étapes de l'optimisation (référence, scratchpad, registres…), comment les lancer et les vérifier |
| 17 - Règles 2D à proposer | Les règles de la 2D en 16:9 et de l'interface Moderne pas encore chez eux, pour les deux dernières PR du jeu ; la mention alpha |
| 18 - Banc, journal SC3 | Les écarts trouvés par le banc dans SC3 : tests, mesures, adresses, décisions (le fonctionnement du banc : BozoEngine, branche `bench`, `docs/bench`) |
| 15 - Textures repêchées et recolorées | Comment le portage trouve une texture absente du pack, recolore une HD, et ce qu'il note |
| `tools/` | Copies des scripts et lanceurs (upscale, polices, DDS, pack léger, vérification du déterminisme, `Export.bat`, `Bench.bat`, `Determinism.bat`, `DeterminismFight.bat`, `Record.bat`, `Robot.bat` et `robot_menus.txt`) |

Les fichiers 06 à 11 viennent de `SC3 RAE 03/outils` (renommé `tools` le 10/12) (dossier du jeu), où ils ont été écrits au fil du travail. **Le
dépôt est désormais la référence** : on modifie ici, puis on recopie dans `tools/` si besoin.
