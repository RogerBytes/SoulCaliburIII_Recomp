# À faire

Les prochaines missions, dans l'ordre. Une ligne cochée quand c'est fait (et noté au journal, 13).

Le banc d'essai contre PCSX2 a sa propre documentation : son fonctionnement dans le fork du moteur (BozoEngine, branche `bench`, `docs/bench`), le journal des écarts de SC3 dans « 18 - Banc, journal SC3 ».


## Missions suivantes (notées le 07/12/2026)

1. [ ] **Les trois détecteurs, avec `Detection.bat`** (écrits le 07/12, à tester) : **le journal `[sc3:missing]`** (le build du 07/12 à 13 h venait de `797f2d1`, avant ce journal : à refaire) : jouer normalement (sans F12), puis lire les lignes `[sc3:missing]`
   d'`erreur.txt` : les effets que le jeu demande et que le portage ne trouve pas (voir 09 - Outils de capture).
2. [ ] **Textures 2D sans version HD** (`[sc3:nohd] 2d`, écrit, à tester) : le même principe, en continu et sans F12 : noter chaque texture 2D affichée
   qui n'a pas de remplacement dans le pack HD (pas upscalée), une fois par texture et par écran, pour compléter le pack.
3. [ ] **Textures 3D sans version HD** (`[sc3:nohd] 3d`, écrit, à tester) : la même chose pour les textures 3D (décors, personnages, effets) affichées
   sans remplacement dans le pack HD.

## Triche

- [x] Toutes les triches éteintes par défaut, même lancé avec Cheats.bat (09/12).

- [x] Faire de la triche de `Cheats.bat` (gauche invincible, droite en un coup) une vraie option dans un onglet Cheats du menu F2, éteinte à chaque lancement (07/12) ; sa case renommée « Fights: I can't lose, the opponent falls at a blow » (09/12).
- [x] Combats : un coup reçu par le combattant de gauche met celui de droite KO, un ring out de la gauche devient celui de la droite (09/12, vérifié en jeu) : la sortie d'un combattant à son adresse + 0x37CC (0 en jeu, 1 KO, 3 ring out).
- [x] Chronique de l'Épée, sur la carte (09/12, vérifié en jeu) : forteresses ennemies au premier coup, les miennes imprenables (table à 0x539394, 0x4C chacune : solidité +8, maximum +0xC, camp +0x28 ; le camp du joueur change d'une chronique à l'autre : pris à l'arrivée sur la carte, le camp qui tient le moins de forteresses) ; mes unités sans perte de vie (*(0x537E80) + 0x131B0, 0x18 chacune), les ennemies au premier coup (*(0x537E80) + 0x135A0, 8 par personnage).
- [x] Retiré : la marque permanente `cheats_used` (sc3.ini) (09/12). Règle retenue pour le multi : personne n'est refusé, les triches se coupent d'elles-mêmes pendant une partie en ligne (cases grisées), et reviennent en solo.
- [x] Abandonné (09/12, trop long pour ce qu'il apporte) : la carte de la chronique accélérée (le PC plafonne à environ 90 images par seconde sur la carte : à peine 1,5 fois plus vite, saccadé), la vitesse des seules unités du joueur, passer les dialogues et les animations de la carte.
- [ ] Onglet Cheats : une option « Tout déverrouiller » (personnages, armes, costumes, arènes, modes, bonus) ; trouver où le jeu garde ces déverrouillages.
- [ ] **Récompense de fin de la Chronique de l'Épée** (idée du 09/12) : la finir débloque Night Terror, Abyss et Inferno (les personnages ajoutés par R-AE, sans récompense de base). **À demander d'abord à l'auteur de R-AE (Zephix)** : est-ce une bonne chose dans le portage ? Même recherche que « Tout déverrouiller » (où le jeu garde les déblocages).
- [ ] Le netplay, quand il existera : couper toutes les triches d'office pendant une partie en ligne ; vérifier à la connexion que les deux joueurs ont la même version et le même jeu ; comparer régulièrement un résumé de l'état du combat (une mémoire modifiée chez l'un désynchronise le match, qui s'arrête).
- [ ] La branche `feature/cheats` d'Arzaroth (le projet principal, d01f00e) fait déjà « pas d'IA », vie infinie et KO en un coup par les combattants (`addr::Fighters` + i × taille, vie à +0x37E4, pleine à +0x37E0) : nos adresses (0x4BB724, 0x4D8EA4) sont les mêmes. Aligner notre triche sur la leur avant toute PR.
- [ ] Versus local plus solide : repérer le mode Versus dans la mémoire du jeu (aujourd'hui : la triche s'arrête quand la manette 2 appuie sur un bouton). Règle : triche seulement en mode 1 joueur, jamais en versus local ni en netplay.

## Relevé pendant la collecte (07/12)

- [x] Plantage d'Astaroth costume 8 (R-AE alpha, aussi celui « après 1 h ») : 0x1B4460 écrit à 0xFFFD3EC4. Contournement R-AE seulement (07/12) : l'appel sauté, noté `[sc3:rae]` ; vérifié : plus de plantage, mais sa bouche ne bouge plus (elle bouge avec ses autres costumes) : mémoire relevée (ram_bad.bin) : derrière les 4 cases de mouvement du combattant (0x4B7F40 + 0x620, 0xB0 chacune), des données de modèle 3D (les mêmes qu'en 0xDD9970) : le modèle du costume 8 déborde sur les données du combattant. Réponse de Zephix : connu, c'est un reste (le Golem d'Urban Reign) qui ne devrait pas exister. Garde-fou gardé ; le retirer quand le costume aura disparu de R-AE.
- [x] Chroniques (16:9 Moderne) : le sélecteur et les points du chemin à côté de leur cible : laissés où le jeu les met (07/12, à vérifier en jeu).
- [x] Chroniques : les effets de réparation des bâtiments pas toujours sur leur bâtiment (corrigé le 07/12, à vérifier). Mini-carte : identique aux trois zooms, rien à corriger (07/12).
- [ ] Nightmare : un coup qui fait exploser autour de lui ne montre que des volutes d'air (traits blancs), ni flammes ni boules d'explosion (09/12) ; aucune page manquante notée dans erreur.txt à ce moment-là : un effet laissé de côté pour une autre raison, à chercher.
- [ ] Bras d'un personnage en partie vide en combat : les morceaux 3D notés `[sc3:missing] 3d` (textures 64×8 hors du pack, modèle 0x1818800, routine 0x2b0) — repêchés dans la RAM du jeu et ajoutés au pack (`scripts/sc3_texture_extra.txt`) le 09/12 ; le 16×8 vérifié en jeu (sélection), les 64×8 à voir passer (`[sc3:textures] … read from the game's uploads` ou plus aucun `[sc3:missing] 3d`). Voir 15.
- [ ] Trier les textures 3D sans HD : séparer les vraies manquantes des textures recolorées en direct (créateur, costumes), qu'aucun pack ne peut contenir.

## Relevés du 07/12 au soir (F12 à refaire avec le relevé sur deux images)

- [x] Création : le dernier slot de la liste des équipements vide (corrigé le 07/12, à vérifier).
- [x] Création : liste ouverte, ses textes sautent de gauche à droite (corrigé le 07/12, à vérifier).
- [x] Entrer votre nom : lettres collées à gauche (corrigé le 07/12, à vérifier). Pas de barre d'aide sur cet écran : à comparer avec le jeu d'origine.
- [x] Sélection : cadre des persos bonus, flèches symétriques (corrigé le 07/12, à vérifier).
- [ ] Sélection : les nuages du fond sautent par moments.
- [x] Sélection : l'épée de Raphael tremble aussi en Standard : c'est le jeu, on n'y touche pas.
- [x] Écran d'attente des sauvegardes rapides : notre cadre, « Veuillez patienter », spinner dessous, plus gros (07/12, à vérifier). Reste : sans son.
- [ ] Capture de mission (bandeau bleu / rouge) : la barre d'aide saute. Rien vu dans le relevé (bande stable à une ligne) ; F12 à refaire au moment du saut.

- [x] Vidéo d'intro passée : APPUYEZ SUR LA TOUCHE START apparaissait par-dessus (corrigé le 07/12, à vérifier).

- [x] Choix du mode : le premier O de CHOIX tranché net sur sa gauche (corrigé le 07/12, à vérifier).

- [x] Choix du mode : le O de Options tranché à gauche : il l'est dans la police du jeu elle-même (texture d'origine et pack HD) ; natif, pas touché (aucune retouche de texture).

## Relevés du 08/12 (à rappeler sur demande)

Bugs :
- [ ] Une arène qui ne charge pas, souvent après en avoir chargé plusieurs d'affilée (mode Entraînement par exemple).
- [ ] La musique de la sélection des personnages s'arrête au bout d'un moment.

Améliorations possibles :
- [ ] Un effet de lumière passe à travers certains murs : l'arène d'Égypte et l'arène sur le radeau qui flotte.

Idée :
- [ ] Polices de remplacement choisies (8 déc.) : menus (Solo, Combat VS, Options, livres…) → Forum ; aides et descriptions (Confirmer, Retour, textes du livre) → BIZ UDMincho Bold (polices libres Google Fonts). Titres non concernés.
  - [x] Police des menus (8 déc.) : EB Garamond SemiBold (remplace Forum, qui n'a pas de semi-gras), contour noir fin
  - [x] Police des aides validée (8 déc., soir) : BIZ UDPMincho Regular 90 % avec le halo doux des menus au lieu du contour fin (EB Garamond Medium essayé, refusé)
  - [x] Police 3D verrouillée (8 déc.) : Della Respira, couleurs = rampe mesurée sur le titre du jeu sans pack HD (référence pour toutes ses couleurs), haut et bas assombris en dégradé, 75 % de large, 108,5 % de haut (haut fixe), 85,5 % de taille, gras 8,55, espacement 0,12 em (proportions verrouillées), taillée en toit, ombre douce décalée — ne plus toucher à la police ; seulement placement, couleurs, effets et ombres plus tard
  - [x] Proportions de la police 3D verrouillées (8 déc.) : 75 % de large, 108,5 % de haut (haut fixe), 85,5 % de taille, gras 8,55, espacement 0,12 em — reste l’effet métal / brossage
  - [x] Police de texte verrouillée (8 déc.) : BIZ UDPMincho Regular, capitales 12,15 (−10 %, pas plus gros), +1 texel d'épaisseur, espacement 0,05 em (espace rendu + un peu), sans ligatures fi/fl, ombre douce des menus
  - [x] Chrono verrouillé (8 déc.) : Della Respira taillée or un peu orangé (250, 192, 96), 3x plus gras, 1,375 de large, hauteur du jeu, chiffres centrés sur leur dessin, écart 0,15 em, centré sur la jonction des volutes (+1,5 px), ombre des titres — ne plus y toucher
  - [ ] Base des polices validée (8 déc.) : reste les corrections de détail — texte de la barre d’aide pas centré, polices qui sautent, centrage des éléments du haut ; aide des combats, écran Options, accents des titres, autres écrans
  - [x] Menu mode de jeu et listes des livres (Solo…) en TrueType validés en jeu (8 déc.) : espacement GPOS de Forum, contour fin, soulignement natif de la police, ombre de la ligne choisie collée (1,5 / 1,1), 25 %, adoucie
  - [x] Style validé en jeu (8 déc.) : EB Garamond SemiBold (halo doux 0,65, 2,25 / 5,25) et titres Della Respira acier taillé en toit (halo 0,65, flou 9, décalé bas-droite) — restent les réglages de hauteur et de centrage écran par écran
  - [ ] Titres : lire les accents des gros caractères (sprites à part) — il faut une F12 sur un titre accentué
  - [ ] Étendre aux autres écrans un par un (à vérifier à chaque fois), puis aux aides (BIZ UDPMincho Regular)
- [ ] Finir la Chronique de l'épée débloquerait le cheat « sauvegarde complète » (tout déverrouiller).

## Multijoueur (pour plus tard)

- [ ] Proposer aussi le jeu en LAN (réseau local), en plus du netplay par Internet.

## En attente

- [ ] Boutique : les modèles 3D de l'aperçu (armes) entrent à moitié dans le mur du fond. Cause pas encore trouvée :
  dans la boutique (Stats.bat), appuyer sur F3 jusqu'à ce que l'arme de l'aperçu disparaisse, puis F12 (la routine
  cachée est notée dans `erreur.txt`), pour savoir quels dessins avancer.

- [ ] Fond rouge et bleu des Chroniques (derrière les camps, au début d'un combat) : manquant, à rechercher avec
  `[sc3:missing]`.

## Pour plus tard : outils réutilisables pour d'autres jeux (idée, rien d'urgent)

Pour Soul Calibur III, c'est fait : rien à faire ici. Si un jour on porte un autre jeu PS2, deux mécanismes peuvent être sortis de SC3 et rendus génériques (BozoEngine ou un module commun) :

- [ ] Polices TrueType : la mécanique (repérer un texte dessiné lettre par lettre, relire chaque lettre dans la page de police, reconstituer la ligne, la redessiner avec une vraie police : ombre douce, taillé 3D, centrage, pas de sursaut). Propre à chaque jeu : la carte de sa page de police (case → lettre, encres) et le choix des polices et réglages.
- [ ] Boîte noire F12 (`[sc3:jolt]`) : les déplacements des 3 dernières secondes, avec les allers-retours signalés.

## Netplay : prochaine vérification avant de le concevoir (09/12)

Le déterminisme sur **deux PC différents** (procédure dans « 12 », « Où on en est ») : trouver quelqu'un qui possède
le jeu, de préférence avec un processeur d'une autre marque. Avant de concevoir le netplay.

## Les autres jeux sur BozoEngine (discussion du 09/12)

- **Ce qui sert aux autres jeux** : tout ce qui est dans le moteur (réactivité, vitesse, son, outils), une fois
  remonté aux auteurs de BozoEngine (« 01 », « À remonter »). Ce qui est dans le portage (polices, textures,
  recoloration, pack 3D, robot) reste à SC3, les idées se réutilisent.
- **Way of the Samurai 2 sur BozoEngine** (au lieu de decomp_wots2, peu fiable et abandonné) : recommandé, après les
  étapes en cours de SC3. Avantages : tout notre travail du moteur, le français d'office (l'exécutable de l'ISO PAL
  FR est recompilé tel quel). Coût : le branchement au PC est à écrire (affichage, effets, films, son, menus ; pour
  SC3 il existait déjà, fait par Arzaroth : ~566 commits, ~42 000 lignes dans `bozo/port`, sans aucune émulation,
  PCSX2 seulement comme référence). Premier pas peu coûteux : passer son exécutable dans `bozo-recomp --census`
  (le code se traduit-il entièrement, quelles bibliothèques manquent) pour une vraie estimation.
- **Moins d'allers-retours** pour un nouveau jeu : un lanceur qui fait tout seul (comme `Robot.bat`), les
  enregistrements du moteur (`bozo-run`, `bozo-replay` : enregistrer une fois, rejouer et vérifier automatiquement), la
  comparaison automatique avec PCSX2 ; le plus gros gain : pouvoir lancer la compilation et le jeu sur le
  PC de Harry (aujourd'hui, accès aux fichiers seulement).
- **Les autres projets** (09/12) : PS2Recomp (ran-j, expérimental, remplacé par BozoEngine pour SC3),
  ps2-native-recomp (traduit le code, émule le reste : God of War II joué en entier, pas encore plus rapide que
  PCSX2), PS2Native. BozoEngine : zéro émulation, donc rapide et modifiable (rollback, latence, HD) ; plus de
  branchement par jeu.

## Outils prêts à lancer (09/12)

- [ ] Compiler (bloc de 02, avec `bozoengine-recolour`, `-measures`, `-speed`), copier `sc3.exe`.
- [ ] `Export.bat` (liste des variantes 2D), puis les ranger (06, « Compléter le pack », étape 3).
- [ ] `Robot.bat` une fois : caler son parcours sur son journal.
- [ ] `Bench.bat` (1 h, PC libre) : les chiffres de l'optimisation et du rollback.
- [ ] `Determinism.bat` (2 × 5 min) : la preuve du déterminisme (10).
- [ ] Après chaque compilation : `Robot.bat` puis `sc3_regression.py` (le test de non-régression, 09).
- [ ] **Priorité juste après les bancs** (décidé le 09/12) : les registres du processeur de la PS2 gardés dans ceux du
  PC dans le code traduit (le traducteur du moteur, `recompiler/src/emitter.cpp` ; détail : « Le grand levier du
  moteur » plus bas). Avant : le banc de référence et le A/B du scratchpad. Après : un banc (le gain), la preuve du
  déterminisme (les mêmes empreintes) et le test de non-régression (les mêmes images).
- [ ] Juste après le calage du robot : **comparer le portage à PCSX2**, automatiquement. L'outil existe déjà dans le
  dépôt (le projet d'origine), `reference/pcsx2/` : `routes.py` (parcours au script de manette), `p2drive.py` (pilote
  PCSX2), `compare_route.sh` (le même parcours sur les deux, calé sur les changements d'écran), `compare.py` (les
  captures comparées image par image). Un effet manquant (l'explosion de Nightmare, les éclairs d'Abyss…) ressort
  comme une grosse différence à un endroit précis. À adapter : les parcours à la PAL R-AE (les mêmes que le robot),
  le portage Windows sous Wine (ou la version Linux), le PCSX2 de Harry (flatpak), la comparaison en Standard, 4:3,
  sans pack HD.

## Premier passage du robot (09/12)

- Fini sans plantage (74 400 images) ; **aucune texture sans HD ni page manquante** sur son parcours ; la recoloration
  HD vue en jeu (créateur de personnage).
- Parcours raté : il revenait en arrière avec ROND, qui **confirme** en PAL (« ✕○ Confirmer, △ Retour ») ; entré
  dans les Chroniques, nouvelle partie, ~11 min dans la création de personnage, puis la carte des Chroniques. Corrigé :
  TRIANGLE pour revenir (`robot_menus.txt`, copié dans le dossier du jeu) ; à revoir au prochain passage.
- **Bug de police** : écran des instructions des Chroniques, « UNITÉ SÉLECTIONNÉE » affiché « UN I TÉ SÉ LECT I
  ONNÉE » (capture `frame_066600.png`).
- **Ralentissements** : par moments 22-25 ms par image dans la création de personnage (images ~15 750, 23 270,
  30 800, 38 400 : tous les ~7 500), 30-60 ms sur la carte des Chroniques (54 300-61 000). À voir avec le banc
  (chargement des textures HD sur le fil du jeu ? « 655 loaded, 1.2 ms each »).

## Bugs notés le 09/12 (à reprendre ensemble, rien de corrigé)

- [ ] Le son du « PARFAIT » n'est pas joué.
- [ ] Le coup final « Impact » (l'onde du KO) : sans doute ovale au lieu de rond.
- [ ] Le spinner de chargement : réfléchir à ce qu'on pourrait en faire.
- [ ] Les fonds 2D des missions : leur rendre leurs proportions.
- [ ] « APPUYEZ SUR START » pas centré.
- [ ] Missions : l'effet de bombe décalé.
- [ ] Inferno : ses flammes décalées.
- [ ] Abyss : l'effet de son ventre décalé, et ses éclairs quand ils explosent dans le ciel.
- [ ] Fiche personnage, voix : un bug d'interface.
- [ ] Galerie : barre d'aide à trois lignes.
- [ ] Didacticiel : bloqué au premier dialogue de la chouette.
- [ ] Barre d'aide des infos du personnage.
- [ ] Polices modernes : beaucoup de lignes ont bougé (taille et place) — idée : le portage note dans erreur.txt la place et la taille de la ligne du jeu et de la nôtre, et un pilote de manette automatique passe tous les écrans la nuit ; puis tout corrigé d'un coup.
- [ ] Upscale à finir, deux sortes : 3D (arènes, armes, personnages, équipement du créateur) et 2D (interface et polices, dont les polices bleues) ; refaire l'export pour les nouvelles textures (en cours : recoloration HD, Export.bat).
- [ ] Arène du temple souterrain : le bas d'un pilier sans HD (texture non upscalée, ou un effet).
- [ ] Les noms des personnages sous les barres de vie : à refaire au propre (des caractères, pas des noms entiers).
- [ ] Retrouver les différentes polices du jeu parmi les textures upscalées (recherche), et les montrer côte à côte.
- [ ] Récompense de fin de la Chronique de l'épée : débloquer les personnages bonus (à demander à Zephix, déjà noté plus haut).

## Optimisation (09/12)

**Le plan, dans l'ordre, avec ses commandes et ses vérifications : « 16 - Plan d'optimisation ».**

Quatre axes :

- [ ] **Réactivité** : le temps entre l'appui sur un bouton et l'image à l'écran (mesure à ajouter : un parcours au script de manette).
- [ ] **Fluidité** : des images régulières, sans micro-freezes ni accrocs.
- [ ] **Temps de chargement** : arènes, menus, entrées en combat.
- [ ] **Légèreté** : ce que le jeu demande au processeur et à la carte graphique (PC modestes, netplay plus tard).

Méthode : une fois l'upscale fini, `Bench.bat` (15 min seul, les démonstrations de l'écran titre, mêmes mesures à chaque version ; « 10 - Outils de mesure ») ; une partie normale avec `Stats.bat` (pas pendant l'upscale :
la carte graphique occupée fausse les mesures) ; on analyse les mesures et on optimise ensuite. Règle : aucune
optimisation ne doit baisser la qualité graphique.

### Viser directement le rollback (09/12)

But : un netplay avec rollback, chaque optimisation choisie pour ça dès le départ. Règle absolue : rien ne change
le gameplay (le combat calculé exactement comme sur PS2 — c'est aussi ce que le rollback exige) ni les graphismes
(captures comparées avant / après chaque optimisation : une image qui change, l'optimisation refusée).

Les trois conditions, dans l'ordre :
1. **Rejouer des images sans les dessiner, très vite** : savoir ce que coûte la logique pure du combat (sur les
   ~6 ms du code du jeu par image, mesure `[sc3:costloop]` en place), puis la rendre la plus rapide possible.
2. **Sauvegarder et recharger l'état en une fraction de milliseconde** : les sauvegardes d'état existent (F5) mais
   sont trop lentes (32 Mo de mémoire PS2) ; ne garder que ce qui change.
3. **Les deux PC calculent exactement la même chose** (le moteur a un mode déterministe) : le prouver sur de longues
   parties.

Estimation (09/12) : netplay avec délai d'entrée ~80 % ; rollback léger (2-3 images) ~60 % ; rollback complet
(7 images et plus) ~40 %, selon les trois points ci-dessus. Plan : le netplay avec délai d'abord (solide), le
rollback ajouté par-dessus à mesure que l'optimisation libère du temps ; chaque gain vérifié par `Bench.bat`.

Ce qui joue pour nous : GGPO (la bibliothèque de référence du rollback, 2006) en open source depuis 2019 ; Slippi
(le rollback ajouté à Super Smash Bros. Melee, un jeu GameCube jamais prévu pour ça) comme modèle proche ; des
processeurs bien plus rapides qu'il y a dix ans ; un portage en code natif, bien plus rapide qu'un émulateur pour
rejouer des images.

Prêt aussi (09/12) : `patches/bozoengine-call-cache.patch`, le cache des appels par pointeur de fonction, à mesurer
après le scratchpad (« 16 », étape 2 bis).

Prête, pas encore dans le bloc de compilation (09/12) : `patches/bozoengine-scratchpad.patch` — les accès du code du
jeu à la mémoire rapide de la PS2 (le scratchpad, 16 Ko à 0x70000000) faits sur place comme ceux de la RAM, au lieu de
deux appels de fonction par accès (mêmes octets ; testé hors du jeu). À mesurer en A/B : un `Bench.bat` sans (la
référence), puis la ligne ajoutée au bloc (`git apply --reverse --check patches/bozoengine-scratchpad.patch
2>/dev/null || git apply patches/bozoengine-scratchpad.patch`), un `Bench.bat` avec. Elle touche `ops_mem.h`, que tout
le code traduit du jeu inclut : cette compilation-là recompile tout le code du jeu (plus longue).

Le grand levier du moteur (09/12, lu dans le code traduit) : chaque registre du processeur de la PS2 vit dans la
mémoire (`ctx`), relu et réécrit à chaque instruction (`BZ_D(n)`, `BZ_F(n)`) ; le compilateur ne peut pas les garder
dans les registres du PC (il ne sait pas que la mémoire du jeu ne les recouvre pas). Les garder dans des variables
locales le temps d'un bloc rendrait le code du jeu (les ~6 ms) nettement plus rapide : un gros travail dans le
traducteur du moteur (`recompiler/src/emitter.cpp`), à n'entreprendre qu'avec les chiffres du banc, et à vérifier par
la preuve du déterminisme (les mêmes empreintes avant et après). Les appels entre fonctions, eux, sont déjà directs.

Le son (09/12, relu dans le moteur, `app/audio_device.cpp`) : une file de 64 ms devant la carte son ; quand le jeu
pousse trop d'un coup (après une saccade : un chargement), ce qui dépasse 64 ms est jeté — un claquement ; quand il
pousse trop peu, la carte son tombe à sec — un craquement. `Bench.bat` relève les deux (`[audio] queue … underruns …
dropped …`, `SC3_AUDIO_STATS`) : à lire avec les craquements des crédits ; les saccades des chargements, déjà
réduites (`bozoengine-speed.patch`), en étaient une cause.

Limitations connues du projet d'origine (README, « Known limits ») : aucune ne freine le jeu. À garder en tête :
- le son n'a jamais été testé sur un vrai appareil (les craquements des crédits) ;
- une douzaine de programmes de dessin 3D non traduits : jamais utilisés dans les journaux (un morceau qui en
  aurait besoin serait noté `[sc3:mesh] ... routine`) ;
- Windows jamais testé avec une vraie carte graphique ni une manette (le « moins de 60 images/s » du README venait
  d'un rendu sans carte graphique).

## Polices modernes : la vraie police 3D du jeu (idée du 09/12, après l'upscale)

- [ ] Refaire la police des gros titres du jeu (ses vraies lettres, que les joueurs connaissent) en OTF vectorisé,
  **fabriqué sur le PC du joueur depuis son disque à la compilation** (comme les packs : rien du jeu distribué), puis
  notre effet 3D (acier, arête, halo) par-dessus au lieu de Della Respira. Le corps des lettres séparé de leur contour
  noir et de leur ombre (des indices de couleur différents sur la page du jeu) : seul le corps vectorisé, le contour et
  l'ombre faits par notre effet. Lettres de 46 pixels dans le jeu : tracé réglé pour garder les angles vifs. D'abord un
  aperçu côte à côte (original du jeu, vectorisé, vectorisé avec notre effet) avant toute décision.
  (Décalquer la police pour la distribuer ne la rendrait pas libre : droit d'auteur, Bandai Namco.)

## Idée : des ombres modernes en combat (09/12, amélioration possible, rien de prévu)

Le constat de Harry : les ombres ne correspondent pas toujours aux modèles, c'est grossier ; les armes surtout (pas
toutes pareilles, certaines ombres bien plus grosses et épaisses que l'arme).

Aujourd'hui : des volumes d'ombre (`sc3_offscreen.cpp` : 0x1F70E0 préparation, 0x1F8598 le volume de chaque objet,
0x1F7530 le comptage, 0x1F6C48 l'assombrissement ; le comptage est le stencil du Renderer). Chaque objet a sa forme
simplifiée projetée, l'image assombrie d'une seule teinte là où elle tombe : bords nets, teinte uniforme, forme
approximative (d'où les armes trop épaisses).

L'idée : les remplacer par des ombres calculées depuis la lumière (« shadow maps ») sur les vrais modèles que le
portage dessine déjà (maillages et direction de la lumière du jeu connus) : forme fidèle (armes, cheveux,
vêtements), bords doux, ombre possible sur le personnage lui-même.
- Purement visuel : le combat et le déterminisme ne changent pas ; un peu de temps de rendu par image.
- En option (ombres d'origine / modernes), aperçus à côté de l'original.
- Plusieurs jours de travail.

## Idée : autres améliorations du rendu (09/12, possibles, rien de prévu)

La règle de Harry : changer le rendu pour le rendre plus joli, oui ; jamais rien qui touche le combat ou le netplay.
Tout ici n'est que de l'affichage (deux joueurs en ligne peuvent même avoir des réglages graphiques différents).
Déjà là : MSAA (Harry joue en x16), suréchantillonnage, filtrage anisotrope.

- **Occlusion ambiante (SSAO)** : assombrit doucement creux et contacts (pieds au sol, plis, coins), avec la
  profondeur de l'image. Les arènes ont déjà leur éclairage peint : deux dosages internes (personnages, arènes),
  réglés une fois avec les aperçus ; pour le joueur, une seule option. Après les ombres.
- **Éclairage par pixel sur les personnages** : le jeu calcule la lumière par sommet (reflets « par plaques ») ;
  par pixel, reflets plus propres sur armures et armes.
- **Bords découpés** (cheveux, herbe, grillages) : le MSAA ne les lisse pas, même en x16 ; « alpha to coverage » les
  adoucirait. Seulement si des escaliers s'y voient.
- **Traînées d'armes plus lisses** (la signature de Soul Calibur) : le jeu les dessine avec peu de points, angles
  visibles en haute résolution sur les grands arcs ; ajouter des points intermédiaires sur une courbe (arcs ronds),
  sans changer leur durée ni leur forme. À trouver : où le portage reçoit leurs points.
- **Halo plus doux** : la lueur du jeu (armes, effets, lumières) passe par un flou rudimentaire (moitié puis quart
  de l'image, `sc3_offscreen.cpp`, 0x1725C0) ; un vrai flou de qualité, même couleur et même force.
- **Ordre proposé** : d'abord les effets cassés (explosion de Nightmare, effets décalés de la liste des bugs du
  09/12), puis les ombres, les traînées, le halo, l'occlusion ambiante, l'éclairage par pixel.
- Déconseillé : l'illumination globale (arènes pré-éclairées par Namco, pas d'informations pour tout ré-éclairer ;
  l'occlusion ambiante donne l'essentiel).

## Idée : la Soul Calibur de Siegfried (09/12, après l'upscale, l'optimisation et les bugs)

- [ ] Remplacer le modèle de l'arme ultime de Siegfried (la Soul Calibur) par un modèle plus proche de celle de
  Soulcalibur II. Deux pistes :
  - **celle de Xianghua dans SC3** (sa Soul Calibur ressemble à celle de SC2) : déjà au format du jeu, rien à
    convertir ; mais c'est une épée à une main, courte, et Siegfried tient la sienne à deux mains (la poignée trop
    courte pour la seconde main, la lame plus courte que sa portée réelle : les touches restent celles de son arme, le
    modèle est seulement dessiné) : l'agrandir le long de la lame et caler la poignée sur sa main ;
  - **celle de SC2** (Soulcalibur II HD Online, la copie de Harry) : extraite et convertie sur son PC, rien distribué.
  Une arme est le cas le plus simple : un objet rigide fixé à la main. Vérifier la traînée lumineuse des coups.
  Premier essai du mécanisme des armes personnalisées prévu pour le netplay.

## Soir du 09/12 : où on en est, la suite

**Fait ce soir** (détails : 09, 10, 13) : l'onglet Debug de F2 (mesures, détection, relevé F12, dump des textures,
captures ; en direct, gardé dans `debug.ini`, sans coût décoché) ; tout le débogage dans `debug/` du dossier
utilisateur (`no_hd`, `dump`, `captures`, `bench`), les journaux dans `logs/`, plus rien à côté du jeu ; les .bat
remplacés par l'onglet retirés (Detection, Triche, Stats, Test2D, TestVideo, Surveillance, FonduVanilla, Ecart,
Chemin, Dump) ; polices modernes en arrière-plan ; films d'aperçu du menu des modes sans blocage ; upscale des textures
coupé et grisé avec un pack ; mesures écrites par un fil à part ; banc sans les films de l'écran titre ; pack HD léger
(2x) pour le téléchargement ; dossier `SC3 RAE 03` nettoyé (export `textures`, `interface_hd`, `sans_hd`, vieux
journaux).

**Ensuite, dans l'ordre** :
1. Analyser le banc (lancé le 09/12 au soir) : la référence. Vérifier au passage que les hooks 3D sont de nouveau
   comptés dans `[sc3:cost]` (voir 10, « Pistes ouvertes »).
2. Vérifier, avec Measures, le menu des modes curseur tenu (films d'aperçu corrigés, pas encore vérifié en jeu).
3. Le combat au budget : 14 à 17 ms de calcul pour 16,7 (58 images/s, petits trous de son en combat). Le plan 16
   (scratchpad, cache des appels, registres, hooks 3D sur plusieurs cœurs). Piste d'attente à peser : une file son
   plus tolérante (voir 10).
4. Se remettre à jour avec la branche officielle de BozoEngine (on est sur 0.1.0), adapter nos patchs.
5. Les pull requests vers BozoEngine, une par sujet (liste ci-dessous).
6. Les tests de déterminisme des autres testeurs (RESULTn.txt dans `determinisme/`).

**Pull requests prévues vers BozoEngine** (une par sujet, après la remise à jour) :
- la réverbération (dépassement trouvé par UBSan, `mul15` sur 64 bits) ;
- le déterminisme (`PS2X_DETERMINISTIC` coupe tout le temps réel), les empreintes d'état (`BOZO_STATE_HASH`), les
  vidages d'état (`BOZO_STATE_DUMP`), la comparaison à une référence (`BOZO_STATE_REFERENCE`) ;
- les mesures (`BOZO_LATENCY`, `BOZO_STATE_BENCH`) et leurs drapeaux en direct (`bozo/app/live_debug.h`) ;
- l'upscale coupé avec un pack complet (`ui::setUpscaleOffWithTexturePack`) ;
- le bouton Quitter, les options vidéo (onglets de port, options vidéo d'un port) ;
- le cache des appels indirects et le scratchpad, une fois mesurés ;
- l'horloge (le calage sur l'heure prévue, voir 10) ;
- à écrire pour le moteur : `BOZO_WATCH` (qui modifie une adresse de la mémoire, l'idée de `SC3_WATCH`) et une file
  d'écriture du journal à basse priorité dans le moteur lui-même (l'idée de `sc3_log.h`, utile à tous les jeux).

**Idée (Harry, 09/12)** : une méthodologie de portage tirée de celui-ci (les outils à mettre en place dès le premier
jour, dans quel ordre, les pièges), à écrire par Harry dans ses documents, pour Way of the Samurai 2 et les suivants.

## Où on en est à la fin du 09/12 (pour reprendre)

**À faire en premier, dans l'ordre :**
1. **Lutris lance `Bench.bat` au lieu de `Launch.bat`** (les parties du soir sont dans `debug/bench`) : remettre
   `Launch.bat` dans Lutris (Configurer, Options du jeu, Exécutable).
2. **Le build sans scratchpad** (le bloc de 02 tel quel, avec la ligne qui retire le scratchpad déjà appliqué :
   `git apply --reverse patches/bozoengine-scratchpad.patch` s'il l'est), puis `DeterminismFight.bat` : le rejeu
   doit retomber sur la sortie de ring de l'enregistrement (capture `debug/bench/fight_captures_1/frame_007050.png`)
   et sur ses empreintes.
   - Oui : le scratchpad est en cause, le réparer (16, étape 2, « comment le réparer »).
   - Non : un autre changement du 09/12 casse le déterminisme : les retirer un à un (films d'aperçu :
     `sc3_movies.cpp` ; polices en arrière-plan : `sc3_fonts.cpp` ; mesures et `Timed` : `sc3_loads.cpp`,
     `sc3_frame.cpp` ; `live_debug.h`) et rejouer à chaque fois. Le plus suspect alors : les mesures allumées (la
     case Measures dans `debug.ini`) pendant le rejeu, à couper pour le test.
3. Vérifier le menu des modes curseur tenu (films d'aperçu corrigés, pas vérifié en jeu).

**Ce qui est mesuré et sûr (09/12)** :
- En combat joué : 15 à 18 ms de calcul par image pour 16,7 (hooks 3D 7-8,5 ms, code du jeu 6-7,5). Sous 14 ms,
  aucun manque de son ; au-dessus, des petits trous. Le banc (démos) est plus léger : mesurer dans des combats joués.
- La moitié des « pics » du banc venait de la mesure elle-même (recherche du chrono), corrigée.

**Ce qui pourrait marcher ensuite, pour gagner du temps en combat** :
- le scratchpad réparé (−1 ms, mesuré) ;
- le cache des appels indirects (prêt, à essayer après le scratchpad, une nouveauté à la fois, toujours suivie de
  `DeterminismFight.bat`) ;
- la 3D sur plusieurs cœurs (2 à 3,5 ms, étude dans 16) : une séance dédiée, vérifiée au robot ;
- les registres (étape 3 du plan 16, le gros levier pour le code du jeu) ;
- en attendant : une file son plus tolérante (10, « Pistes ouvertes »).

**Règle tirée du soir** : toute optimisation passe par `DeterminismFight.bat` avant d'être gardée (le rejeu du
match enregistré doit retomber sur la même fin), en plus des mesures. C'est elle qui a attrapé le scratchpad.

## Fait (10/12) : les ronds dessinés par le code

Les ronds sont dessinés par le jeu avec les polices modernes (`sc3_markers.cpp`, 07), validés par Harry. Le scratchpad
est gardé (rejeux identiques). En cours : le cache des appels (compiler, `DeterminismFight.bat`, un combat avec
Measures). Ensuite : la 3D sur plusieurs cœurs, puis les registres (16). À noter aussi : la case « Screenshots
in debug/captures » n'a pas pris (les captures du 10/12 sont allées dans `screenshots`) : à vérifier.

## Piste possible (10/12) : tetsuken-lib pour les modèles 3D

Proposée sur le Discord RA-E par un membre du serveur : **tetsuken-lib** (projet public sur GitHub, GPL-3.0, avec son
module complémentaire tetsuken-addon) convertit les modèles des différents Soulcalibur entre leurs formats,
scriptable (déjà utilisée sur le projet Soulcalibur 2+, entre ses trois formats), et doit servir à leurs modèles
personnalisés. Son idée : s'en servir pour passer les modèles de SC3 à un format « prêt pour le PC » (pour lui, celui de
la Xbox ou « vmx » le sont autant qu'un autre), et refaire le rendu 3D sur cette base.

Pas prévu : aujourd'hui le portage convertit déjà les modèles de la PS2 une fois (`sc3_meshes.pack`), et un nouveau
format, c'est refaire le rendu 3D (gros chantier, après l'optimisation, ou pour les modèles personnalisés). Licence :
le projet d'origine et BozoEngine sont en MIT ; ne pas mettre son code dans le portage (leur choix, ils refuseraient
sans doute), seulement s'en servir comme outil à côté, pour convertir une fois. Ce membre propose aussi son aide
sur la mémoire du jeu (les pools, qu'ils connaissent pour les assets de RA-E) : à solliciter avec une question précise
si on bloque dessus.

## Licence du fork (10/12) : pourquoi on garde la MIT

Le projet d'origine et BozoEngine sont sous licence MIT. Le fork pourrait changer de licence (la MIT le permet, à
condition de garder la mention de copyright et le texte MIT pour le code d'origine : le fork serait alors un mélange,
le code d'origine en MIT, nos ajouts sous la licence choisie). On garde quand même la MIT : un fork en GPL (par exemple
pour y mettre du code GPL comme tetsuken-lib) empêcherait le projet d'origine de reprendre nos changements sans passer
lui-même en GPL, et les pull requests qu'on leur envoie régulièrement deviendraient impossibles. Les outils sous une
autre licence restent donc à côté du portage (utilisés, pas intégrés).

## À faire : le journal en arrière-plan dans BozoEngine même (pull request, 10/12)

Sous Wine, une ligne écrite directement sur stderr depuis le fil du jeu coûte presque une image (les pics de 2 s du
10/12, doc 16). Réglé pour SC3 seulement : les lignes du portage passent par `sc3::log`, et `[frame]`, `[latency]`,
`[audio]` par `bozo::app::debug::print` (nos patches). Le moteur écrit encore directement ailleurs (`[window]` toutes
les 2 s, `[render]`, etc.), et tous les jeux sur BozoEngine ont le même problème.

La vraie solution, pour tout le moteur : dans `startLogging` (runtime/app/app.cpp), rendre les écritures sur
stdout/stderr non bloquantes pour le fil qui écrit (un tampon en mémoire vidé par un fil à part, au lieu de l'écriture
directe dans le tuyau), et un vidage à la sortie et dans le rapport de plantage. Ainsi aucune ligne de personne ne
bloque plus le jeu, sans rien changer aux appels existants. À proposer en pull request à BozoEngine ; une fois
fusionné, retirer `sc3::log` et `bozoengine-log-sink.patch` (ou les garder s'ils ne coûtent rien).

## À faire : la passe des pull requests vers BozoEngine (10/12)

Une séance dédiée, quand l'optimisation aura avancé. Une pull request par amélioration, petite, avec les mesures avant
et après, la preuve de déterminisme (`DeterminismFight.bat`, identique à la référence) quand elle s'applique, et les
58 tests du moteur qui passent (un test ajouté si utile). Candidates, dans l'ordre de leur utilité pour tous les jeux :
- le journal non bloquant dans `startLogging` (section plus haut) ;
- le cache des appels indirects (`bozoengine-call-cache.patch`) ;
- le scratchpad lu et écrit sans détour (`bozoengine-scratchpad.patch`) ;
- `__restrict` dans le code traduit (`bozoengine-restrict.patch`), puis les registres en variables locales (plan 16,
  étape 3b) ;
- les outils de déterminisme et d'état (`determinism`, `state-dump`, `state-reference`) : utiles à tout netplay ;
- les réglages en direct des mesures (`live-debug`, `log-sink`) ;
- la case **VSync** de l'onglet Video, coupée par défaut sous Linux, y compris pour l'exécutable Windows sous
  Wine/Proton (`bozoengine-vsync-option.patch`, mesures du 10/12 en doc 10). Beaucoup d'utilisateurs Linux préfèrent
  l'exécutable Windows sous Proton même quand une version Linux existe : la détection de Wine compte autant que la
  version native.
Restent chez nous : ce qui est propre à SC3 (relevés, traces de combat, `fight-trace`, polices, ronds, recoloration).
Les auteurs décident : ne rien présumer, proposer.

## Les leviers d'un portage natif (10/12)

En plus des pistes venues d'ailleurs (le Discord RA-E, doc 12), ce qu'un émulateur ne peut pas faire facilement et nous si :
- réécrire en C++ les fonctions du jeu les plus coûteuses (le portage en remplace déjà plus de 130) : `0x153ef0`,
  ~3 000 appels par image, est la première candidate ;
- ne sauvegarder pour le rollback que les pages de mémoire modifiées (~0,8 Mo par image au lieu de 32 Mo), ou
  seulement l'état du combat ;
- ne rien dessiner ni jouer de son pendant les images rejouées d'un rollback ;
- les options du compilateur : optimisation sur tout le programme (LTO), guidée par une vraie partie (PGO),
  instructions des processeurs récents (à tester, sans rien changer au code) ;
- les registres (plan 16, étape 3) et la 3D sur plusieurs cœurs.
Les chiffres des autres sont une cible, pas une limite.

## À faire : refaire le paquet du test de déterminisme (10/12)

Le paquet « SC3 Determinism Test » date du 09/12, d'avant les correctifs du journal (les écritures qui bloquaient le jeu
touchaient ce test, qui écrit beaucoup) : sur un petit PC (Intel Core i3-7020U), 5 minutes. Le refaire avec le
`sc3.exe` du jour (`sc3_verification.py package`, doc 12) en gardant les deux rejeux (ils vérifient aussi que le même PC
redonne le même résultat) et l'affichage (une vitrine pour les testeurs). Si c'est encore lourd sur un petit PC :
baisser seulement l'échelle de rendu pendant le test. Le bon moment : quand les étapes d'optimisation en cours (3a,
puis 3b si on la fait) sont validées, pour envoyer aux testeurs la version qui servira de base.

## À corriger : `DeterminismFight.bat` utilise la carte mémoire du moment (10/12)

Il copie à chaque fois la carte mémoire actuelle de Harry (et lit ses réglages actuels) : dès qu'une partie a été jouée
depuis la référence (records, options sauvés), la mémoire du jeu diffère dès le chargement de la carte (image ~180)
sans que le jeu se déroule autrement. D'où, le 10/12, des rejeux identiques entre eux mais différents de la référence
dès l'image 180, et l'écart avec l'enregistrement (attribué à tort aux horloges du temps réel). Le paquet de test, lui,
garde la carte et les réglages du jour de l'enregistrement (c'est pour ça qu'il donne OK). À faire : une carte et des
réglages figés pour `DeterminismFight.bat` (copiés une fois, à l'enregistrement), comme le paquet.

**Fait (10/12)** : `Record.bat` fige, avant de jouer, la carte et les réglages (`sc3.ini`, `video.ini`,
`input.ini`) dans `debug/bench/frozen` (`card`, `user`), y écrit le match (`replay.txt`), son journal (`journal.txt`) et
la référence (`reference.txt` : `frames` et les lignes `state`) ; `DeterminismFight.bat` rejoue depuis une copie
neuve de ces fichiers (son propre dossier utilisateur, `PS2X_USER_DIR`), le jeu compare lui-même à la référence
(`BOZO_STATE_REFERENCE`) et le verdict s'affiche (`debug/bench/verdict.txt`) ; `sc3_verification.py package` prend
aussi `frozen`. Pour le match du 09/12 : `frozen` rempli depuis le paquet de test (sa carte, ses réglages, sa référence).

## Fait : tout ce qui touche au débogage en anglais (10/12)

Pour les pull requests et pour quiconque teste depuis le fork, tout ce qui sert au débogage et aux tests est en
anglais (la doc, elle, reste en français) :
- dossiers : `debug/banc` → `debug/bench` (`banc_N.txt` → `bench_N.txt`), `fige` → `frozen` (son `journal.txt` →
  `log.txt`), `cartes` → `cards`, `utilisateur` → `user_run`, `robot_captures/precedente` et `derniere` → `previous`
  et `latest` ; `docs/fork/outils` → `docs/fork/tools`, `outils/retouches/ronds` → `tools/retouched/markers`,
  `docs/fork/determinisme` → `docs/fork/determinism` ;
- lanceurs : `Banc.bat` → `Bench.bat`, `Determinisme.bat` → `Determinism.bat`, `DeterminismeCombat.bat` →
  `DeterminismFight.bat`, `Enregistrer.bat` → `Record.bat` (`Triche.bat` → `Cheats.bat` dans les mentions) ; leurs
  commentaires et messages en anglais ;
- fichiers écrits : `enregistrement.txt` → `recording.txt`, `enregistrement_journal.txt` → `recording_log.txt`,
  `combat_N.txt` → `fight_N.txt`, `combat_captures_N` → `fight_captures_N`, `determinisme_N.txt` →
  `determinism_N.txt`, verdict en anglais (`verdict.txt`) ;
- scripts : `sc3_ronds.py` → `sc3_markers.py`, `sc3_pack_leger.py` → `sc3_light_pack.py`, `sc3_polices.py` →
  `sc3_fonts.py` (argument `copy`), sorties et commentaires en anglais (`sc3_markers.py` réécrit : même résultat
  au bit près) ; `sc3_verification.py` ne garde que `package` (l'ancien `prepare`/`check` retiré) ;
- journal : `[sc3:releve]` → `[sc3:letters]` (« font », « cell », « colour », « replaced » / « NOT replaced »,
  polices « text », « small caps », « menus », « 3D »), `[sc3:sursaut]` → `[sc3:jolt]`, `[sc3:place]` « title » ;
- onglet Debug de F2 : « Draw list » (au lieu de « Relevé of the draws ») ; `debug.ini` : `draws` (l'ancien
  `releve` encore lu).
Vérifié de nouveau le 11/12 : toutes les étiquettes du journal (`[sc3:...]`), les lanceurs, les scripts d'outils et
l'onglet Debug sont en anglais ; le fichier qui demande une liste des dessins s'appelle `draws.txt` (avant
`releve.txt`) et les commentaires du code disent « draw list ». Restent en français, voulus : les anciens noms que le
jeu renomme au lancement (`renameOldDebugNames`), le texte des jeux cité dans les commentaires (« Désactiver les
infos »…), et la notice française des versions du projet d'origine (`make_release.py`, la leur).
Au premier lancement, le jeu renomme lui-même les anciens dossiers et fichiers de `debug/banc`
(`renameOldDebugNames`, sc3_settings.cpp ; aussi `no_hd/autres` → `no_hd/other`) ; sur le PC, le dossier `outils` du jeu est à renommer en `tools`.

## En cours : la latence (10/12, avant l'étape 3b)

- Fait : la mesure de l'appui à l'image (doc 10, 34 ms) ; le rythme calé sur l'écran essayé puis **retiré** (pire
  sous Wine, doc 10).
- Fait : case **VSync** dans l'onglet Video (moteur, `bozoengine-vsync-option.patch`, doc 10), pour les
  utilisateurs Linux (le compositeur synchronise déjà).
- Mesuré (10/12, deux combats avec, deux sans) : sans VSync, de l'appui à l'image 34,4 ms en moyenne contre 37,7,
  et plus régulier (attente de l'écran 6,8 ms contre 11,9 ; plus de pics à 40-48 ms). **VSync coupée par défaut
  sous Linux** (version native, ou exécutable Windows sous Wine/Proton) ; activée ailleurs. À proposer à BozoEngine
  (passe des pull requests).
- Fait (10/12 au soir) : l'étude des pistes avant la 3b (plan 16) : SC3 montre l'appui dès l'image qui le lit
  (`InputLag.bat`, doc 10) : run-ahead écarté. Pistes gardées : hooks 2D à alléger (0,9 à 2,5 ms en combat), 3D sur
  la carte graphique ou plusieurs cœurs, retard d'image, `0x1B4460` pour suivre la latence en jeu.
- Ensuite, d'abord : les deux bugs (une arène qui ne charge pas après plusieurs chargements d'affilée ; la musique de
  la sélection des personnages qui s'arrête au bout d'un moment), avant la 3b. Surveillance en place (doc 10, « La
  surveillance des bugs ») : une partie avec Measures, Entraînement en changeant d'arène plusieurs fois, et la
  sélection des personnages laissée tourner quelques minutes ; puis lire le journal et `debug/music`.
- Après les deux bugs : vérifier qu'aucun effet graphique ne dépend des deux réglages PS2 coupés (anti-scintillement
  et mip levels du jeu). Mip levels : un outil compare chaque copie lointaine du jeu à une simple réduction de sa
  texture d'origine (identiques : rien de perdu ; une copie nettement différente : un effet voulu, à garder).
  Anti-scintillement : captures avec et sans, sur quelques arènes et menus (seul un léger flou partout attendu). Tests
  courts et automatiques (captures, journal) : pas de longue session à jouer.
- Relevé pendant la partie de surveillance (10/12) : l'arène du labyrinthe, version de nuit, semble manquer d'un
  effet de flou. Testé en jeu : réactiver l'anti-scintillement et les mip levels ne le fait pas revenir (ce ne sont
  pas eux). Effet manquant à identifier en comparant avec la version PS2 (PCSX2), puis à corriger.
- Bug relevé pendant la même partie (10/12, déjà vu une fois avant) : sur l'écran de sélection des personnages, le
  personnage choisi reste du brouillard au lieu de s'afficher (vu avec le costume 5 de Siegfried, sans que ce soit
  forcément lui), puis c'est pareil pour tous les personnages. Une fois l'arme choisie, au chargement, le personnage
  apparaît ; en revenant en arrière pour changer de personnage, tout remarche. Piste : le chargement du modèle de
  l'aperçu (lectures du disque de l'écran 0xb dans `[sc3:watch]`, `[sc3:missing]`). À chercher dans le journal.
- Même partie : l'arène qui ne chargeait pas ne s'est pas reproduite (plusieurs changements d'arène en Entraînement).
- Même partie : costume 6 de Voldo (costume bonus de R-AE, repris d'un autre Soulcalibur) : le brassard au-dessus du
  coude scintille ou se déforme (glitch). À vérifier sous PCSX2 avec R-AE : si le défaut y est aussi, il vient du
  costume (à signaler au créateur de R-AE) ; sinon, c'est le portage.
- Même partie : costume 5 de Maxi : des éléments de sa robe (petites pièces décoratives) mal dessinés au niveau des
  transparences ; une pièce de son équipement sous l'aisselle (une sangle ou un brassard de ceinture) clignote. Même
  vérification sous PCSX2.
- Même partie, revue de tous les costumes (à vérifier sous PCSX2 en une fois, comme Voldo et Maxi) :
  - Siegfried : costume 4 glitche un peu ; costume 5, des textures de ses cheveux clignotent en passant devant ou
    derrière d'autres mèches ; costumes 6 et 7, un aplat de texture flou, rectangulaire, sur le visage (au-dessus du
    nez, entre les sourcils, qui remonte).
  - Yun-seong : costumes 3 et 4, bouche grande ouverte.
  - Yoshimitsu : costume 5, une partie d'une épaulette clignote avec l'ombre (probablement les deux épaulettes).
  - Sophitia : costume 5, une texture passe devant l'iris et la pupille (le reflet des yeux).
  - Cervantes : costume 5, les cheveux traversent le modèle (devant, derrière) ; même défaut, moins marqué, au costume 6.
  - « Grid » (nom à confirmer, personnage bonus du jeu ou de R-AE) : costumes 1 et 2, les cheveux traversent.
  - Abelia : les deux costumes, les cheveux traversent.
  - Inferno : le choisir fait sauter la barre d'aide du bas (sursaut, interface : pour nous) ; costume 3 très beau ;
    costumes 4 et 5, textures étranges (probablement glitchées).
- Même partie : la musique de la sélection ne s'est pas arrêtée (revue complète des costumes, bonus compris), et
  l'arène ne s'est pas reproduite : peut-être corrigés en route (textures 2D et 3D maintenant toutes chargées, autres
  correctifs) ; à garder à l'œil. Journal : aucune lecture ratée ; 5 alertes de silence fausses (le détecteur regardait
  les notes, pas la musique) : détecteur refait sur le niveau du son, et trace des chargements de la sélection
  (`[sc3:selectload]`) pour le brouillard (doc 10). Ces outils restent actifs avec Measures : le jour où un de ces
  bugs revient, le journal de la partie suffit.
- Ensuite : l'étape 3b (registres en variables locales, plan 16), seule dans sa compilation pour mesurer son gain ;
  puis le « retard d'image » ; vérifier sur capture si SC3 montre l'action dans l'image calculée après la lecture ou
  dans la suivante.

## État des pull requests (11/12, relevé dans l'historique des deux dépôts d'origine)

Relevé par les branches des pull requests et l'historique de `master` (le jeu : TheBozos/SoulCaliburIII_Recomp ; le
moteur : TheBozos/BozoEngine). Aucune refusée.
- **Jeu, intégrées** (souvent retouchées par les mainteneurs avant la fusion) : #49 support de R-AE (fusionnée le
  10/12 au soir : R-AE v0.2 et v0.3a acceptées, R-AE construit depuis `recomp/pal`), #69 sous-titres des films (le
  10/12 au soir), et avant : #50 dump des textures, #51 16:9, #52 sans anti-scintillement, #53 PAL60, #58 conteneur
  de modèles (personnages invisibles), #59 textures des modèles copiés, #60 lectures du disque du son, #61 horloge des
  cinématiques, #62 cache des textures, #63 fondu de la 2D, #64 rapport de plantage, #65 décalages du pack de
  modèles, #66 décalage du contexte 2, #67 bandes des films, #68 fondu de la galerie, #70 images de la galerie, #71
  décalage des modèles triés, #72 profondeur du lointain, #74 films sans blocage, #78 logos passés, #79 film THX en
  option, #80 16:9 au démarrage, #81 temple sombre, #82 bip du Perfect, #83 démarrage moderne.
- **Jeu, pas intégrée** : #73 (le 16:9 de R-AE v0.3a dans `recomp/rae03`) : rendue inutile par #49 (R-AE v0.3a passe
  maintenant par les correctifs de la PAL, `recomp/rae03` n'existe plus).
- **Moteur, intégrées** : #212 packs lus par projection en mémoire, #213 textures BC7 DDS envoyées telles quelles,
  #243 curseur caché.
- **Jamais proposées** (branches locales) : `pr/buttons` (boutons HD selon la manette), `pr/language-setting` (la
  langue du disque européen dans F2). `pr/quit-button` : le bouton Quitter existe maintenant chez eux (0.4.0), à
  comparer avant de proposer quoi que ce soit.
- Branches locales dépassées (remplacées par une version intégrée) : `pr/far-depth`, `pr/widescreen-new`,
  `pr/widescreen-v3`, `pr/film-subtitles(-v2)`, `pr/rae-support`, `pr/rae03-widescreen`.

Suite : faire la passe des PR à partir de `master` à jour (toutes ces fusions y sont), en reprenant d'abord dans
`rae-support` ce que les mainteneurs ont changé en fusionnant.

### Essai de fusion de `master` dans `rae-support` (11/12) : arrêté, ordre revu

La fusion directe donne 28 fichiers en conflit (environ 160 passages, dont `sc3_frame.cpp`, `sc3_material.cpp`,
`sc3_2d.cpp`, `sc3_settings.cpp`, `sc3_window.cpp`, `sc3_clock.cpp`) : les mainteneurs ont retouché nos PR en les
fusionnant (commentaires réécrits, fonctions refaites : l'horloge attend par `sleepUntil` au lieu d'une boucle,
R-AE v0.3a construit depuis `recomp/pal` sans `recomp/rae03`), et ont ajouté les leurs (triche, tutoriel, brume de
chaleur, lanceur). Fusionner tout d'un coup, c'est trancher 160 passages d'un bloc, avec le risque de casser ce qui
est validé en jeu (rendu des arènes, déterminisme). Fusion annulée, rien de changé.

Ordre retenu : d'abord les PR, une par sujet, chacune partant de `master` à jour (petits conflits, vérifiés un par
un) ; puis, quand l'essentiel de nos changements sera chez eux, la fusion de `master` dans `rae-support` deviendra
simple (la plupart de nos passages y seront déjà). `rae-support` reste la branche de jeu en attendant.

## Inventaire pour les pull requests (11/12)

Ce que `rae-support` a et que `master` d'origine n'a pas, par sujet (comparaison des deux arbres). Ordre proposé :
d'abord le moteur (petits correctifs utiles à tous les jeux), puis le jeu ; les options modernes en dernier, en
expérimental.

**Moteur (BozoEngine)** :
1. `reverb` : la réverbération débordait sur 32 bits (un changement de signe, un clic) : le mélangeur borne (correctif).
2. `speed` : le contrôle CRC-32 des packs huit octets à la fois (environ 4 fois plus rapide ; un à-coup de ~17 ms à
   chaque chargement en moins).
3. `unused-textures` : les textures que plus aucune image n'affiche libérées (mémoire de la carte graphique).
4. Journal non bloquant (`startLogging`, `log-sink`) : les lignes écrites par un fil à part (les à-coups de 17 ms
   toutes les 2 s sous Wine).
5. `vsync-option` : la case VSync de l'onglet Video, coupée par défaut sous Linux et sous Wine/Proton.
6. `call-cache`, `scratchpad`, `restrict` : le code traduit plus rapide (chacun vérifié au déterminisme).
7. Outils de déterminisme et d'état (`determinism`, `state-dump`, `state-reference`, `measures`) : utiles à tout
   netplay.
8. `live-debug`, `press-latency` : mesures réglables en jeu, latence de l'appui à l'image.
9. `video-options`, `upscale-pack`, `recolour` : ce qu'un portage peut ajouter à l'onglet Video, l'agrandissement
   des textures grisé quand un pack HD couvre tout, les remplacements recolorés.
Plus à proposer : `quit-button` (fait chez eux, 0.7.52), `cursor-hide`, `dds-textures`, `mapped-packs` (intégrés).
Restent chez nous : `fight-trace` (copies de fichiers du moteur pour nos traces), `music-trace`.

**Jeu (SoulCaliburIII_Recomp)** :
1. Le choix de la langue du disque européen dans F2 (`pr/language-setting`, déjà prête).
2. Les boutons HD selon la manette (`pr/buttons` à mettre à jour : `sc3_buttons*`, `bozo/buttons/`, scripts).
3. Les correctifs R-AE : le costume 8 d'Astaroth (appel laissé de côté au lieu du plantage), le pack de modèles de la
   v0.3a (`sc3_mesh_pack.py` : un objet par décalage).
4. Les films HD (`movie_pack`, volume des films, `sc3_movies_extract.py`).
5. Les textures : recolorées, liste des textures en plus (`sc3_texture_extra.txt`), outils de détection (pages
   introuvables, textures sans HD).
6. Les sauvegardes rapides (messages de la carte mémoire) et le reste de l'écran de chargement.
7. L'horloge et le journal du portage (calage des images, `sc3_log`).
8. L'onglet Debug et les outils de mesure (Bench, Determinism, Record, InputLag, surveillance des bugs) : à proposer
   si les mainteneurs le veulent, sinon chez nous.
9. En dernier, **expérimental, coupé par défaut** : l'interface Moderne (la 2D en 16:9 à ses proportions, nos règles),
   les polices modernes et les repères dessinés par le code, avec la mention « expérimental, ne pas signaler de bugs
   pour l'instant ».

### Passe des PR : avancement

- 11/12 : moteur n°1 (réverbération) : branche `audio/reverb-overflow` sur RogerBytes/BozoEngine, partie de `master`
  à jour, tests audio du moteur passés (`bozo-audio-tests`). Jeu n°1 (langue) : branche `pr/language-setting-v2`,
  reprise sur `master` à jour (conflits avec leurs options 16:9 et démarrage moderne réglés en gardant les deux).
  Liens de PR pré-remplis donnés à Harry.
- 11/12 : vérifications automatiques (CI) : celle du jeu a échoué sur la PR de la langue : leur test
  `test_settings_are_keys_the_game_reads` liste les clés de `sc3.ini` et n'attendait que `deflicker` et `mipmaps` ;
  test mis à jour (`language` en plus), les 76 tests passent ici, poussé sur la branche (la PR se met à jour seule).
  À retenir pour les prochaines PR du jeu : lancer leurs tests Python avant d'envoyer
  (`cmake -P cmake/bozo_engine_fetch.cmake`, puis `python -m unittest discover -s tests`). Moteur : construit et
  testé ici comme leur CI Linux (`-DBOZO_PS1=ON`, `ctest`) : 84 tests sur 84 passés pour la réverbération.
- Ordre des PR du moteur : réverbération (envoyée), CRC des packs, textures inutilisées, journal non bloquant, VSync,
  cache des appels, scratchpad, `__restrict`, outils de déterminisme, mesures en jeu, options de l'onglet Video ; deux
  ou trois ouvertes à la fois au plus, pour ne pas noyer les mainteneurs. Les PR du jeu qui ne dépendent pas du moteur
  avancent en parallèle.
- 11/12 : moteur n°1 (réverbération) et jeu n°1 (langue) : vérifications passées. Moteur n°2 (CRC des packs) :
  branche `render/crc-slicing`, même valeur que zlib vérifiée sur des tampons de 0 à 4,5 Mo, 84 tests sur 84 ;
  lien de PR donné.
- 11/12, deuxième série du moteur (chacune partie de `master` à jour, 84 tests sur 84 ici) : VSync
  (`app/vsync-option`), scratchpad (`runtime/scratchpad-direct`), `__restrict` (`recompiler/ctx-restrict`). Liens
  donnés. La libération des textures inutilisées était déjà intégrée chez eux (`render/drop-unused-textures`).
  Restent : le cache des appels (à adapter : `runtime.h` a changé chez eux), le journal non bloquant (à concevoir
  dans `startLogging` : chez eux, stderr va dans un tube lu par un fil, l'écriture du jeu peut encore attendre), les
  outils de déterminisme, les mesures en jeu, les options de l'onglet Video.
- Vu en route : le moteur à jour (0.7.56) attend la fin de chaque affichage (`glFinish` après l'échange) et cale les
  images du jeu sur les rafraîchissements de l'écran (« refresh lock ») : c'est ce que notre essai de rythme à faible
  latence visait. Le jeu utilise encore le moteur 0.7.52 : passer au moteur à jour pourrait baisser la latence ; à
  mesurer (`[latency] press to picture`) quand on passera à leur version.
- Les vérifications automatiques (CI) se voient sur la page de chaque PR (coche verte ou croix rouge) : pas
  d'accès à leur état depuis ici ; les mêmes tests sont lancés ici avant chaque envoi.
- 11/12, troisième série du moteur (84 tests sur 84 ici) : cache des appels (`runtime/call-cache`, adapté au
  `runtime.h` d'aujourd'hui, avec la question aux mainteneurs : beaucoup de petites PR ou moins de grosses ?),
  journal non bloquant (`app/log-later` : `logLater`, en-tête seul, un fil d'écriture ; la ligne `[frame]` du
  rythmeur l'utilise), outils de déterminisme et de rollback (`host/state-tools` : `BOZO_STATE_HASH`,
  `BOZO_STATE_REFERENCE`, `BOZO_STATE_DUMP`, `BOZO_STATE_BENCH`, `BOZO_LATENCY`). Liens donnés.
- Restent pour le moteur : les mesures réglables en jeu (`live-debug`) et la latence de l'appui à l'image
  (`press-latency`, qui en dépend) ; les options de l'onglet Video (`video-options`, `upscale-pack`) ; les textures
  recolorées (`recolour`). Ensuite, les PR du jeu.
- 11/12, dernière série du moteur (84 tests sur 84 ici) : mesures réglables en jeu (`app/live-measures` : les
  drapeaux `frameStats` et `audioStats` de `live_debug.h`), options de l'onglet Video pour un portage
  (`app/port-video-options` : `registerVideoOptions`, `setUpscaleOffWithTexturePack`), remplacements recolorés
  (`render/recolour-replacements` : `setDerived`). Liens donnés. La latence de l'appui à l'image (`press-latency`)
  attend l'intégration de `host/state-tools` et `app/live-measures`, dont elle dépend.
- 11/12, PR du jeu ouvertes : #94 (langue), #95 (films HD) ; moteur : #302 à #312 (toutes les branches de la série
  ouvertes). #73 (16:9 de R-AE v0.3a) fermée par un mainteneur le 10/12, remplacée par #49. Issues fermées : BC7
  (faite par TheBozos/BozoEngine#213) ; celle des films reste ouverte jusqu'à la fusion de #95 (commentaire « PR: #95 »).
- 11/12, suite du jeu, chacune partie de `master` à jour, compilée dans la VM (`C:\sc3\pr-check`, sortie
  `C:\sc3\build-pr-check` ; le jeu ne s'y lance pas : OpenGL 3.3 de la VM, sortie 3) :
  - `pr/buttons-v2` : boutons HD (version 1:1 de `rae-support`, croix de la police comprises, réglages dans l'onglet
    Game, rubrique Controller ; test des clés de `sc3.ini` complété par `buttons`). Compilée, lien donné.
  - `pr/rae-fixes` : le costume 8 d'Astaroth, dans `sc3_rae.cpp` (builds R-AE seulement, adresse littérale reprise par
    `sc3_overrides_list.py --literals`). Le pack de modèles un objet par décalage était déjà chez eux. Compilée, lien
    donné.
  - `pr/movie-volume` : volume des films (onglet Game, rubrique Sound, `movie_volume`, `SC3_MOVIE_VOLUME`). Compilée,
    lien donné.
  - `pr/texture-extra` : la liste des textures prises dans un autre modèle (`sc3_texture_extra.txt`, pack 3D).
    Compilation en cours.
- Liste revue (11/12) : une PR « films 2 » en plus (cadrage fixe par film, films 4:3 entiers avec leurs bandes,
  aperçus décodés sans ralentir le jeu, option du logo de l'éditeur). La récupération en direct des textures 3D
  introuvables (mémoire du GS) est séparée de la liste des textures en plus, pour plus tard. L'onglet Debug n'est plus
  proposé tel quel : sa partie utile à tous les jeux part dans le moteur (la liste des textures dessinées sans
  remplacement HD, pour les auteurs de packs ; F12 y fait déjà une capture d'écran), la partie propre à SC3 (scènes,
  musique, chargement de la sélection) reste dans le portage.
- Ménage de la VM (11/12) : retirés `build-rae`, `build-pal`, `build-test`, `kit`, `kit-work`, `recomp-test`,
  l'ancien clone `SoulCaliburIII_Recomp`, `downloads`, `tmp` (59 Go libres). Gardés : `recomp-v2`, `build-rae03`,
  `kit2`, `movies`, `pr-check`, `build-pr-check`.
- Décidé (11/12) : une PR moteur « onglet Debug » dans la fenêtre F2 du moteur, avec les cases des outils valables pour
  tous les jeux (mesures du temps par image et du son de #310, latence de l'appui à l'image, liste des textures
  dessinées sans remplacement HD). Elle remplace la PR « textures sans HD » seule et part après la fusion de #310 ; la
  PR de latence s'y rattache. L'onglet Debug du portage ne garde que ce qui est propre à SC3 (scènes, musique,
  chargement de la sélection, détecteurs des textures de SC3). Le bouton Quitter n'est pas à proposer : le moteur a le
  sien depuis le 09/12 (0.7.52). Branches fusionnées du fork du moteur supprimées (#211, #212, #213, #243).
- Revérification complète (11/12), chaque patch du moteur rapproché de sa PR : `reverb` #302, `speed` #303, `vsync-option`
  #304, `scratchpad` #305, `restrict` #306, `call-cache` #307, `log-sink` #308, `measures` + `determinism` + `state-dump`
  + `state-reference` #309, `live-debug` (et les fichiers `frame_pacer.h`, `audio_device.cpp`, `live_debug.h` de
  `fight-trace`) #310, `video-options` + `upscale-pack` #311, `recolour` #312 ; intégrés : `unused-textures` #211,
  `mapped-packs` #212, `dds-textures` #213, `cursor-hide` #243 ; `quit-button` : le moteur a le sien ; en attente :
  `press-latency` ; restent chez nous : `fight-trace` (`sif.cpp` et `libsd.cpp` y sont identiques au moteur),
  `music-trace`. Oubli trouvé : la surveillance d'une adresse de la mémoire (`SC3_WATCH` dans `sc3_loads.cpp`, prévue
  pour le moteur sous le nom `BOZO_WATCH`) : ajoutée à la PR « onglet Debug » du moteur.
- Le moteur a déjà beaucoup d'outils de débogage, mais par variables d'environnement, sans menu : `PS2X_PROFILE`,
  `PS2X_FRAME_STATS`, `PS2X_CAPTURE_*` (captures d'images), `PS2X_INPUT_LOG`, `PS2X_TEXTURE_STATS`, `PS2X_TEXTURE_DUMP`,
  `PS2X_DETERMINISTIC`, `PS2X_FAST_FORWARD`, `BOZO_TRACE_PAD`, `BOZO_TRACE_MC`… L'onglet Debug du moteur pourra
  rassembler ceux qui se changent en jeu.
- Deuxième revérification (11/12), fichier par fichier du jeu (`rae-support` contre `master` d'origine) : trois oublis,
  ajoutés à la liste des PR du jeu :
  - l'onde de choc du KO (`sc3_2d.cpp`, `framePage` : la copie de l'image à TBP 0x1180 lue comme l'image en cours, et
    son alpha) : sans elle, l'effet ne s'affiche pas du tout ;
  - l'éclat du soleil (`sc3_offscreen.cpp`) : en mode déterministe, la profondeur n'est plus lue sur la carte graphique
    (le résultat dépendait de la machine : utile au netplay), et le lointain très loin (z < 5500) ne cache plus le
    soleil (l'éclat clignotait sur la mer de l'arène égyptienne) ;
  - avec lui, les reflets du soleil sur la mer égyptienne (`sc3_meshes.cpp`, `draw.overlay` : ses couches
    transparentes lointaines sans écriture de profondeur, sinon des bandes rayées sur l'eau ; le ciel sans profondeur est
    déjà chez eux) ;
  - dans « films 2 » : le film des Chroniques que le jeu ne place pas, dessiné sur tout l'écran jusqu'à sa fin, et les
    sous-titres par-dessus les films.
  Le reste des différences est déjà couvert : 16:9 (chez eux, revu par les mainteneurs), interface Moderne et polices
  (dernière PR), outils de débogage (onglet Debug), `recomp/rae03` (inutile : R-AE v0.3a se construit depuis
  `recomp/pal`).
- Troisième revérification (11/12), commit par commit depuis le 06/12 (hors débogage et Moderne) : encore oublié,
  - le bip du Perfect avec Rock (`sc3_audio_modules.cpp` : le clip écrasé par n'importe quelle donnée, pas seulement du
    texte, renvoyé depuis sa copie) et le volet noir des transitions sans rayures (`sc3_material.cpp`, `wipeRows`) :
    une PR « petits correctifs » ;
  - la page Position de l'écran (bloquée à 0, aide « Désactivé sur PC » dans la langue du jeu ; R-AE, adresses PAL) ;
  - le côté jeu de #311 (l'agrandissement des textures coupé et grisé avec un pack complet), après sa fusion ;
  - les fenêtres de textures plafonnées (`063e671`, mémoire) : avec la récupération des textures en direct ;
  - les corrections de la 2D et du 16:9 faites après la fusion de #51 (bande d'aide et mots de la sélection qui
    sautaient à l'ouverture d'un écran, liste des coups, écrans d'épisode, menu des modes…) : chez eux le 16:9 a été
    réécrit dans `sc3_wide.cpp`, chez nous il vit dans `sc3_material.cpp` (272 commits d'écart) : une PR à part, à
    reprendre règle par règle dans leur `sc3_wide.cpp`, hors Moderne.
  Compte : 12 PR du jeu (sauvegardes rapides, onde de choc, soleil et mer d'Égypte, films 2, horloge et journal,
  textures récupérées, petits correctifs, position de l'écran, corrections 2D/16:9, recoloration, côté jeu de #311,
  interface Moderne) et 2 du moteur (onglet Debug, latence).
- Triches (11/12) : un onglet Cheats existe chez eux depuis le 06/12 (un mainteneur : `sc3_cheats.cpp`,
  `sc3_cheats_tab.cpp` : l'ordinateur qui ne fait rien, vie infinie et KO d'un coup par côté). Les nôtres font en combat
  à peu près la même chose ; ce qu'ils n'ont pas : les coups sur la carte de la Chronique (les unités du joueur sans
  dégâts, un million aux ennemis : `mapDamage`, 0x2D0098, R-AE) et le renvoi : une sortie de ring du côté protégé
  devient celle de l'adversaire, un coup reçu par le côté protégé met l'adversaire KO (le mot de sortie du round à
  + 0x37CC du combattant : 0 encore là, 1 KO, 3 sortie de ring ; leur vie infinie ne couvre pas la sortie de ring).
  PR à faire dans leur onglet Cheats : 13e PR du jeu. La marque `cheats_used` n'y va pas (Harry, 11/12) : le netplay
  coupera les triches lui-même.
- Vérification du moteur en profondeur (11/12), ce que le portage fait et qui servirait à tout jeu :
  - l'enregistreur de manette (`PadRecorder` dans `sc3_window.cpp`, `SC3_PAD_RECORD`, Record.bat) : écrit les appuis du
    joueur 1 au format des scripts de manette que le moteur sait déjà rejouer (`ScriptInput`, `--pad-script`) ; il
    manque au moteur. PR moteur à part (le pendant de `--pad-script`).
  - le nom du processeur dans le journal (`cpuid`, utile pour comparer des parties entre PC) et le niveau de sortie du
    mélangeur (le mètre de `bozoengine-music-trace.patch` : silence de la musique ou de tout le son) : dans la PR
    « onglet Debug ».
  - déjà au moteur ou envoyé : journal non bloquant (#308), mesures (#309, #310), déterminisme et rejeu (#309), pas à
    pas (`window.lockstep`, à nous seulement l'option `--lockstep`), le type de manette (le moteur nomme déjà les
    boutons selon la manette depuis le 09/12 ; la PR des boutons HD (#96) lit le type par SDL elle-même : à signaler aux
    mainteneurs s'ils préfèrent passer par le moteur).
  Compte du moteur : onglet Debug, latence, enregistreur de manette (3).
- Moteur (11/12) : la Switch reconnue par `padStyle` et ses boutons nommés comme Nintendo les imprime (branche
  `input/switch-pad-style`, 84 tests sur 84, `input_bindings.cpp` compilé à part avec SDL3 : la couche app n'est pas
  dans la CI). Une fois le jeu sur un moteur qui l'a, la PR des boutons HD (#96) pourra lire le type de manette par
  `padStyle` (qui suit aussi le choix du lanceur) au lieu de SDL.
- Moteur (11/12) : l'enregistreur de manette (`RecordInput` dans `bozo/libs/pad.h`, branche `libs/pad-record`) : la
  version générale de notre `PadRecorder`, avec un test qui enregistre puis rejoue (mêmes lectures image par image ;
  `bozo-libs-tests`, 84 tests sur 84). Une fois fusionnée et le jeu sur ce moteur, `PadRecorder` de `sc3_window.cpp`
  laisse la place à `RecordInput`. Restent pour le moteur : onglet Debug (après #310), latence (après #309 et #310).
- Vérification approfondie du jeu (11/12) : les 694 commits de `rae-support` absents de `master` d'origine (hors docs
  et patches), classés par sujet (débogage 156, Moderne 247, 16:9 58, sélection 27, films 35, textures 26, triches 25,
  boutons 22, effets 22…), les autres lus un par un, et les fonctions vérifiées dans le code de chez eux (les commits
  des PR déjà fusionnées ont d'autres empreintes chez eux : sélection des personnages et des armes, galerie, VS en 16:9,
  temple sombre, personnages invisibles, cache des textures, lectures du disque du son, PAL60 : tout y est). Rien de
  plus que la liste des 13 PR du jeu. Ce qui n'est que chez nous hors débogage et Moderne : ralenti, curseur
  d'Overdrive, signe infini du handicap, marques de la carte des arènes, écrans d'épisode, liste des coups, bandes
  d'aide, Chroniques : dans la PR « corrections 2D/16:9 » (ou Moderne quand la règle n'existe que là).
- Issue TheBozos/BozoEngine#260 (11/12) : le tas du jeu (`Libraries::gameHeap()`, `runtime/libs/libraries.cpp`) va
  jusqu'à 0x2000000 au lieu de s'arrêter au bas de la pile du fil principal (0x1fdff00 dans SC3) : `malloc` peut donner
  de la mémoire que la pile utilise. Pas corrigé chez eux (0.7.56) ni chez nous. Aucun effet constaté, mais rien ne
  prouve qu'il n'y en a pas : un recouvrement de la pile par le tas donnerait des bugs au hasard (à rapprocher du
  brouillard de la sélection, de l'arène qui ne charge pas, de la musique qui s'arrête). À faire : d'abord un
  détecteur dans la surveillance des bugs (le plus haut bloc rendu par `malloc`, une ligne si un bloc dépasse le bas de
  la pile ; fait le 11/12 : `[sc3:heap]`, toujours actif, voir doc 10), puis, après les PR prévues, la correction en PR moteur (le tas arrêté au bas de la pile, 0x2000000 en
  dernier recours), avec leurs tests de référence lancés et nos références de déterminisme refaites.
- Soleil et mer d'Égypte, revu (11/12) : les reflets sur la mer (couches transparentes lointaines de l'arène égyptienne
  sans écriture de profondeur, un peu rapprochées) sont déjà chez eux (`sc3_meshes.cpp`, `draw.overlay`, `egyptSky`),
  comme le ciel sans profondeur. Il reste deux changements, valables pour toutes les arènes : la sonde de profondeur de
  l'éclat du soleil lit le lointain (z < 5500) comme vide (l'éclat clignotait quand des couches lointaines passaient
  devant), et en mode déterministe elle ne lit plus la carte graphique. La PR devient « éclat du soleil ».
- Films 2 (11/12), revu : l'option du logo de l'éditeur existe déjà chez eux (« THX film », le même film, fichier 4 de la
  scène 0x1E : celui d'Atari sur la PAL) : rien à envoyer. Coupé en deux : `pr/films-display` (bandes de chaque film,
  marge de 1,2 %, image entière en 4:3, film des Chroniques que le jeu ne place pas dessiné sur tout l'écran avec ses
  sous-titres), et « aperçus sans ralentir le jeu » (décodage des aperçus HD sur deux fils à basse priorité, arrêt d'un
  film libéré en arrière-plan) : après la fusion de #95, dont le décodeur du pack HD est la base. Reste aussi, à part :
  le démarrage moderne qui lit le film d'intro à partir de 1,5 s (son noir du début) et la roue jusqu'à ce film.
- Commits : signés « Harry <145462035+RogerBytes@users.noreply.github.com> » depuis le 11/12 (l'adresse GitHub privée ;
  `noreply@rogerbytes.com`, vérifiée sur le compte, rattache les anciens).
- PR du jeu ajoutée (11/12, validée par Harry) : le test de déterminisme de SC3 proposé aux mainteneurs, pour vérifier
  qu'aucun changement ne fait de régression. Le mécanisme part déjà au moteur (#309 : empreintes d'état, comparaison à
  une référence ; #314 : l'enregistreur de la partie à rejouer). Côté jeu : le combat enregistré, les réglages et la
  carte figés, les empreintes de référence et le verdict « la même partie, bit pour bit », refaits en script Python
  (Windows et Linux) au lieu de `DeterminismFight.bat`. Il ne peut pas tourner dans leur CI (il faut l'ISO du jeu) :
  un test à lancer chez soi avant de fusionner. À faire après la fusion de #309 et le passage du jeu sur ce moteur.
- Horloge et journal (11/12) : l'horloge part seule (`pr/ee-clock` : calage sur l'heure prévue, une image en retard de
  moins d'un champ reste dans le programme, 59,94 images par seconde en combat au lieu de 59 ; plus d'attente en temps
  réel sous l'écran de chargement du démarrage, qui coupait déjà le rythmeur). Le journal du portage (`sc3_log`) n'est
  pas envoyé : #308 donne la même chose au moteur (`logLater`) ; une fois fusionné et le jeu sur ce moteur, les lignes
  du portage passeront par lui.
- Trois petites PR prêtes (11/12) : `pr/texture-rescue` (textures absentes du pack lues dans les envois du jeu en mémoire,
  sans les détecteurs ni les mesures ; fenêtres de textures plafonnées à 4096), `pr/cheats-send-back` (« Send back » par
  côté dans leur onglet Cheats, `SC3_SEND_BACK`), `pr/intro-film` (le film d'intro à partir de 1,5 s au premier
  passage, avec le démarrage moderne ; l'attente noire avec la roue jusqu'au film n'est pas reprise : chez eux le logo
  Namco reste visible et les logos se passent, un autre choix de démarrage). Les triches de la carte des Chroniques
  (`mapDamage`, 0x2D0098, R-AE) viendront après la fusion de #97 et #100 (même fichier `sc3_rae.cpp`).
- À dire dans les PR (Harry, 11/12) : tous les modes de jeu ont été terminés, plusieurs fois, sur le portage (pas avec
  tous les personnages) ; la Chronique de l'épée une fois, avec les triches (trop longue sinon).
- Labyrinthe (précision de Harry, 11/12) : l'effet de flou manque dans toutes les versions de l'arène, pas seulement de
  nuit. À comparer à PCSX2 sur chacune.

## PR Moderne (#110) et les autres PR ouvertes (11/12)

Ce point remplace les plans plus haut d'une PR « corrections 2D/16:9 » et de plusieurs petites PR Moderne.

- **Décision :** une seule PR pour tout le Moderne, qui **remplace** leur « 2D at its own proportions » (leur code
  venait de la PR #51 du fork, réécrite). Le choix devient « Interface : Standard (the game's own) / Modern (retouched,
  alpha) », avec la même clé `wide_2d`. Standard, le défaut, reste le 16:9 du jeu avec sa 2D étirée.
- **Ouverte :** #110 (`pr/modern-interface`). Compilée dans la VM, jouée sous Linux : le jeu tourne comme le fork, le
  Standard s'affiche comme avant, et Standard, Moderne et « Modern fonts » s'activent et se désactivent en jeu (F2).
- **Contenu :** `sc3_wide.cpp` remplacé par le moteur 16:9 du fork, `sc3_material.cpp` passe chaque dessin 2D à
  `wide::keyed`. Toutes les valeurs (textures, profondeurs) de leur ancien `sc3_wide.cpp` sont reprises. Laissés
  dehors : la boîte noire F12/F10 et le journal `sc3_log` (notes sur stderr avec `SC3_2D_DUMP` seulement).
- `pr/wide-2d-fixes` n'est pas ouverte : son contenu est dans #110.
- **La 3D :** le choix Interface ne change que la 2D. La 3D aux bonnes proportions en 16:9 vient du patch tiré du code
  d'El_Patas (`recomp/.../sc3_patches.txt`), toujours actif dès que le jeu est en 16:9, chez eux comme dans le fork,
  quel que soit le choix Interface. Un commentaire le précise sur #110. Le seul réglage qui change la 3D est « Fight
  zoom ».
- **Idée écartée pour l'instant :** rendre ce patch désactivable (3D étirée en Standard). C'est leur choix de l'avoir
  mis toujours actif, et qui veut la 3D d'origine peut mettre le jeu en 4:3.
- **PR ouvertes du jeu, numéros :** #94 langue, #95 films HD, #96 boutons HD, #97 Astaroth (R-AE), #98 volume des
  films, #99 textures en plus, #100 sauvegardes rapides, #101 onde de choc du KO, #102 reflet du soleil, #103 films
  (bandes), #104 petits correctifs, #105 position de l'écran, #106 horloge, #107 textures récupérées, #108 renvoi par
  côté (triches), #109 film d'intro, #110 Moderne. Toutes les vérifications vertes, moteur #314 compris.
- **Essai de fusion de chaque PR avec #110 :** rien à fermer. #94, #97, #99, #101, #102, #103, #106 à #109 : sans
  conflit. #95 et #98 : simple conflit de lignes dans `sc3_settings.cpp`. À mettre à jour selon l'ordre des fusions :
  #96 (boutons HD), #100 (sauvegardes rapides), #104 (appariement du balayage), #105 (position de l'écran), dont une
  partie vit dans l'ancien `drawKeyed` : ces morceaux passent dans `wide::keyed`.
- **PR restantes, à faire dès que celles dont elles dépendent sont fusionnées :**
  - [ ] Jeu, aperçus des films du menu des modes (l'image gardée tant que le film suivant n'a pas la sienne) : après #95.
  - [ ] Jeu, recoloration des textures HD (`sc3_recolour.cpp`) : après le moteur #312.
  - [ ] Jeu, sa partie de #311 (options d'image du port, upscale coupé avec un pack) : après le moteur #311.
  - [ ] Jeu, triche de la carte des Chroniques : après #97 et #100.
  - [ ] Jeu, test de déterminisme (script Python) : après le moteur #309.
  - [ ] Jeu, mises à jour de #96, #100, #104 et #105 vers `wide::keyed` : selon l'ordre des fusions avec #110.
  - [ ] Moteur, onglet Debug (textures sans HD, BOZO_WATCH, nom du processeur, niveau du mélangeur) : après #310.
  - [ ] Moteur, suite de la latence : après #309 et #310.
  - [x] Moteur, correctif du tas (#260) : PR #317, branche `runtime/heap-below-stack` du fork du moteur (11/12). Le tas va de
    SetupHeap à EndOfHeap (le bas de la pile du fil principal) au lieu de la fin de la mémoire ; `Dispatcher::heapEnd()`
    partagé par EndOfHeap et le tas ; test `game_heap` ; 85 tests passent ; sans conflit avec les autres PR. Le
    détecteur avait montré, avant le correctif : la réserve du jeu au démarrage laisse 147 Ko libres en haut de la
    mémoire, dont 128 Ko de pile, et aucun bloc n'atteint la pile ensuite. Une fois fusionné : refaire nos références
    de déterminisme (le démarrage change dès la mesure de la réserve, mot 0x4f3894) ; le détecteur reste dans le fork.
    Essayé en jeu le 11/12 (`patches/bozoengine-heap-end.patch` dans le build du fork) : le tas a 128 Ko de moins
    (23 540 Ko libres au départ au lieu de 23 668), la réserve du jeu laisse 18 Ko libres au lieu de 147, comme sur la
    console ; intro, aperçus du menu des modes, galerie et combat normaux, aucune alerte, 60 images/s.
- **Revérification du 11/12 :** fusion d'essai de `upstream/master` avec toutes les PR ouvertes (#94 à #110), comparée
  à `rae-support`. Ce qui reste chez nous seul : les outils de débogage et de mesure, le journal, l'enregistreur de
  manette côté jeu, le robot et le déterminisme, les triches de la carte, la recoloration, l'aperçu des films, des
  fichiers de symboles R-AE (`recomp/rae03`), et du code que les mainteneurs ont réécrit à leur façon en fusionnant nos
  PR. Rien d'autre d'oublié.
- **Nettoyage des branches (11/12) :** moteur : rien à faire (`master` et les 13 branches des PR ouvertes). Portage :
  95 branches. À garder : `master`, `rae-support` et les 17 branches des PR ouvertes. À supprimer : 63 branches déjà
  dans leur `master` ou dans `rae-support`, et 13 sans PR dont le travail n'est ni chez eux ni chez nous, gardées
  d'abord en étiquettes `archive/…` (rien ne se perd) : `native-audio`, `nogs-m3`, `nogs-m5`, `pcsx2-oracle` (utile au
  banc d'essai), `pr/buttons` et `pr/language-setting` (remplacées par leurs v2), `pr/quit-button` (fait par eux
  autrement), `pr/rae03-widescreen` (#73, fermée), `pr/texture-copy-reads`, `pr/widescreen-v3`, `test/widescreen-v3`,
  `test/all-prs`, `pr/wide-2d-fixes` (dans #110). Fait le 11/12 et vérifié : 19 branches, 13 étiquettes `archive/…`
  identiques aux branches. Le `master` du fork : bouton « Sync fork » de GitHub.
- **Ensuite :** détecteur du tas (option de l'onglet Debug du fork), puis banc d'essai contre PCSX2, puis les bugs.

## Moteur 0.7.57 (11/12)

- Leur 0.7.57 redessine la fenêtre de réglages pour la manette (#315 : rangées `ui::toggleRow` / `ui::choiceRow`,
  Controls séparé par appareil). #304 (VSync) et #311 (options d'image du port) étaient en conflit : remises sur
  0.7.57, avec le nouveau style de rangées. Les options du port passent après celles du pack de textures, pour que #304
  et #311 se fusionnent aussi l'une après l'autre sans conflit.
- Essai de fusion des 13 PR moteur à la suite sur 0.7.57 : un seul conflit, d'une ligne, entre #308 et #310 (les deux
  ajoutent un `#include` au même endroit de `frame_pacer.h`) : à corriger dans celle qui sera fusionnée en second.
- Le jeu reste épinglé à 0.7.52 ; le passage à 0.7.57 se fera avec la remise à niveau du fork.

## Ordre de travail pendant la relecture des PR (décision du 11/12)

Pas d'arrêt complet en attendant les fusions, mais rien dans les zones des PR ouvertes (16:9 et Moderne :
`sc3_wide.cpp`, `sc3_material.cpp` ; réglages : `sc3_settings.cpp` ; et les fichiers des autres PR ouvertes), pour
ne pas faire deux fois les mêmes correctifs.

1. **Pendant qu'ils relisent :** seulement ce qui ne touche pas aux PR ouvertes : le détecteur du tas (débogage,
   code nouveau), puis le banc d'essai contre PCSX2 (outil à part). Les deux servent ensuite à trouver les bugs.
2. **Au fil des fusions :** corriger les conflits des PR ouvertes (#96, #100, #104, #105 vers `wide::keyed`, #95 et
   #98 dans les réglages), et envoyer les PR qui attendaient (liste à cocher plus haut).
3. **Une fois tout fusionné :** refaire le fork sur leur `master` à jour, avec les outils de débogage par-dessus : le
   fork devient une copie de leur projet.
4. **Ensuite seulement :** la chasse aux bugs et les corrections du Moderne, sur la base commune ; chaque correctif part
   directement en PR.
5. L'optimisation en dernier.

## Cartes mémoire : import des cartes « dossier » de PCSX2 (17/12)

- Demande d'un testeur : l'import de l'onglet **Memory cards** (F2) lit les cartes fichier de PCSX2 de 8 Mo (`.ps2`)
  seulement ; ni les cartes « dossier » de PCSX2 (taille illimitée), ni les cartes fichier plus grandes ne sont lues.
  Contournement actuel : reconvertir la carte en fichier de 8 Mo dans les réglages **Memory Cards** de PCSX2
  (Convert), puis l'importer.
- À étudier : l'import direct d'une carte dossier. Une telle carte range chaque sauvegarde dans un sous-dossier, comme
  les cartes du portage (`mc0`, une sauvegarde par dossier) ; la copie du dossier de la sauvegarde pourrait suffire
  (non testé), avec les fichiers propres à PCSX2 (`_pcsx2_superblock`, `_pcsx2_index`, `_pcsx2_meta`) à laisser de
  côté. Code concerné : `runtime/app/memcard_tab.cpp` et `runtime/libs/mc_image.cpp` du moteur.
    - 756 (reprise effective à 3047, jusqu'à 3476) : 0x4d98f4 (combattant 2 + 0x41c4) écrit par 0x1dd0dc, remis à 0
      dans la frame 3472 du portage ; PCSX2 l'avait déjà à 0 : même cas que 755, PCSX2 une frame en avance. Les deux
      seuls mots lus déjà différents (0x4d98f0, 0x4d98f8) le sont d'un dernier bit (dérive).
    - Banc : un écart dont les valeurs de PCSX2 sont celles du portage à la frame d'avant ou d'après est marqué
      `[timing: ...]` et compté à part (« DIFFERENCES of timing »). 757 : combat entier ; 758 : témoin.
    - 757 (combat entier, reprise à 1514, `--float-drift 0.01`, écarts de décalage marqués) : 1048 écarts, dont 23 de
      décalage d'une frame. Restent : 3472-3700, petits flottants du combattant 2 (0x4d9910 et voisins, 0,005 à 0,03,
      1 à 10 % d'écart : dérive sur de très petites valeurs) ; à partir de 3925 (début d'une manche), 0x4ba354
      (combattant 1 + 0x2414) PCSX2 3fb29aca (1,3953) / portage 3fa8ca8d (1,3187), constant, réécrit par le jeu malgré
      les valeurs données ; il entre à 4457 dans 0x4ba33c (0x1e5100 → 0x1b2650 : constante × +0x2414 de l'adversaire),
      d'où 0x4ba33c PCSX2 0,605 / portage 0,681 (760). 758 (témoin) : poke relevé, pas marqué comme décalage.
    - 759 (`--profile`, 200 frames de 1514) : 154 s, dont 77 pour les deux passages du portage et 61 pour PCSX2 ;
      `time.sleep` 58 s ; `advance` 164 ms par frame, dont 50 ms d'appui sur la touche d'avance et 50 ms d'attente
      fixe après. Changement : appui de 25 ms, plus d'attente fixe (le compteur de frames est attendu comme avant).
      761 : même mesure ; 762 : témoin ; 763 : trace de 0x4ba354 à 3925.
    - 761 (appui de 25 ms, sans attente fixe) : aucun gain (63 s pour PCSX2 contre 61) et 50 frames où la logique du
      jeu n'avait pas encore tourné ; 762 (témoin) : poke manqué ; 763 : 29 lectures de manette fausses. Changement
      annulé (l'attente de 50 ms laisse la logique de la frame finir). La lenteur n'est donc pas dans l'appui.
    - 763 (avec ce réglage, à refaire en 764) : 0x4ba354 écrit à 3925 par 0x1b2650, appelée depuis 0x1d5e60 ; la valeur
      vient de 0x1d5e20-0x1d5e54 : 2·A / (A + B), A = 0x1d43c8(combattant 1), B = 0x1d43c8(son adversaire) ;
      0x1d43c8 rend le demi-mot en [*(combattant + 0x2148) + 4] en flottant (la vie du combattant, probable). PCSX2
      1,3953 (A/B = 30/13), portage 1,3187 (A/B = 60/31) : la vie d'un combattant diffère au début de la manche.
    - 764 (763 refait avec l'avance d'origine, reprise à 3647) : même écrivain (0x1b2650 depuis 0x1d5e60). Mémoires :
      à la fin de 3924, les entrées pointées par +0x2148 des deux combattants sont les mêmes des deux côtés (combattant 1
      0x4f9318, combattant 2 0x4f92f0). À la fin de 3925, le combattant 2 (base 0x4d56c0) pointe sur 0x4f9278 dans PCSX2
      ([29, 170, 52, ...]) et sur l'entrée suivante, 0x4f92a0, dans le portage ([28, 180, 62, ...]) ; le demi-mot +4
      (52 / 62) donne 2·120 / (120 + 52) = 1,3953 et 2·120 / (120 + 62) = 1,3187. Le combattant 2 prend donc une autre
      entrée (une autre action, probable) au début de la manche. 765 (témoin) : poke relevé. 766 : trace de 0x4d7808
      (combattant 2 + 0x2148) à 3925.
    - 766 (trace de 0x4d7808 à 3925) : écrit par 0x1de1f0 (retour 0x1de24c), qui range le numéro d'action en +0x2120
      puis l'entrée de table rendue par 0x1de4c0 (mot en 0x4fabc8 + 4 × numéro) en +0x2148. Table identique des deux
      côtés. Fin de 3925 : numéro 4 des deux côtés ; le portage pointe sur l'entrée du 4 (0x4f92a0), PCSX2 sur celle du
      3 (0x4f9278), gardée toute la manche. Avant la frame, mêmes valeurs (numéro 6, entrée 0x4f92f0) ; seuls 4 mots du
      combattant 2 différaient (+0x20d0, +0x20d4, +0x394c, +0x3b38). 767 : mémoires de 3921 à 3927 des deux côtés et
      écritures de +0x2120 dans le portage.
    - 767 (mémoires de 3921 à 3927 des deux côtés, écritures de +0x2120 dans le portage) : de 3921 à 3925, mêmes
      valeurs (numéro 6, entrée 0x4f92f0) ; à 3926, numéro 4 des deux côtés, entrée du 4 dans le portage, du 3 dans
      PCSX2. Entre les frames 3924 et 3925 du portage, PCSX2 a tourné 34 frames seul (4885 → 4919 : le changement de
      manche, un chargement). Dans le portage, +0x2120 est écrit dans 3925 par 0x1d5158 (appelée depuis 0x1aa62c) puis
      par 0x1de1f0, les deux avec 4 ; 0x1d5158 range le numéro puis appelle 0x1de1f0 avec le même. Écrivains de +0x2148
      dans l'ELF : 0x1de258 (0x1de1f0), 0x2ce740 et 0x335894 (entrées 0x3e/0x3f). L'état de PCSX2 (numéro 4, entrée
      du 3) ne correspond à aucun d'eux pris seul. 768 : écritures de +0x2148 dans le portage.
    - 768 (écritures de +0x2148 du combattant 2 dans le portage) : seulement à 843 (0x4f9598), 976 (0x4f92f0, numéro 6)
      et 3925 (0x4f92a0, numéro 4), toutes par 0x1de1f0. Dans l'ELF, 15 instructions écrivent +0x2120 (0x19c294,
      0x1a01ec, 0x1a0200, 0x1a090c, 0x1acb58, 0x1acb64, 0x1b0168, 0x1d4e74, 0x1d5204, 0x1de240, 0x1e7ea8, 0x27ecf4,
      0x2ce730, 0x311000, 0x335864) : dans PCSX2, le numéro 4 a pu être écrit après coup par l'une d'elles sans mettre
      l'entrée à jour. Question ouverte : l'état du portage est cohérent (numéro 4, entrée du 4), celui de PCSX2 non
      (numéro 4, entrée du 3), juste après un chargement de 34 frames que le portage fait en une. Piste suivante, côté
      banc : marquer les écarts qui suivent un chargement.
    - `--float-drift` : deux flottants à au plus 1e-3 l'un de l'autre sont aussi de la dérive (les petites vitesses du
      combattant 2 de 757). 769 : combat entier ; 770 : témoin.

## Étude de R-AE pour un support de mods du portage (18/12, validée)

Objectif : savoir faire nous-mêmes, à partir du jeu d'origine, ce que R-AE apporte, pour que le portage le propose
comme support de mods (au lancement, ou par une option au démarrage), sans dépendre de l'équipe de R-AE. Aucun de
leurs fichiers (skins, modèles, textures) n'est repris : seule la méthode est étudiée. La branche `rae-support` reste
telle qu'elle est (R-AE et les ajouts natifs).

Placée après A3 dans l'ordre du banc. Trois points :
1. **Skins** : comment R-AE les importe (fichiers remplacés ou ajoutés sur le disque, tables de l'ELF qui les
   désignent, format des modèles et des textures).
2. **Personnages** : lesquels sont débloqués ou ajoutés (Night Terror, Abyss, peut-être d'autres). Abyss et Night
   Terror existent déjà dans le jeu d'origine (boss final, personnage caché de certains modes) : vérifier si R-AE les a
   seulement rendus jouables (tables, écran de sélection) ou s'il a ajouté des données.
3. **Gameplay de l'Arcade Edition** : où sont ses changements (code de l'ELF, fichiers de coups, dégâts, timings, ou les
   deux) et sous quelle forme on peut les appliquer au jeu d'origine.

Méthode : comparer l'ISO PAL d'origine et l'ISO R-AE 0.3, d'abord la liste des fichiers (ajoutés, supprimés, changés),
puis le contenu des fichiers changés, enfin l'ELF fonction par fonction (désassemblage, tables de données).

Compléments (18/12) :
- Vérification de tous les personnages avec un jeu fini et tout débloqué (une sauvegarde à 100 %) : savoir ce qui est
  débloqué par le jeu d'origine et ce qui l'est par R-AE.
- Forme des mods : des patchs appliqués à l'ISO du joueur (ou des fichiers chargés par le portage au lancement), jamais
  une ISO distribuée. Le portage reste sans aucune donnée du jeu : le joueur fournit son disque.
- Plus tard, hors SC3 : portage de Soulcalibur II (PS2) sur le même principe, avec ses propres mods séparés (dont le
  déblocage de personnages), sans dépendre des ISO modifiées existantes.

Banc, C5 (18/12, suite) :
- 803 (`--no-vsync`, 200 frames) : PCSX2 46,2 s contre 46,4 s pour 801 ; avance 100 ms par frame, comme avant. Aucun
  gain : l'attente de PCSX2 ne vient pas de la synchro d'écran. Option gardée, pas par défaut. 804 (témoin) : poke
  relevé, deux différences de timing (1424, 1468), comme avant.
- 805 : version du banc compilée avec `PS2X_CLOCK_DRIFT` (21,8 s), installée dans `SC3 bench`.
- Comparaison des mots (79 s sur un combat) : chaque bloc comparé d'un seul coup par numpy (3 µs pour 4 Ko), seuls
  les mots différents passent ensuite par les règles en Python. Une première version par tranches de 64 octets,
  taille arbitraire, a été remplacée avant tout essai : avec numpy, il n'y a plus de taille à choisir. Mêmes résultats
  (vérifié sur 3000 cas tirés au hasard). 808 : 200 frames avec profil ; 809 : témoin.
- Profil de 803 (200 frames, 136 s) : passages du portage 74 s (le run 2 refait à chaque test : ses mémoires sont
  effacées pour épargner le disque, son cache ne servait donc jamais), PCSX2 46 s (dont 23 s d'avance image par image
  et 10 s pour rejoindre la frame de départ), analyses de l'enregistrement 18 s (curseurs des menus, compteurs).
- Correction (décidée) : ce que le banc tire des mémoires du run 2 (tirages, curseurs des menus, compteurs, état du
  hasard aux appuis, données des menus) est gardé à côté du passage (`derived.pkl.gz`). Le test suivant avec le même
  passage, le même `replay.py` et les mêmes options le reprend tel quel : le portage n'est pas relancé et les analyses
  ne sont pas refaites. Mêmes valeurs à l'octet (mêmes mémoires, même code ; tout changement de `replay.py` refait le
  calcul). Sans effet avec `--dumps`, `--resync`, `--match`, `--state-dumps`. 808 et 809 enregistrent ces données ;
  810 (mêmes 200 frames) et 811 (témoin) doivent les reprendre.
- PCSX2 (avance de 100 ms par frame) : à étudier ensuite ; s'il n'y a pas de moyen, on s'arrête là.
- A2 commencé en parallèle de C5 (18/12, décidé) : `partie4` intercalée dans la file (8095 : du démarrage à 2000,
  menus puis début du premier combat ; ses premières sauvegardes d'état). Les tests d'optimisation suivants pourront se
  faire sur `partie4`.
- 806 (vérification de l'horloge, caméra de victoire) : la nouvelle compilation rend les sauvegardes d'état
  inutilisables (leur clé contient la version du portage) ; le test est reparti du démarrage, jusqu'à 3850 en 9 min.
  Résultat : avec l'horloge du portage en avance de 589824 cycles de plus à chaque frame, **aucune** valeur surveillée
  du portage ne bouge, à aucune frame. Les écarts de la caméra (3773-3795) et de nouveaux à 3808-3817 (mêmes mots
  0x4ba044, 0x4ba04c, 0x4ba0c4 du combattant 1) ne sont donc pas marqués « horloge ». L'hypothèse « caméra due à
  l'horloge » n'est pas confirmée du côté du portage. Piste restante : le portage paraît déjà « en retard » à chaque
  frame pour la boucle d'attente du jeu (0x46e984 = 1 chez lui, 0 dans PCSX2 à 3704) ; une horloge plus rapide ne
  change rien à un retard déjà là, une horloge plus lente pourrait le faire disparaître. `PS2X_CLOCK_DRIFT` accepte
  maintenant une dérive négative. 812 : compilation ; 813 : 3647 → 3850 avec `--clock-drift -2949120` (une
  demi-frame de retard par frame) ; 814 : témoin. Si la caméra change, la cause est la façon dont le moteur compte
  les cycles d'une frame : une correction du moteur, utile à tous les jeux. Sinon, l'horloge est hors de cause.
  807 (témoin) : poke relevé, deux différences de timing.
- A1 n'est donc pas encore clos.

## Test de déterminisme, version courte (18/12)

Un testeur (contact Discord, celui de la demande sur les cartes « dossier ») peut faire le test sur un autre PC :
c'est la vérification prévue avant le netplay. L'ancien paquet (2 × 5 min, affichage normal) est trop lourd.
`sc3_verification.py package` change :
- les rejeux en avance rapide (`PS2X_FAST_FORWARD=unlimited`, `PS2X_FAST_FORWARD_AT=0-100000`) à l'échelle de rendu
  la plus basse (`PS2X_RENDER_SCALE=1`) : le verdict repose sur les empreintes de l'état du jeu, pas sur les images ;
  deux rejeux gardés ;
- le paquet reste complet (jeu et disque compris) : le testeur n'a rien à ajouter ;
- un match court : un seul round enregistré avec `Record.bat` (le sc3.exe du jour, donc une référence à jour).
À vérifier ici avant l'envoi : que l'avance rapide garde le verdict OK (le mode déterministe coupe le temps réel).
- 808 (numpy, 200 frames) : la comparaison des mots passe à 0,6 s (contre ~4 s pour 200 frames avant) ; mêmes mots
  laissés de côté (5075/1068/920). 809 (témoin) : poke relevé. 810 (même test que 808, données du run 2 gardées) :
  **50,5 s au lieu de 139,7 s** (−64 %), passages du portage 0,5 s au lieu de ~74 s, mêmes résultats.
- 8095 (A2, `partie4` du démarrage à 2000) : aucune différence, mémoire des combattants identique à 1343, 1643 et
  1943 (Siegfried contre Kilik) ; menus : mots de curseur décalés d'un cran par moments (même mesure qu'en A0, la
  logique de menu de PCSX2 décalée de quelques frames). 8115 : `partie4` jusqu'à 4500 (fin du premier combat).
- `--no-limiter` (limiteur de vitesse de PCSX2 coupé pendant l'avance image par image) : 815 (200 frames, profil),
  816 (témoin).
- 811 (témoin, données du run 2 reprises) : poke relevé. 812 : compilation (dérive signée). 813 (horloge du portage
  en retard d'une demi-frame à chaque frame) : là encore **aucune** valeur surveillée ne bouge ; mêmes 46 écarts
  (3773-3843). 814 (témoin) : poke relevé. Avant de conclure que l'horloge est hors de cause, vérifier que la dérive
  agit vraiment : 8155 et 8156, le portage seul jusqu'à 1250, sans puis avec la dérive, avec les mots écrits par la
  boucle d'attente (0x473e00, 0x46e980, 0x46e984) relevés à chaque frame.
- 8115 (`partie4` jusqu'à 4500) interrompu par l'arrêt de la file (enregistrement du test de déterminisme : le
  portage du banc et celui de Lutris ne peuvent pas tourner en même temps dans le même préfixe) ; refait en 817.
- Test de déterminisme court (18/12) : `Record.bat` (un combat, 6714 frames), paquet `SC3 Determinism Test Short`
  fait par `sc3_verification.py` ; vérifié chez Harry : VERDICT OK, 105 empreintes sur 105 aux deux rejeux, en avance
  rapide (~75 s par rejeu, ~89 images/s). `Record.bat` garde maintenant le code de sortie du jeu (`exit.txt`) et sa
  sortie (`out.txt`). Envoyé à un testeur (autre PC).
- 815 à 817 : arrêtés tout de suite (« no Lutris game found ») : l'exécutable du jeu dans Lutris pointait vers le
  dossier du test de déterminisme, supprimé après sa compression. Le banc nomme maintenant son jeu Lutris
  (`lutris_game = "soul-calibur-3"` dans `sc3_pal.toml`) et `port.py` cherche aussi le programme dans le dossier de
  travail du jeu. Tests refaits : 818 (`--no-limiter`), 819 et 820 (dérive de l'horloge vérifiée), 821 (témoin),
  822 (`partie4` jusqu'à 4500).
- 818 (`--no-limiter`, 200 frames) : PCSX2 46,5 s, avance 100 ms par frame : aucun gain (comme la synchro d'écran
  coupée). Option gardée, pas par défaut. Le temps total (142 s) inclut le run 2 refait : la compilation 812 a changé
  le portage, ses données gardées ne valent plus (attendu).
- 819/820 (portage seul jusqu'à 1250, horloge normale puis en retard d'une demi-frame par frame depuis 1100) :
  0x473e00, 0x46e980 et 0x46e984 identiques aux deux passages, à chaque frame. Explication probable : la boucle
  d'attente du jeu attend que le compteur T3 ait avancé d'un seuil (0x106, environ une trame de lignes) ; le portage
  avance son temps à chaque lecture répétée (attente active), donc la boucle sort toujours au même compte, quelle que
  soit la dérive : elle absorbe un retard. 8215 : même passage avec l'horloge en avance (là, le compte mesuré doit
  dépasser le seuil et changer, ce qui prouverait que la dérive agit). 0x46e984 alterne 0 / 01010000 d'une frame à
  l'autre dans le portage, indépendamment de l'horloge : à comparer avec PCSX2 (0 à 3704).
- 8215 (horloge en avance d'une demi-frame par frame) : valeurs **identiques** aussi. La dérive n'agissait donc pas
  sur SC3. Cause trouvée : le jeu ne lit pas les timers matériels pour sa boucle d'attente ; le portage remplace
  0x148180 (`ElapsedLines`) et ses autres lectures d'horloge (`Lines`, `FrameClock`) par ses propres fonctions
  (`bozo/port/sc3_clock.cpp`), calculées sur l'horloge de l'EE sans passer par les timers. Correction : le moteur
  (branche `bench`) donne la dérive aux portages (`port::clockDrift`), et la branche `bench` du jeu l'ajoute dans
  `sc3_clock.cpp` (lignes, horloge de frame). Les tests 806 et 813 ne prouvaient donc rien. 823 : compilation ;
  824/825 : vérification (sans / avec dérive) ; 826 : vérification de l'horloge sur la caméra (3647 → 3850) ; 827 :
  témoin.
- 821 (témoin, `--no-limiter`) : poke relevé, deux différences de timing.
- 822 (A2, `partie4` jusqu'à 4500) : 120 différences, dont 10 de timing. Elles se regroupent : mots de manette du
  combattant 2 (0x4d7858 et voisins, 2173-2591), mots de pose du combattant 1 (0x4ba044, 0x4ba04c, 0x4ba0c4,
  2847-2860, la même famille que la pose d'après combat de `partie3`, ici à une fin de round), mots de manette du
  combattant 1 (0x4ba0d8 et voisins, 3157-3185, 3679-3712). Mémoire des combattants identique à toutes les captures
  sauf 2843 (3 mots) ; le combat continue pareil (deuxième combat contre Taki identique à 4343). La planche 08 (2543)
  montre deux images différentes alors que la mémoire est la même : la capture du portage n'est pas à la frame
  exacte (E16). 828 : `partie4` entier.
