# Soulcalibur III (portage) : outils de mesure (fluidité, optimisation)

Le plan des étapes : « 16 - Plan d'optimisation ». Les outils qui mesurent où part le temps de chaque image, pour trouver ce qui ralentit le jeu. À compléter au fur et à
mesure.

Les variables `PS2X_…` et `BOZO_…` viennent du moteur (BozoEngine) et marchent pour tout jeu construit dessus. Les
`SC3_…` sont propres au portage de Soulcalibur III. Sans elles (ni la case Measures), rien ne tourne : un drapeau
testé par image, quelques milliardièmes de seconde.

## Mesurer en jouant : l'onglet Debug de F2 (09/12)

Plus de lanceur à part (`Surveillance.bat`, `Stats.bat` retirés) : depuis `Launch.bat` ou Lutris, **F2 → Debug →
Measures**. Active tout de suite, sans relancer, gardée pour les lancements suivants (`debug.ini`, dossier
utilisateur) ; décochée, elle ne coûte rien. Elle allume ensemble ce qu'allumait le banc : `PS2X_FRAME_STATS`,
`BOZO_LATENCY`, `SC3_AUDIO_STATS` (`[audio]` du moteur et `[sc3:cost]`, `[sc3:cost3d]`, `[sc3:costloop]` du
portage), `SC3_TRACE_SCENE`, `SC3_FIGHT_TRACE` et les images lentes à 18 ms (au lieu de 25). Les drapeaux vivent dans
`bozo/app/live_debug.h` (calque `fight-trace`) : -1 tant que l'onglet n'a rien dit (la variable d'un lanceur
décide), puis 0 ou 1.

Le journal : `logs/SoulCaliburIII_Recomp.log` du dossier utilisateur (les deux d'avant : `.1.log`, `.2.log`),
quel que soit le lanceur. Méthode : cocher Measures, jouer normalement (dire à peu près où un défaut s'est vu ou
entendu), quitter, puis lire le journal.

**Les mesures ne ralentissent plus le jeu (09/12)** : leurs lignes (et le relevé des polices, `[sc3:letters]`,
`[sc3:place]`) passent par une file (`bozo/port/sc3_log.h`) écrite par un fil à basse priorité, en lots. Le fil du
jeu ne fait que mettre la ligne en forme (0,5 µs, testé sur 20 000 lignes, ordre gardé). Avant, chaque ligne était
une écriture dans le tuyau du journal sur le fil du jeu (lent sous Wine, la sortie d'erreur sans tampon) : curseur
tenu dans le menu des modes, une ligne par image lente, et les mesures faisaient les images lentes qu'elles
mesuraient (Harry l'a vu le 09/12). La trace d'un combat (des Mo) passe aussi par la file (`trace::take`).

## Les variables

| Variable | Côté | Effet |
|---|---|---|
| `PS2X_FRAME_STATS=1` | moteur | Toutes les 2 s : temps moyen d'une image, 95 %, pire, nombre d'images au-delà de 16,7 ms (`[frame]`, `[window]`). |
| `SC3_AUDIO_STATS=1` | portage | Toutes les 120 images (`[sc3:cost]`) : où part le temps d'une image (attentes, passage au rendu, calcul : hooks 3D, hooks 2D, chargements, code du jeu). Avec en plus le détail des étapes 3D (`[sc3:cost3d]`), le coût de chaque hook, et le temps de chaque fonction de la boucle principale du jeu (`[sc3:costloop]`). |
| `SC3_SLOW_FRAME_MS=<ms>` | portage | Images plus longues que ce seuil (25 ms par défaut) notées avec leur détail. Pendant un combat suivi, notées en mémoire et écrites à la fin du combat. |
| `SC3_FIGHT_TRACE=1` | portage | Pendant un combat : images lentes et événements sonores notés en mémoire, écrits d'un coup à la fin du combat (`[sc3:fight]`). F1 met une marque (le moment d'un défaut entendu). |
| `SC3_TIMER=<adresse>[:16]` | portage (enquête, à la main) | Le chronomètre du round : seules les images où les joueurs ont la main sont comptées. Sans lui, le portage cherche des candidats et les écrit. |
| `SC3_WATCH=<adresse>,…` | portage (enquête, à la main ; à proposer au moteur en `BOZO_WATCH`) | Ce qui modifie ces adresses de la mémoire du jeu (lectures, copies, images). |

## Lire `[sc3:cost]`

Exemple (combat, après la correction de l'horloge) :

```
[sc3:cost] 120 frames, per frame: 16.79 ms = waits 12.57 (field 0.02, pacer 12.55) + handing over 0.31
  + computing 3.91 (3D hooks …, 2D hooks …, loads …, the game and the rest …); computing 95% 6.63, worst 20.20
```

- **waits** : temps passé à attendre l'image suivante (normal, c'est la cadence de 60 images par seconde).
- **handing over** : passage de l'image au rendu.
- **computing** : le vrai travail. En combat, environ 14,5 ms : hooks 3D 6,5 à 9 ms, code du jeu environ 6 ms, 2D
  0,45 ms, chargements 0,45 ms.

## Ce qui a été trouvé et corrigé

- **Dérive de l'horloge** (déc. 2026) : quand une image était en retard de moins d'une trame, l'horloge se recalait
  sur l'heure réelle et le retard s'accumulait. Corrigé dans `sc3_clock.cpp` (`anchor()` se cale sur l'heure prévue) :
  médiane 16,68 ms, presque toujours 59,9 images par seconde. À remonter dans le moteur : le problème vient du calage de
  l'horloge PS2 sur le temps réel, commun à tous les jeux.
- **Écrire le journal ligne par ligne ralentit le jeu** (sortie d'erreur sans tampon) : les mesures en combat sont
  notées en mémoire et écrites à la fin.
- **L'échelle de rendu ne change rien au temps de calcul** : le coût est côté processeur, pas carte graphique.

## Pistes ouvertes

- Hooks 3D : aucun point chaud unique (chainPart 2,8 ms, strandPart/rawPartTail 1,7 ms, rawPart 1,25 ms,
  otInsertFixed 0,65 ms, clipper 0,6 ms). Piste : répartir la conversion 3D sur plusieurs cœurs (gain estimé 4 à
  6 ms). À faire dans le rendu du moteur pour servir aux autres jeux.
- Rollback (jeu en ligne) : il faut savoir quelle part des 6 ms du jeu est la logique du combat et quelle part prépare
  l'affichage. La mesure `[sc3:costloop]` est en place : le banc la donne.
- **Le combat est juste au budget (09/12)** : partie de Harry (5 combats, Measures) : calcul 14 à 17 ms par image en
  combat pour 16,7 ms, quelques images par seconde au-delà, 58 images/s au lieu de 60. Le son, fait image par image,
  en manque alors 2 à 3 % ; le moteur ne peut l'étirer que de 1 % (le rapport de la file son, ±1 %) : la file son
  reste presque vide (13 ms au lieu de 64) et la carte son en manque (5 à 40 fois toutes les 2 s : les petits trous
  entendus). Les vrais remèdes : descendre bien sous 16,7 ms en combat (plan 16 : scratchpad, cache des appels,
  registres, hooks 3D sur plusieurs cœurs). En attendant, piste à peser : une file son plus tolérante (rapport jusqu'à
  2 à 3 % quand la file est basse : une hauteur à peine audible contre des trous). Le render scale ne change rien à ce
  calcul (processeur), confirmé.
- `[sc3:cost]` affichait `3D hooks 0.00, 2D hooks 0.00` dans les séances du 09/12 au soir : la part des hooks n'était
  plus comptée (tout dans « the game and the rest »). Un défaut trouvé et corrigé (`Timed`, `sc3_loads.cpp`) : les
  mesures allumées ou éteintes pendant une partie chronométrée laissaient le compteur de profondeur décalé d'un, et
  plus aucune partie n'était chronométrée. À vérifier au prochain build (les hooks 3D doivent revenir à 6,5-9 ms en
  combat) ; si toujours 0.00, chercher encore.

## Le banc de mesure : `Bench.bat` (09/12)

Rien à faire : le jeu reste à l'écran titre et joue ses démonstrations (des combats CPU contre CPU dans des arènes
différentes, avec leurs chargements), mesure chaque image, quatre passages de 15 minutes à la suite
(`--quit-after 54000`, 1 heure), relancé tout seul à chaque fois même après un plantage. Toujours le même genre de
parcours : les mesures d'une version à l'autre se comparent, et chaque optimisation se vérifie sur un banc avant et
après. À lancer quand le PC ne fait rien d'autre (pas pendant un upscale).

**Ce qu'il allume** : `PS2X_FRAME_STATS`, `SC3_AUDIO_STATS`, `SC3_FIGHT_TRACE`, `SC3_SLOW_FRAME_MS=18`,
`SC3_TRACE_SCENE`, `BOZO_LATENCY` (comme la case Measures), et **`SC3_NO_MOVIES=1`** (09/12) : sans les films de
l'écran titre, qui alternaient avec les démos (un coup sur deux la cinématique de 2 à 3 minutes) : que des démos de
combat (vérifié : de l'écran titre au chargement d'une démo en 4 s).

**Où il écrit** : `debug/bench/bench_N.txt` du dossier utilisateur (`%APPDATA%\SoulCaliburIII_Recomp\debug\bench`), un
fichier par passage, numérotés à la suite (le premier passage commence par `[bench] run 1 of 4`). Rien à côté du
jeu. Avant un nouveau banc, effacer les anciens (`rm …/debug/bench/bench_*.txt`) pour repartir de `bench_1`.

**L'arrêter** : sous Lutris, le .bat tourne caché, sans fenêtre noire ; fermer le jeu relance le passage suivant.
Pour tout arrêter : le bouton **Arrêter** de Lutris (il ferme tout le préfixe). Un essai d'une minute avant l'heure
(09/12) : journaux au bon endroit, toutes les mesures présentes, la démo de combat résumée (`[sc3:fight] fight 1`),
aucune erreur.

**Ce qu'il mesure** : la fluidité (`[frame]`, `[window]` : temps de chaque image, images lentes), le coût de chaque
partie (`[sc3:cost]`, `[sc3:cost3d]`, `[sc3:costloop]` : le code du jeu fonction par fonction, la part de la logique
du combat), les combats (`[sc3:fight]` : moyenne, médiane, 99 %, pire, images au-delà d'une trame et demie), le son
(`[audio]` : la file, les manques de la carte son, le son jeté), les chargements (le temps entre deux écrans,
`[sc3:scene]`), la réactivité (`[latency]` : de la lecture de la manette par le jeu à la fin de l'image qu'il en
fait ; l'attente du rafraîchissement de l'écran et l'écran lui-même s'y ajoutent) et, au 4e passage seulement
(`BOZO_STATE_BENCH=1800`, ses petites saccades à part), les sauvegardes d'état en mémoire pour le rollback
(`[state] bench` : temps, taille, pages de 4 Ko changées d'une image à l'autre). Moteur : `bozoengine-measures.patch`.

**Ce qu'il ne voit pas** : les menus, la sélection des personnages, une vraie partie (les démos ne passent pas par
là). Pour ça : la case Measures pendant une partie normale (voir plus haut). Le bon ordre : une partie complète avec
Measures, corriger ce qu'elle montre, puis le banc comme référence.

## La preuve du déterminisme : `Determinism.bat` (09/12)

Le robot joue deux fois le début de son parcours (5 minutes chacune, sur une copie neuve de la carte, en mode
déterministe), et le moteur note une empreinte de l'état du jeu toutes les 60 images (`BOZO_STATE_HASH=60`,
`[state] hash frame N guest <empreinte>`) dans `debug/bench/determinism_1.txt` et `determinism_2.txt` (dossier utilisateur ; à côté du jeu avant le 09/12). Identiques du début à la
fin : deux PC qui reçoivent les mêmes appuis calculent la même partie (la 3e condition du rollback). La première
image où elles diffèrent dit où chercher. Moteur : `bozoengine-determinism.patch`.

Premier passage (09/12) : identiques jusqu'à l'image 1 080, différents dès 1 140 (le menu des modes). Cause : le
lanceur fenêtré restait « en temps réel » même avec `PS2X_DETERMINISTIC=1` (il éteint même le drapeau du moteur) :
les aperçus vidéo du menu n'attendaient pas leur décodeur (le jeu lit l'image courante), l'horloge du son suivait
celle du PC, un fil de surveillance pressait le travail du son. Corrigé (`sc3_window.cpp`) : `PS2X_DETERMINISTIC=1`
coupe le temps réel. Le jeu tourne alors sur sa seule horloge, sans freinage (plus vite que 60 images/s si l'écran
le permet), lectures du disque à la durée de la console ; le son peut dériver, sans importance pour un test.
Un état sans empreinte (un film en cours) n'est pas noté : les images 300-600 manquent, c'est normal.

Deuxième passage (09/12, temps réel coupé) : identiques jusqu'à 9 720 (le menu des modes réglé), séparés à 9 780,
pendant la démo de combat de l'écran titre. `Ecart.bat` (la mémoire aux deux images) : 15 octets différents sur
33 millions, des nombres à virgule à 0x88CDDD et 0x89BB14, et quelques compteurs du moteur. Cause : l'éclat du soleil
(0x163650 lit la profondeur autour du soleil ; le portage la donnait depuis l'image affichée par le PC juste avant,
qui dépend du moment et des réglages graphiques). Corrigé (`sc3_offscreen.cpp`) : en mode déterministe, la mesure ne
lit plus la carte graphique (le soleil compté visible).

Troisième passage (09/12, soleil corrigé) : **identiques du début à la fin** (264 empreintes sur 264, images 60 à
18 000 : menus, aperçus vidéo, démo de combat ordinateur contre ordinateur).

`BOZO_STATE_DUMP=<image>[,<image>…]` (`bozoengine-state-dump.patch`) : l'état du jeu à ces images écrit tel quel dans
`state_<image>.bin` (dossier du jeu), pour comparer deux passages octet par octet là où leurs empreintes se séparent
(un état qu'on ne peut pas sauver est retenté aux images suivantes).

## Enregistrer un parcours : `Record.bat` (09/12)

**Résultat (09/12)** : la partie de Harry (menus, Versus contre l'ordinateur, combat) rejouée par
`DeterminismFight.bat` est identique à sa partie à chaque empreinte (107 sur 107, jusqu'à l'image 6 540), et les
deux rejeux entre eux (108 sur 108) : **SC3 est déterministe sur le portage, combat et IA compris.** Puis sur toute
la durée (rejeu réglé jusqu'au Alt+F4 de Harry, image 7 060) : partie et rejeux identiques, 116 empreintes sur 116 ;
captures du rejeu (`fight_captures_1`) : le dernier round fini sur une sortie de ring, l'animation de victoire
commencée là où Harry a fermé. Pour voir un replay jusqu'à l'écran de victoire, attendre 5 à 10 s avant de fermer. Trois pièges
corrigés en route : la manette lue une fois par image, le jeu ne recevant que ce que le script redonnera (sticks et
pressions), l'éclat du soleil sans la carte graphique.


Harry joue le parcours lui-même (le chemin jusqu'à un Versus contre l'ordinateur, puis le combat), à vitesse normale
mais en mode déterministe (`PS2X_DETERMINISTIC=1`, `SC3_PACED=1` : freiné à l'écran malgré tout), sur une copie
neuve de la carte du robot. Ses boutons (croix directionnelle et boutons, pas les sticks) sont notés image par image
dans `recording.txt` (`SC3_PAD_RECORD=<fichier>`, au format `--pad-script`), puis rejoués à l'identique par
`Determinism.bat` : pas d'attente à deviner, un vrai combat dans le test.

Pendant l'enregistrement, le jeu ne voit que ce que le rejeu lui redonnera : les boutons du joueur 1, pris une fois par image, sticks centrés (la croix directionnelle pousse le stick gauche au bout) et pressions pleines, comme le script ; le stick n'est donc pas utilisable pour jouer pendant un enregistrement.

## Ce que les mesures ont trouvé le 09/12 (soir)

Méthode : une séance par question, Measures cochée, et les réglages basculés en direct dans F2 pour comparer dans
le même journal.

- **Le menu des modes, curseur tenu : son haché.** Mesuré : 47 images/s, images de 40 ms, la carte son à sec (environ
  67 manques toutes les 2 s). Trois essais (polices modernes et pack HD, pack sans polices, ni l'un ni l'autre) :
  **mêmes chiffres** : ni les polices ni les textures. Films HD coupés : fluide. Cause : à chaque cran du curseur un
  film d'aperçu HD (1024x1536) s'ouvre (quatre par seconde curseur tenu) ; le jeu attendait que le décodeur de
  l'ancien finisse son image (`stopPlayer`), et chaque décodeur prenait tous les cœurs (un fil par cœur), le fil du
  jeu privé de processeur (images de 25 à 30 ms même entre deux films). Corrigé (`sc3_movies.cpp`) : l'ancien film
  arrêté sans l'attendre (`retire`, puis rejoint et libéré par un fil à part), les aperçus décodés sur 2 fils à basse
  priorité (les films plein écran inchangés). À vérifier : curseur tenu, avec Measures.
- **Les polices modernes : chaque nouveau texte bloquait l'image.** Mesuré hors jeu (`sc3_fonts.cpp`, chronométré) :
  2 à 200 ms par image de texte (COMBAT 1 207 ms, un nom 160, une description de menu 21, un chiffre du chrono 63).
  Corrigé : faites en arrière-plan ; les lettres du jeu le temps qu'elles soient prêtes (la première fois seulement) ;
  celles déjà vues refaites d'avance au lancement (`fonts_seen.txt`, dossier utilisateur), les chiffres du chrono
  aussi. Testé : aucun appel au-dessus de 0,5 ms.
- **L'upscale des textures (Video) avec le pack HD** : 86 ms par texture, sur ce que le pack n'a pas, pour rien (le pack
  est complet). Coupé et grisé quand un pack est actif (`bozoengine-upscale-pack.patch`, et au lancement).
- **Les mesures elles-mêmes** ralentissaient le jeu (écriture synchrone) : voir plus haut, corrigé.
- **Reste** : le combat au budget (14 à 17 ms de calcul), d'où les petits trous de son en combat : voir « Pistes
  ouvertes ».

## Le banc de référence (09/12 au soir)

Build du 09/12 au soir (polices en arrière-plan, films d'aperçu corrigés, mesures asynchrones), render scale 2,
anti-aliasing 8x, pack HD ; `Bench.bat` sans films : 4 passages complets (54 000 images chacun, arrêt propre), **64 démos
de combat**, 126 000 images de combat.

| Mesure | Résultat |
|---|---|
| Image en combat | médiane 16,68 ms (à l'heure), moyenne 16,92 ; 99 % sous 29 ms en moyenne ; pire 99 ms |
| Images en retard (plus d'une trame et demie) | 1,65 % (environ une par seconde, 32 par combat) |
| Calcul par image (`[sc3:cost]`, tout le banc) | médiane 9,3 ms (hooks 3D 3,8 ; code du jeu 4,6 ; 2D 0,5 ; chargements 0,2), 95 % : 10,5 |
| Réactivité (`[latency]`) | 15,5 ms en moyenne de la lecture de la manette à la fin de l'image (l'écran en plus) ; pire par fenêtre de 2 s : médiane 27, maximum 63 |
| Son | 6 703 manques de la carte son en une heure (environ 2 par seconde) ; file son médiane 28 ms pour 64 visés |
| Sauvegarde d'état (4e passage, `[state] bench`) | 40 ms (36 Mo) chacune ; d'une image à l'autre, 194 pages de 4 Ko changées en médiane (0,8 Mo), 403 au plus |
| Fonctions du jeu les plus chères (`[sc3:costloop]`) | 0x128488 0,81 ms, 0x153ef0 0,78 ms par image ; le reste sous 0,1 |

**Ce qu'on en tire** :
- En moyenne il y a de la marge (9,3 ms sur 16,7) : ce sont les **pics** (environ une image par seconde au-delà de
  25 ms) qui font les retards et les manques de son, pas le calcul ordinaire. La prochaine enquête : ce qui se passe
  dans ces images (les `[sc3:frame]` du banc, les notes `slow` des combats).
- Les hooks 3D sont bien comptés dans le banc (3,8 ms) : le 0.00 des séances du soir venait des mesures basculées en
  cours de partie (corrigé, voir « Pistes ouvertes »).
- Rollback : une sauvegarde complète (40 ms) est bien trop lente pour être faite à chaque image (il faut moins de
  2 ms) ; mais seuls 0,8 Mo changent d'une image à l'autre : les sauvegardes partielles (les pages changées
  seulement, piste 4 du plan 16) sont la voie.

### Les pics du banc, décortiqués (09/12)

Les 2 102 images de combat de 25 ms et plus (notes `slow` des combats) : la part qui grossit est **`end`** (fin
d'image, hors attente et passage au rendu) dans 935 cas (jusqu'à 36 ms), **`game`** (le code du jeu, environ 17,6 ms au
lieu de 4,6) dans 1 121 cas ; les hooks 3D, la 2D et les chargements restent normaux. Les pics reviennent environ une
fois par seconde.

- **`end` : un artefact de la mesure.** Sans `SC3_TIMER`, la trace d'un combat cherchait le chrono du round en
  balayant 31 Mo de la mémoire du jeu une fois par seconde (`searchTimer`, dans la fin d'image) : 10 à 36 ms. Corrigé :
  l'adresse du disque européen (0x4F2F54, 16 bits, trouvée par cette recherche le 05/12) par défaut, la recherche
  seulement avec `SC3_TIMER=search`. Les combats ne comptent plus que les images où le chrono tourne. Une bonne part
  des manques de son du banc venait de là (la mesure elle-même, pas une partie normale).
- **`game`** : à trouver. Outil ajouté : chaque image lente nomme ses trois fonctions de la boucle du jeu les plus
  chères pour cette image (`| 0x… ms` dans la note `slow`, « dearest calls » dans `[sc3:frame]`). Le prochain banc ou
  une partie avec Measures dira si c'est une fonction du jeu (et laquelle) ou le fil du jeu privé de processeur par
  le système (aucune fonction chère : le temps est ailleurs).

## La latence de l'appui à l'image (10/12)

Avec Measures (ou `BOZO_LATENCY=1`), une ligne toutes les 20 pressions de bouton :
`[latency] press to picture: mean … ms, worst … ms (20 presses): to the game's read …, read to frame done …, frame done
to present …`. L'appui est daté à l'heure de l'événement (manette ou clavier, `SDL_EVENT_GAMEPAD_BUTTON_DOWN` /
`SDL_EVENT_KEY_DOWN`), puis suivi : la première lecture de la manette par le jeu qui voit un nouveau bouton enfoncé,
la fin de l'image qu'il calcule alors, et le premier affichage de cette image (après `SDL_GL_SwapWindow` : l'image
quitte le PC, comme dans le graphique partagé sur le Discord RA-E ; le temps de l'écran lui-même n'est pas compté). Une pression
suivie à la fois. Les trois étapes disent où part le temps : attendre la lecture du jeu (0 à une image : le jeu lit
une fois par image), calculer l'image, la remettre à l'écran (le passage au fil de la fenêtre, la synchronisation
verticale). Si « to the game's read » dépasse régulièrement une image, la manette arrive en retard (le cas de SC3 sous
PCSX2, vu sur le Discord RA-E). Moteur : `bozoengine-press-latency.patch`.

**Premier relevé (10/12, quelques combats, 24 lignes de 20 appuis)** : de l'appui à l'image, **34 ms en moyenne** (33 à
38,6 selon la ligne ; pires 33 à 64 ms), soit environ deux images. Découpage moyen : attendre la lecture du jeu 4,7 à
11,9 ms (attendu : ~8,3, une demi-image en moyenne) ; de cette lecture à la fin de l'image **16,4 à 17,1 ms, toujours
une image entière** (le jeu lit la manette tout au début de son image, puis l'image se calcule, ~13 ms, et attend son
tour au rythme de 60 images/s) ; de la fin de l'image à l'affichage 4,6 à 14,2 ms (le passage au fil de la fenêtre et
l'attente de la synchronisation verticale). À comparer : SC3 sous PCSX2 36 ms, 13,8 avec le correctif du développeur
du Discord RA-E. Limite de la mesure : elle suppose que l'appui se voit dans l'image calculée juste après la lecture ;
si le jeu ne montre l'action qu'à l'image suivante, la vraie latence est plus grande d'une image (à vérifier sur
capture). Pistes : lancer le calcul de l'image plus tard (lire la manette au dernier moment, pour qu'elle finisse juste
avant l'affichage) ; afficher l'image dès qu'elle est prête (moins d'attente de la synchronisation verticale).

### Le rythme à faible latence (10/12) : essayé, retiré

Constat : SC3 attend son tour d'image sur l'horloge de l'EE, recalée sur celle du PC à chaque fin d'image
(`sc3_clock.cpp`, `anchor`). Ce calendrier ignore le rafraîchissement de l'écran : une image finie juste après un
rafraîchissement attend le suivant (les 4,6 à 14,2 ms de « frame done to present »).

Essai : la fenêtre notait, pour chaque nouvelle image, le temps entre son arrivée et la fin de son affichage, et le
portage décalait tout le calendrier (horloge de l'EE et rythmeur) pour finir chaque image ~3 ms avant le
rafraîchissement (option « Low latency », `bozoengine-low-latency.patch`, commit ce1d054).

Résultat (partie avec Measures, 10/12) : **pire**. De l'appui à l'image 33 à 49,6 ms (34 avant) ; « frame done to
present » 7 à 27,7 ms ; jusqu'à 560 rafraîchissements « ratés » sur 600 images dans les menus, le décalage faisant
le yo-yo. Cause : sous Wine (Proton), l'affichage (`SDL_GL_SwapWindow`) ne bloque pas régulièrement jusqu'au
rafraîchissement : il rend la main tantôt tout de suite, tantôt une image plus tard (images en file avant l'écran).
Le temps mesuré ne dit donc pas où tombe le rafraîchissement, et le réglage visait au mauvais endroit. **Retiré**
(code, option et patch) : retour au rythme d'avant (34 ms). La mesure de l'appui à l'image, elle, reste valable.

Ce n'est pas un mur : les autres leviers ne dépendent pas de l'écran. Calculer l'image plus vite (étape 3b, plusieurs
cœurs), puis lire la manette plus tard (« retard d'image », dans la marge laissée par le calcul).

### Test : sans la synchronisation verticale du jeu (10/12)

Sous Linux, le bureau (son compositeur : Muffin pour Cinnamon, et toujours sous Wayland) synchronise déjà l'image
avec l'écran ; la synchro du jeu en plus peut ajouter une attente. D'où une vraie option, pour tous les utilisateurs
Linux et dans le moteur (pour tous ses jeux) : case **VSync** de l'onglet Video de F2 (`vsync` dans `video.ini`,
`PS2X_VSYNC` ; `bozoengine-vsync-option.patch`), appliquée avec Apply, sans relancer (ligne `[window] vsync on/off`
dans le journal). Nuance : en plein écran, certains bureaux laissent le jeu afficher directement, sans le
compositeur ; sans la synchro du jeu, l'image peut alors se déchirer : un choix, pas une synchro supprimée d'office.

**Mesure (10/12, deux combats avec, deux sans, Proton, 2560x1440 sans bordure)** :

| | Avec VSync | Sans VSync |
|---|---|---|
| De l'appui à l'image (moyenne des lignes) | ~37,7 ms (33,7 à 47,9) | **~34,4 ms** (33,1 à 35,6) |
| Fin de l'image → affichage | ~11,9 ms (5,9 à 22,2) | **~6,8 ms** (4,9 à 10,7) |

Sans VSync : ~3 ms de moins en moyenne, et surtout plus régulier (plus de pics à 40-48 ms). Pas de déchirure
signalée. **Défaut : coupée sous Linux** (version native, ou exécutable Windows sous Wine/Proton, reconnu par
`wine_get_version` dans `ntdll.dll` : `video::defaultVsync`), activée ailleurs. `video.ini` n'écrit `vsync` que
quand il diffère de ce défaut (absent : le défaut du système). Beaucoup d'utilisateurs Linux préfèrent l'exécutable
Windows sous Proton même quand une version Linux existe : la détection de Wine compte autant que la version native.

## La latence propre au jeu : `InputLag.bat` (10/12)

Combien d'images SC3 met entre l'image qui lit un appui et la première image qui le montre (sans le PC : `[latency]
press to picture` mesure le reste). Sur le combat figé (`Record.bat`) :
1. `tools/sc3_input_lag.py prepare <debug/bench/frozen>` : choisit jusqu'à 6 moments du combat où le joueur 1 ne
   tient rien depuis 6 images et pendant 16 (après l'intro du combat, espacés de 400 images), et écrit dans
   `frozen/input_lag` un rejeu par sonde (`probe_N.txt` : le rejeu avec `SQUARE` tenu 4 images en plus) et
   `probes.txt` (les images à capturer).
2. `InputLag.bat` (dossier du jeu, ~8 minutes, ne rien toucher) : le rejeu tel quel (`baseline`) puis chaque sonde, en
   mode déterministe à vitesse normale (`SC3_PACED=1`), fenêtre 960x540, `--lockstep` (chaque image présentée une
   fois : chaque capture porte le numéro de sa propre image), les images de -1 à +10 autour de chaque appui
   capturées dans `debug/bench/input_lag_captures`.
3. `tools/sc3_input_lag.py compare <debug/bench>` : pour chaque sonde, la première image différente de la `baseline`
   ; le retard en images (0 : visible dès l'image qui lit l'appui) ; écrit `input_lag_result.txt`. Une sonde sans
   changement (le personnage ne pouvait pas agir : coup reçu, fin de manche) n'est pas comptée ; le plus petit
   résultat est le retard du jeu.
`--lockstep` est une option du portage (`sc3_window.cpp`) ajoutée pour cet outil.

**Résultat (10/12, combat figé, 6 sondes, `SQUARE` 4 images)** : SC3 **montre l'appui dès l'image qui le lit**
(0 image de retard propre) quand le personnage peut agir : sondes 1 et 3, la pose de Siegfried change dans l'image
suivant la lecture (vérifié sur capture). Sondes 2 et 6 : 2 images (le personnage finissait un mouvement, l'appui
pris en mémoire). Sondes 4 et 5 : aucun changement en 10 images (il ne pouvait pas agir). Comptage : la ligne `N` du
rejeu est appliquée quand N images sont finies, donc lue par la (N+1)e image, dont la capture est `frame_{N+1}` ;
le script en tient compte. Les captures de deux rejeux identiques gardent un léger bruit (différences de quelques
niveaux sur quelques pixels, même avant l'appui) : seuil de 24 sur 255 pour compter un pixel changé.

Conséquence : **le run-ahead n'apporterait rien à SC3** (il ne retire que le retard propre au jeu, nul ici). Les
34 ms de l'appui à l'image viennent toutes du PC : attendre que le jeu lise la manette (une demi-image en moyenne),
calculer l'image (~13 à 16 ms, attente du rythme comprise), l'afficher. Ce qui les réduit : calculer plus vite (3b,
3D) puis lire la manette plus tard (« retard d'image »).

## La surveillance des bugs (10/12)

Pour deux bugs vus sans être compris : une arène qui ne charge pas (souvent après en avoir chargé plusieurs d'affilée,
mode Entraînement) et la musique de la sélection des personnages qui s'arrête au bout d'un moment. Active avec
Measures (onglet Debug de F2, ou `SC3_BUG_WATCH=1`), écrite au fil du jeu, sans F12 (`bugWatch`, sc3_frame.cpp) :
- `[sc3:watch]` à chaque changement d'écran (scène) : combien de temps a duré la précédente, ses lectures du disque
  (nombre et secteurs), les lectures ratées ; toutes les 10 s dans un écran qui dure, les lectures de ces 10 s (un
  chargement qui ne finit pas lit sans fin, ou plus du tout).
- `[sc3:cd] read FAILED` : toute lecture du disque ratée, toujours écrite (rare), avec l'endroit.
- `[sc3:music]` : hors combat, la trace du son gardée en mémoire (commandes du pilote son, notes jouées, transferts
  vers le processeur son) et l'indicateur de niveau du mélangeur (`bozoengine-music-trace.patch`) : le plus fort
  échantillon, pour tout le son et pour la musique seule. SC3 joue sa musique par l'entrée PCM des cœurs du son (le
  jeu l'envoie par morceaux de 512 octets par côté) : les notes jouées ne sont que les bruitages des menus. Une fois par
  écran : quand sa musique se tait 4 s après avoir joué (« its music stopped »), et quand tout le son se tait 6 s ;
  la ligne dans le journal et les 40 dernières secondes de la trace dans `debug/music/silence_<image>.txt`. Les
  lignes de 10 s donnent les pics de la musique et de tout le son (sur 32767). Les combats gardent leur propre trace
  (`[sc3:fight]`). Premier essai (10/12) : le détecteur regardait les notes jouées et a donné 5 fausses alertes (la
  musique continuait : ses transferts arrivaient jusqu'au bout) ; d'où l'indicateur de niveau.
- `[sc3:selectload]` : sur la sélection des personnages (écran 0xb), chaque fichier demandé par le jeu (ses arguments
  et la réponse) et chaque lecture du disque, avec les modèles affichés (`[sc3:select]`) : pour l'aperçu qui reste du
  brouillard, quelle demande n'a jamais reçu ses données.
- Les pages et textures introuvables restent signalées par `[sc3:missing]`.
- `[sc3:heap]` (11/12, toujours active, même sans Measures) : le bug moteur BozoEngine#260, le tas de `malloc` qui va
  jusqu'à la fin de la mémoire (0x2000000) par-dessus la pile du fil principal et celles des gestionnaires
  d'interruption, en haut de la mémoire (`heapWatch`, sc3_frame.cpp). Une ligne au départ : la fin du tas, la zone des
  piles et l'état du tas. Une ligne « new low » chaque fois que la place libre du tas atteint un nouveau minimum (64 Ko
  de moins au moins) : place libre, plus grand bloc libre, blocs utilisés, l'écran. Une ligne « ALERT » si un bloc
  utilisé du tas tombe dans la zone des piles (la pile et ce bloc s'écrivent l'un sur l'autre), avec la partie de la
  zone touchée, puis une ligne quand la zone est de nouveau libre. La zone est parcourue 4 Ko par image (de 16 en 16
  octets, l'alignement des blocs), un tour complet toutes les quelques secondes : rien de sensible pour le jeu. Sans
  « ALERT » après plusieurs parties, le bug n'a pas d'effet dans SC3 ; avec, il faut le corriger d'abord.

Sans effet sur le jeu : la surveillance lit l'état du jeu sans rien y écrire, son journal passe par le fil du journal.
Vérification : `DeterminismFight.bat` la met en marche (`SC3_BUG_WATCH=1`) : son verdict « OK » (le combat identique
bit pour bit à l'enregistrement) prouve qu'elle ne change rien. La recherche du texte « waouh » dans chaque lecture
du disque (un ancien test du son des combats) reste limitée aux combats : la trace du son étant maintenant active
dans les menus, elle aurait ralenti leurs chargements.
