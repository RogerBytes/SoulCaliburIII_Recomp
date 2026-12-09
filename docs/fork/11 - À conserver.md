# Soulcalibur III (portage) : ce qu'il faut conserver

À lire **avant tout nettoyage**. Ce qui est listé ici ne se supprime pas, sauf décision explicite de Harry. En cas de
doute sur un fichier qui n'est pas listé : demander, ne pas supprimer.

Légende : **irremplaçable** = perdu pour de bon si on l'efface ; **long à refaire** = se refait, mais au prix
d'heures de calcul ou de manipulations ; **à garder** = utile, se refait vite.

## 1. Dossier du jeu : `~/Games/soul-calibur-3/drive_c/Games/SC3 RAE 03`

C'est le seul dossier de jeu (pas d'autres versions). Il se met à jour en remplaçant `sc3.exe`, rien d'autre.

| Élément | Statut | Pourquoi le garder |
|---|---|---|
| `disc.iso` | irremplaçable | L'ISO R-AE 0.3a reçue de Zephix (version de test). Le jeu lit tout dedans. |
| `SCES_533.12` | irremplaçable | Le programme du jeu (ELF) de cette ISO, passé au lancement. |
| `textures/` | long à refaire | Toutes les textures exportées du jeu : la base de tout le pack HD. Harry ne veut jamais les perdre. Contient aussi celles ajoutées en jouant (`Dump.bat`, `Stats.bat`), qu'un nouvel export ne redonne pas. |
| `interface_hd/` | long à refaire | L'interface (2D) upscalée avec 4x-AnimeSharp, d'où viennent les polices du pack. Harry ne veut jamais perdre ses fichiers d'interface HD (le guide disait qu'on pouvait l'effacer : ne pas le faire). |
| `outils/` | irremplaçable | Les scripts (`sc3_upscale.py`, `sc3_polices.py`, `sc3_dds.py`), les lanceurs d'export et toute la documentation du projet, dont le dictionnaire des textures. |
| `outils/retouches/` | irremplaçable | Les textures retouchées à la main, chacune avec son original (`<empreinte>_original.dds`) : de quoi les remettre dans `texture_pack` après un nouvel upscale, ou revenir en arrière. |
| `replacements/` | irremplaçable | Le pack de textures HD de Harry au format PCSX2 (dossiers CHARACTERS, MENU, STAGES…, fichiers de janvier 2025), copié ici. |
| `packs/` | long à refaire | Les packs de modèles et de textures fabriqués par la compilation (environ 3,5 Go). Refaits par un build complet seulement. |
| `sc3.exe`, `sc3_build.json`, `sc3_symbols.txt`, `built_from.ini` | à garder | Le jeu compilé et la trace du commit dont il vient (`built_from.ini`). |
| `Launch.bat`, `Detection.bat`, `Triche.bat`, `Export.bat`, `Robot.bat` et `robot_menus.txt`, `Banc.bat`, `Determinisme.bat`, `Stats.bat`, `Surveillance.bat`, `Test2D.bat`, `TestVideo.bat`, `Play SC3.cmd` | à garder | Les lanceurs de jeu et de test, avec leurs réglages (voir « outils de capture » et « outils de mesure »). Ils ne font pas partie du build (copies dans le dépôt : `docs/fork/outils/`). |
| `sans_hd/` | long à refaire | Les textures que le jeu a affichées sans HD, relevées en jouant (Detection.bat) : elles alimentent l'upscale. Ne se refait qu'en rejouant. |
| `journaux/` | à garder | Les journaux des lancements précédents (`journal_N.txt`) : l'historique des relevés, des manques et des mesures. |
| `textures/variantes_2d.txt`, `textures/variantes_2d/` | à garder | La liste des pages 2D dans leurs autres couleurs (export) et ces pages rangées à part : le portage les recolore, elles ne s'upscalent pas. |

Se supprime sans risque : `erreur.txt` (journal du dernier lancement), `watch_*.bin` (relevés de test de
`SC3_WATCH`), le contenu de `captures/` une fois les corrections faites, `robot_cartes/` (la copie de la carte du
robot, refaite à chaque lancement), `determinisme_*.txt` une fois lus, `robot_captures/precedente`, `a_upscaler/` s'il reste (dossier temporaire de l'upscale), les relevés de mémoire
des tests de triche (`ram_*.bin`, `leaf__*.bin`, `chronique_ram/`, `fight_ram/`).

## 2. Dossier du portage dans le préfixe : `drive_c/users/steamuser/AppData/Roaming/SoulCaliburIII_Recomp`

| Élément | Statut | Pourquoi le garder |
|---|---|---|
| `mc0/`, `mc1/`, `resurrected-arcade-edition/` | irremplaçable | Les cartes mémoire : les sauvegardes du jeu. |
| `resurrected-arcade-edition-sauvegarde/` | irremplaçable | Copie de sécurité des sauvegardes. |
| `states/` | à garder | Les sauvegardes d'état (F5 / F7). |
| `texture_pack/` | long à refaire | Le pack de textures HD que le jeu charge : environ 2 h 30 d'upscale, plus les polices AnimeSharp et les 3 textures retouchées à la main (voir le dictionnaire), qu'un upscale refait de zéro dans un dossier vide **perdrait**. |
| `texture_pack_sauvegarde/` | long à refaire | Copie de sécurité du pack HD. |
| `movie_pack/` | long à refaire | Les 22 vidéos HD (environ 2 h 30 d'upscale en tout). |
| `sc3.ini`, `video.ini` | à garder | Les réglages du jeu (menu F2) et de l'image. |
| `imgui.ini` | à garder | La disposition du menu F2. |

Se supprime sans risque : `logs/`, `crashes/`, `screenshots/`, `captures/`.

## 3. Sur le PC, hors du préfixe

| Élément | Statut | Pourquoi le garder |
|---|---|---|
| `~/upscale-ia/` | à garder | L'environnement Python de l'upscale des textures et les deux modèles (4x-UltraSharp, 4x-AnimeSharp). Se réinstalle (guide des textures, section 4), mais les modèles doivent rester les mêmes pour refaire le pack à l'identique. |
| `~/Images` (racine) | à garder | Les captures d'écran envoyées pour les corrections : à trier, pas à effacer en bloc. |

`~/sc3-movies` (le dossier de travail des vidéos) se supprime en entier une fois les vidéos HD faites : tout se refait
avec l'ISO et les notes. Les vidéos d'origine se ressortent du disque en quelques secondes
(`outils/sc3_movies_extract.py`, aussi dans le dépôt : `scripts/sc3_movies_extract.py`), l'outil d'upscale se
retélécharge, et les réglages, commandes et contrôles du nombre d'images sont dans « vidéos HD ». Le résultat, lui, est
dans `movie_pack` (section 2).

## 4. Dans la VM Windows

| Élément | Statut | Pourquoi le garder |
|---|---|---|
| L'ISO sur le Bureau (`SoulCalibur III Arcade Edition PS2 PAL v0.3.iso`) | irremplaçable | L'ISO de compilation. **Ce chemin exact** : un autre chemin fait tout reconvertir, textures comprises. |
| `C:\sc3\kit2` | long à refaire | Le kit de compilation, avec le FFmpeg recompilé qui lit les vidéos HD (H.264). |
| `C:\sc3\recomp-v2` | à garder | Le clone du dépôt (branche `rae-support`), avec les correctifs du moteur appliqués à chaque build. |
| `C:\sc3\build-rae03` | long à refaire | Le dossier de compilation : sans lui, le prochain build repart de zéro (conversion des textures et des modèles). |

Se supprime sans risque : `C:\sc3\movies` (copie des vidéos d'origine, déjà sur le PC dans `~/sc3-movies`).

## 5. Le dépôt (GitHub : `RogerBytes/SoulCaliburIII_Recomp`)

| Élément | Pourquoi le garder |
|---|---|
| Branche `rae-support` | Tout le travail du portage, en attendant les PR vers le projet d'origine. |
| Les branches `pr/…` | Les PR préparées ou ouvertes vers le projet d'origine. |
| `sc3_addresses.txt` | Ne jamais le modifier : la table des adresses du jeu. |
| `patches/fight-trace/`, `patches/bozoengine-quit-button.patch` | Correctifs du moteur appliqués à chaque build. |
| `scripts/sc3_movies_extract.py` | L'extraction des vidéos. |

## 6. Règles

- Toujours une sauvegarde du préfixe complet avant un gros nettoyage : le préfixe est fait pour être une sauvegarde
  autonome.
- Ne jamais vider `texture_pack` pour refaire l'upscale de zéro sans avoir mis de côté les polices AnimeSharp et les
  textures retouchées à la main (dictionnaire, sections 1 et 3). Relancer l'upscale sur le dossier existant est sans
  risque : il ne refait que les textures qui manquent.
- Mettre ce fichier à jour à chaque nouvel élément important.

**Depuis le 09/12** : les outils de débogage n'écrivent plus à côté du jeu (plus de `sans_hd/`, `journaux/`,
`robot_cartes/`, `robot_captures/`, `captures/`, `erreur.txt` dans `SC3 RAE 03`) mais dans `debug/` du dossier
utilisateur (voir 09). `debug/banc/enregistrement.txt` et son journal : à garder (le match enregistré, la preuve du
déterminisme, la base du paquet de vérification) ; le reste de `debug/` se supprime sans risque.
