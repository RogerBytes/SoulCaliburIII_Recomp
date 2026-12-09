# Soulcalibur III (portage) : outils de mesure (fluidité, optimisation)

Le plan des étapes : « 16 - Plan d'optimisation ». Les outils qui mesurent où part le temps de chaque image, pour trouver ce qui ralentit le jeu. À compléter au fur et à
mesure.

Les variables `PS2X_…` viennent du moteur (BozoEngine) et marchent pour tout jeu construit dessus. Les `SC3_…` sont
propres au portage de Soulcalibur III. Toutes ces mesures ne s'activent qu'avec leur variable : sans elle, rien ne
tourne et le jeu n'est pas ralenti.

## Le lanceur : `Surveillance.bat`

```bat
set SC3_FIGHT_TRACE=1
set SC3_AUDIO_STATS=1
set SC3_SLOW_FRAME_MS=18
set PS2X_FRAME_STATS=1
set SC3_TIMER=4f2f54:16
set SC3_WATCH=1ed7a80,1ef4b30,1eff950,1f0bac0
```

Journal dans `erreur.txt`. Faire un ou plusieurs rounds, quitter, puis Claude lit le journal.

## Les variables

| Variable | Côté | Effet |
|---|---|---|
| `PS2X_FRAME_STATS=1` | moteur | Toutes les 2 s : temps moyen d'une image, 95 %, pire, nombre d'images au-delà de 16,7 ms (`[frame]`, `[window]`). |
| `SC3_AUDIO_STATS=1` | portage | Toutes les 120 images (`[sc3:cost]`) : où part le temps d'une image (attentes, passage au rendu, calcul : hooks 3D, hooks 2D, chargements, code du jeu). Avec en plus le détail des étapes 3D (`[sc3:cost3d]`), le coût de chaque hook, et le temps de chaque fonction de la boucle principale du jeu (`[sc3:costloop]`). |
| `SC3_SLOW_FRAME_MS=<ms>` | portage | Images plus longues que ce seuil (25 ms par défaut) notées avec leur détail. Pendant un combat suivi, notées en mémoire et écrites à la fin du combat. |
| `SC3_FIGHT_TRACE=1` | portage | Pendant un combat : images lentes et événements sonores notés en mémoire, écrits d'un coup à la fin du combat (`[sc3:fight]`). F1 met une marque (le moment d'un défaut entendu). |
| `SC3_TIMER=<adresse>[:16]` | portage | Le chronomètre du round : seules les images où les joueurs ont la main sont comptées. Sans lui, le portage cherche des candidats et les écrit. |
| `SC3_WATCH=<adresse>,…` | portage | Ce qui modifie ces adresses de la mémoire du jeu (lectures, copies, images). |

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
  l'affichage. La mesure `[sc3:costloop]` est en place (build `35fa00c` et suivants) : un round avec
  `Surveillance.bat` la donnera.

## Le banc de mesure : `Banc.bat` (09/12)

Rien à faire : le jeu reste à l'écran titre et joue ses démonstrations (des combats CPU contre CPU dans des arènes
différentes, avec leurs chargements), mesure chaque image (`PS2X_FRAME_STATS`, `SC3_AUDIO_STATS`, `SC3_FIGHT_TRACE`,
`SC3_SLOW_FRAME_MS=18`, `SC3_TRACE_SCENE`) quatre passages de 15 minutes à la suite (`--quit-after 54000`, 1 heure), relancé tout seul à chaque fois même après un plantage, chaque passage dans son journal.
Toujours le même parcours : les mesures d'une version à l'autre se comparent, et chaque optimisation se vérifie
sur un banc avant et après. À lancer quand le PC ne fait rien d'autre (pas pendant un upscale).

Mesuré : la fluidité (temps de chaque image, images lentes), le coût de chaque partie (dont `[sc3:costloop]`, le
code du jeu fonction par fonction : la part de la logique du combat), les chargements (le temps entre deux écrans),
la réactivité (`BOZO_LATENCY=1`, `[latency]` : de la lecture de la manette par le jeu à la fin de l'image qu'il en
fait ; l'attente du rafraîchissement de l'écran et l'écran lui-même s'y ajoutent) et, au 4e passage seulement
(`BOZO_STATE_BENCH=1800`, ses petites saccades à part), les sauvegardes d'état en mémoire pour le rollback (`[state]
bench` : temps, taille, pages de 4 Ko changées d'une image à l'autre). Moteur : `bozoengine-measures.patch`.

## La preuve du déterminisme : `Determinisme.bat` (09/12)

Le robot joue deux fois le début de son parcours (5 minutes chacune, sur une copie neuve de la carte, en mode
déterministe), et le moteur note une empreinte de l'état du jeu toutes les 60 images (`BOZO_STATE_HASH=60`,
`[state] hash frame N guest <empreinte>`) dans `determinisme_1.txt` et `determinisme_2.txt`. Identiques du début à la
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

## Enregistrer un parcours : `Enregistrer.bat` (09/12)

**Résultat (09/12)** : la partie de Harry (menus, Versus contre l'ordinateur, combat) rejouée par
`DeterminismeCombat.bat` est identique à sa partie à chaque empreinte (107 sur 107, jusqu'à l'image 6 540), et les
deux rejeux entre eux (108 sur 108) : **SC3 est déterministe sur le portage, combat et IA compris.** Puis sur toute
la durée (rejeu réglé jusqu'au Alt+F4 de Harry, image 7 060) : partie et rejeux identiques, 116 empreintes sur 116 ;
captures du rejeu (`combat_captures_1`) : le dernier round fini sur une sortie de ring, l'animation de victoire
commencée là où Harry a fermé. Pour voir un replay jusqu'à l'écran de victoire, attendre 5 à 10 s avant de fermer. Trois pièges
corrigés en route : la manette lue une fois par image, le jeu ne recevant que ce que le script redonnera (sticks et
pressions), l'éclat du soleil sans la carte graphique.


Harry joue le parcours lui-même (le chemin jusqu'à un Versus contre l'ordinateur, puis le combat), à vitesse normale
mais en mode déterministe (`PS2X_DETERMINISTIC=1`, `SC3_PACED=1` : freiné à l'écran malgré tout), sur une copie
neuve de la carte du robot. Ses boutons (croix directionnelle et boutons, pas les sticks) sont notés image par image
dans `enregistrement.txt` (`SC3_PAD_RECORD=<fichier>`, au format `--pad-script`), puis rejoués à l'identique par
`Determinisme.bat` : pas d'attente à deviner, un vrai combat dans le test.

Pendant l'enregistrement, le jeu ne voit que ce que le rejeu lui redonnera : les boutons du joueur 1, pris une fois par image, sticks centrés (la croix directionnelle pousse le stick gauche au bout) et pressions pleines, comme le script ; le stick n'est donc pas utilisable pour jouer pendant un enregistrement.
