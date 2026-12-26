# À faire

Les prochaines missions, dans l'ordre. Une ligne cochée quand c'est fait (et noté au journal, 13).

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

## Banc d'essai automatique : le portage comparé à PCSX2 (idée du 11/12, après les PR)

But : faire jouer le même jeu sur PCSX2 et sur le portage, sans personne, toute la nuit, et lire le matin un rapport des
écarts (affichage, son, état du jeu), pour trouver les bugs et mesurer, sans avoir à jouer.

- **Les parties, fabriquées par le banc, pas enregistrées à la main** (pas des dizaines d'heures de jeu) :
  - des « briques » de navigation écrites une fois (aller en Versus, choisir le personnage N et le costume M, l'arène K,
    lancer le combat, visiter un écran des options, de la galerie, des Chroniques, de la boutique…), assemblées par le
    banc pour toutes les combinaisons (personnages × costumes × arènes) ;
  - des combats courts : l'ordinateur contre l'ordinateur, KO en un coup (les triches), l'arène, les effets et le KO
    montrés en quelques secondes ;
  - une carte mémoire à 100 % (tout débloqué) au départ ;
  - à faire à la main seulement : la sauvegarde complète et un contrôle rapide que chaque brique tombe sur le bon écran.
- **Les mêmes appuis des deux côtés** : les scripts de manette du portage (et `RecordInput`, #314), convertis au format
  « Input Recording » de PCSX2.
- **Calage sur le jeu, pas sur l'horloge** : le compteur d'images et la scène du jeu lus des deux côtés (PCSX2 : sa
  mémoire par le protocole PINE ; le portage : ses relevés), les comparaisons faites au même moment du jeu.
- **Ce qui est comparé** :
  - l'image : captures à la résolution d'origine, sans pack HD, côte à côte, avec un seuil (le rendu n'est jamais
    identique au pixel près) ;
  - le son : ce que chacun joue, enregistré (PCSX2 en WAV, le portage depuis son mélangeur), découpé autour des moments
    clés (Perfect, KO, menus) : un silence d'un côté et un son de l'autre est signalé (le bip du Perfect l'aurait été) ;
  - l'état du jeu : quelques valeurs de la mémoire (vie, scène, chrono) : un écart de logique se voit.
  - Limite : le calage n'est jamais parfait (une marge de temps, des fausses alertes à trier le matin).
- **Sur le PC de Harry, sous Linux** : le banc en script natif ; PCSX2 natif (l'AppImage de préférence : le Flatpak
  range son point PINE et ses fichiers dans son bac à sable, ça marche aussi avec plus de réglages) ; le portage,
  l'exécutable Windows dans son préfixe Wine/Proton, qui écrit captures, son et relevés dans son dossier utilisateur
  lus depuis Linux. Rien à installer sur le système.
- **Pour tous les jeux** : le cœur générique, à proposer à BozoEngine (`tools/`) une fois qu'il a trouvé de vrais bugs
  sur SC3 ; chaque portage ne fournit qu'un petit fichier (où sont le compteur d'images, la scène, les valeurs à
  surveiller, ses briques). Utile ensuite à Way of the Samurai 1 et 2 sur BozoEngine.
- **Ordre** : après les PR, avant la chasse aux bugs (costumes, flou du Labyrinthe dans toutes ses versions, flammes
  d'Inferno, explosion de Nightmare, brouillard de la sélection, arène, musique).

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

## Banc d'essai contre PCSX2 : étape 1, la sonde (11/12)

- Sur le PC (Linux) : `~/sc3-bench` (`pine.py`, `probe.py`), PCSX2 2.8.2 en AppImage (`~/AppImages/pcsx2.appimage`,
  réglages à part dans `~/.config/PCSX2`, BIOS SCPH-70004 PAL copié depuis la Flatpak, sauvegarde des réglages dans
  `PCSX2.ini.bench-backup`). La sonde active PINE et le démarrage rapide, coupe patchs 16:9 et triches, démarre le jeu
  sans appui et note chaque écran (mot de scène 0x4F3808) avec le compteur d'images du jeu (0x473E08).
- Ce qui a été appris en route : PINE ne sait pas appuyer sur les boutons, et la relecture d'un `.p2m2` ne se lance pas
  en ligne de commande : les appuis passeront par une manette virtuelle (uinput, X11 et Wayland). PINE refuse de lire
  la mémoire tant que le jeu n'a pas démarré. L'ancienne branche `archive/pcsx2-oracle` (adresses USA, clavier simulé
  sous Hyprland) sert de base pour PINE et la comparaison d'images.
- Résultat, sans appui (portage : Modern start-up, sauvegardes rapides et améliorations coupés, Measures) :

  | Écran | PCSX2 | Portage |
  |---|---|---|
  | 0x1 | 288 | 94 |
  | 0x22 | 343 | 112 |
  | 0x23 | 346 | 115 |
  | 0x2 | 414 | 356 |
  | 0x1d | 565 | 480 |
  | 0x1e (film d'intro) | 814 | 730 |

  Les chargements du portage sont bien plus courts, et le compteur d'images tourne pendant les chargements : la
  comparaison se cale sur les écrans, pas sur le compteur. L'écran 0x23 dure 241 images dans le portage contre 68 dans
  PCSX2 : la carte mémoire du portage a une sauvegarde (vérification puis chargement), celle de PCSX2 est vide. L'écran
  des logos (0x1d), minuté par le jeu, dure 250 images dans le portage et 249 dans PCSX2 : le même.
- Ensuite : une carte mémoire identique dans les deux, prévenir les mainteneurs (message prêt à rédiger), puis l'étape 2
  (menus, manette virtuelle).

## Banc d'essai : la commande tout-en-un, le chien de garde, le rapport (11/12)

- Où en est la V1 (11/12) : fait et vérifié sur la machine de Harry : PCSX2 piloté, le portage lancé par le banc, la
  même carte, le fichier de réglages par jeu, la manette virtuelle, les trajets (avec « press … until change ») suivis
  des deux côtés, la comparaison des écrans et des captures, la compilation dans la VM depuis le host, les appuis du
  portage gardés d'une fois sur l'autre. Ajouté ce jour, à essayer : `bench.py` (ci-dessous). Après la V1 : la
  recherche du portage plus rapide (sauvegardes d'état ou lecture en direct).
- `tools/bench/bench.py` : pour chaque trajet du jeu (`games/<jeu>/*.route`, ou `--routes a,b`), la partie PCSX2, la
  partie du portage, la comparaison des écrans et des captures, puis un rapport HTML à ouvrir dans le navigateur
  (`results/<jeu>/report/<date>/index.html`, avec pour chaque trajet ses fichiers et ses images à côté). `--build`
  compile et installe d'abord (`build.py`, arrêt si la compilation échoue) ; `--card` la même carte pour les deux.
- Les problèmes, du plus grave au moins grave : 1 un plantage, un blocage, un délai dépassé ou un trajet non suivi
  (d'un côté ou de l'autre) ; 2 des écrans qui diffèrent (un écran que l'une des parties n'a jamais montré) ; 3 une
  capture qui diffère nettement (plus de la moitié de l'image) ; 4 un peu (plus d'un cinquième). Les écarts de durée
  des écrans (les chargements) ne sont pas des problèmes.
- Le chien de garde : `probe.py` arrête la partie si le compteur d'images du jeu ne bouge plus pendant `--stall`
  secondes (30) (« STALLED ») et note si PCSX2 se ferme (« CLOSED ») ; le portage est arrêté après `--port-timeout`
  secondes par partie (300) et un code de sortie autre que 0 est noté comme un plantage. Dans tous les cas le banc
  note le problème et passe au trajet suivant.
- Les écarts déjà expliqués : `games/<jeu>/known.txt`, une ligne par écart (« trajet: morceau de la ligne du
  problème  # pourquoi ») ; ils sont montrés à part, en gris, et ne comptent plus parmi les problèmes.
- Les trajets d'enquête (`title_fade`, `title_input`, `solo_cross`) sont rangés dans `games/sc3_pal/diag/` : lancés à
  la main, pas par `bench.py` (qui ne prend que `title` et `solo_menu`). Sur le host, les anciennes copies à la racine
  de `games/sc3_pal/` sont à retirer (les nouvelles sont déjà dans `diag/`).
- Vérifié ici sur des parties simulées (le rapport, les captures côte à côte, un blocage noté, un écart connu) ; pas
  encore sur la machine de Harry.
- Premier essai chez Harry (11/12, `bench.py --build --routes solo_menu`) : tout s'enchaîne, le rapport s'ouvre ;
  le chemin est maintenant affiché comme un lien `file://` (clic dans le terminal) et le rapport s'ouvre tout seul
  dans le navigateur à la fin (`xdg-open`, `--no-open` pour ne pas). Mais le rapport n'est pas encore utile : il
  signale des « images différentes » qui ne sont pas des bugs. Deux causes, à corriger avant tout le reste :
  1. pas le même cadrage : R-AE démarre en 16:9 sur une carte vide, et dans le portage le 16:9 active le patch
     d'écran large (El_Patas, toujours actif en 16:9) qui change le champ de la 3D (les livres du menu ne sont pas au
     même endroit), alors que le PCSX2 du banc n'a pas de patch. Il faut les deux en 4:3 : une carte du banc avec une
     sauvegarde réglée en 4:3, donnée aux deux (`--card`) ;
  2. pas le même moment : une capture prise pendant un fondu ou une animation tombe à un instant différent de chaque
     côté (les chargements diffèrent). Il faut capturer quand l'image ne bouge plus (`shot ... when still` : attendre
     que deux images de suite soient presque identiques), des deux côtés.
- La carte du banc (11/12) : Harry a fait une sauvegarde dans le PCSX2 du banc (l'AppImage, dont la carte pointait sur
  celle de la dernière partie, `runs/sc3_pal/20261211-215207-pcsx2/memcards/Mcd001.ps2` : la sauvegarde
  `BESCES-53312SC3`). Copiée en `~/sc3-bench/cards/sc3_pal_4x3.ps2`, et `games/sc3_pal.toml` la donne aux deux parties
  quand `--card` n'est pas donné (`[bench] card`). Les cartes du banc restent hors du dépôt (`cards/` ignoré : ce sont
  les sauvegardes de chacun). À vérifier : que l'écran y est bien réglé en 4:3.
- Corrigé : la recherche du portage avait tout refait après `bench.py --build` (6 parties) : l'empreinte des appuis
  gardés prenait la date de `sc3.exe`, changée par la réinstallation même sans changement. Elle prend maintenant le
  contenu de l'exe.
- Vérifié par Harry : la carte du banc est bien réglée en 4:3 (seul réglage changé avant la sauvegarde).
- `shot NOM still` (11/12) : une capture prise une fois l'image au repos (fin d'un fondu, d'un chargement, d'une
  animation) : des captures l'une après l'autre jusqu'à ce que deux de suite soient presque identiques (moins de 2 %
  de l'image nettement différente et un écart moyen sous 3, `shots.nearly_same`), la dernière gardée ; 600 images au
  plus, sinon la dernière prise et une note. PCSX2 : une capture après l'autre (environ 1,5 s chacune). Portage : une
  capture toutes les 20 images sur 600 dans la même partie, la première au repos gardée, la série rangée dans
  `shots/still/`. Les deux côtés montrent ainsi le même moment du jeu malgré des chargements différents. `title` et
  `solo_menu` s'en servent (et plus d'attente fixe avant Croix : la capture « still » du menu attend qu'il soit prêt).
  Vérifié ici sur une série d'images simulée (fondu puis image fixe : la première image fixe est gardée).
- Premier essai de `shot … still` chez Harry (11/12, `bench.py --routes solo_menu`, 7 min) : le rapport disait
  « picture differs clearly » sans aucune image. Trois défauts du banc, corrigés :
  1. `probe.py` a planté sur la première capture « still » : il lisait le PNG de PCSX2 avant qu'il soit écrit en
     entier (la taille ne bougeait plus pendant 50 ms, mais le fichier n'était pas fini). Une capture ne compte
     maintenant qu'une fois son PNG complet (son dernier bloc, IEND, présent). Le banc n'avait pas vu le plantage :
     un script du banc qui se termine en erreur est maintenant un problème de niveau 1 dans le rapport ;
  2. le portage n'a fait que 65 captures sur 93 demandées : les séries de plusieurs captures « still » tombaient sur
     les mêmes images (le portage n'en fait qu'une par image), et l'association dans l'ordre se décalait. Les
     captures sont maintenant associées par image (une seule par image, copiée pour chaque nom qui la demande) ;
  3. la série d'une capture « still » du portage était prise pendant que le trajet continuait (les appuis suivants
     changeaient l'image) : d'où « never came to rest » pour le menu et le livre. Maintenant, comme PCSX2 qui attend,
     la recherche du portage prend chaque série dans une partie à part qui s'arrête là (seulement les appuis d'avant),
     trouve l'image où elle se pose, et le trajet repart de cette image ; la partie finale prend une seule capture
     à cette image. Une partie de plus par capture « still » la première fois ; les images de repos sont gardées avec
     les appuis (`route_cache`).
- Deuxième essai (11/12), relu par Harry : captures fausses et rapport peu clair. Ce qui s'est passé (journaux) :
  - deux images noires de suite (le début d'un fondu, le passage de l'écran titre au menu) comptaient pour « l'image
    au repos » : la capture `title` est noire des deux côtés, `mode_menu` noire dans PCSX2 et l'écran titre en train de
    disparaître dans le portage ; et dans le portage, Croix est parti trop tôt (pendant la transition) et n'a pas
    ouvert le livre « Solo », alors que PCSX2 l'a ouvert. Corrigé : un écran noir (luminosité moyenne sous 12) n'est
    jamais « au repos » (`shots.nearly_same`) ; les images de repos déjà trouvées sont oubliées (l'empreinte des appuis
    gardés porte maintenant un numéro de version du banc) ;
  - la page montrait une seule image « PCSX2 | portage | différence » sans dire laquelle était laquelle. Maintenant
    trois images côte à côte sous leur nom (« PCSX2 (the reference) », « The port », « Difference (white: differs) »),
    chacune à la taille d'image du jeu, avec une phrase pour les chiffres (part de l'image nettement différente, écart
    moyen, luminosité de chaque côté) ;
  - le son n'était pas coupé : les fichiers envoyés sur le host juste après leur modification étaient partis dans
    leur version précédente. Renvoyés et vérifiés sur le host ; chaque envoi est désormais relu sur le host.
- Plus rapide (11/12, question de Harry) : où passe le temps. PCSX2 tournait bridé à la vitesse de la console (une
  minute jusqu'à l'écran titre) : il tourne maintenant sans limite ni synchro verticale (`[Framerate] NominalScalar =
  0`, `[EmuCore/GS] VsyncEnable = false` ; `probe.py --normal-speed` pour la vitesse normale) ; le jeu fait la même
  chose, PCSX2 comptant son propre temps. Les captures « au repos » de PCSX2 se comptent alors en nombre (8 au plus)
  et non plus en images. Le portage, lui, est déjà à fond (environ 500 images/s en déterministe) ; son temps part
  dans le démarrage de Proton à chaque partie de la recherche (une dizaine de secondes chacune) et dans ses captures
  (1280×960) : sa fenêtre est maintenant à la taille du jeu (`PS2X_WINDOW_SIZE=640x480`), captures plus petites et
  plus vite écrites. Le vrai remède à la recherche (ne plus relancer le portage à chaque appui) demande de piloter le
  portage en direct (`LiveScriptInput` exposé par le portage, ou le serveur PINE du moteur) : à faire après.
- Les deux parties sont maintenant muettes par défaut (demande de Harry) : PCSX2 sortie coupée (`OutputMuted`), le
  portage avec la sortie son muette de SDL (`SDL_AUDIO_DRIVER=dummy`). Le son du jeu est toujours calculé : rien ne
  change dans ce que fait le jeu. `--sound` (aussi sur `bench.py`) le garde, PCSX2 à 15 %.
  Le portage n'était pas muet pour autant : la variable arrivait bien (`run.txt`) mais SDL, sous Proton, ouvrait quand
  même la sortie normale (« Speakers (PulseAudio Output) » dans le journal). Remplacé : `port.py` crée pour la partie
  une sortie muette sur le serveur de son (`pactl load-module module-null-sink sink_name=bozo_bench_silent`, comme
  PipeWire et PulseAudio le permettent, sans rien installer), y envoie le portage (`PULSE_SINK`), et la retire à la
  fin. Sans `pactl`, une note dit que le portage n'est pas muet.
- À faire ensuite (demande de Harry) : un onglet « Audio » dans F2 du moteur (volume général 0-100 %, `PS2X_VOLUME`,
  une case pour couper le son quand la fenêtre n'est pas au premier plan, et un point d'accroche pour les réglages de
  son des portages, comme celui de l'onglet Video), puis, côté jeu, le volume des cinématiques de SC3 déplacé dans
  cet onglet. Deux PR (moteur, puis jeu), un patch dans le fork en attendant.

## Banc d'essai : la comparaison des captures, le fondu de l'écran titre (11/12)

- Plus aucune commande à taper dans la VM : la compilation passe par `build.py` (SSH) ; un changement dans Windows
  (installer un outil) passera par une commande lancée sur le host. Le banc se lance toujours depuis le host (une
  ligne), les résultats sont lus dans `~/sc3-bench`.
- `tools/bench/shots.py` et `png.py` : les captures de même nom des deux parties comparées (`compare.py --shots`).
  Les bandes noires retirées (le portage montre une image 16:9 avec des bandes, PCSX2 du 4:3 : sur le premier
  trajet, 1280×960 recadré en 1280×720 côté portage), les deux ramenées à 640×448 (la taille d'image du jeu), puis :
  la luminosité moyenne de chacune, l'écart moyen (0-255) et la part de l'image qui diffère nettement (plus de 40 sur
  sa couleur la plus différente), et une image des trois côte à côte (PCSX2, portage, différence éclaircie) dans
  `results/<jeu>/shots/`, le tableau dans `results/<jeu>/shots.txt`. Pillow s'il est installé, sinon la bibliothèque
  standard (`png.py` lit et écrit les PNG avec zlib). Sur le premier trajet : écran titre 21 contre 82 de luminosité,
  88 % de l'image différente (le fondu) ; après l'écran titre, 89 % (l'écran titre contre le menu des modes).
- `games/sc3_pal/title_fade.route` : une capture toutes les 10 images depuis l'arrivée de l'écran titre jusqu'à
  120 images, puis Start, puis une capture 120 images plus tard. Pour comparer la courbe du fondu des deux côtés et
  savoir si l'appui à 60 images tombait trop tôt dans PCSX2.
- Premier essai bloqué : PCSX2 n'a écrit que 2 captures sur 14 (ses fichiers sont nommés à la seconde près, une
  capture demandée avant que la précédente soit écrite se perd), et `probe.py` attendait sans fin les captures
  manquantes. Corrigé : chaque capture est attendue avant la suivante (3 s au plus, sinon notée « never written »,
  la partie continue) ; les étapes d'un trajet partent de la fin de l'étape précédente, comme dans la recherche du
  portage, pour qu'une capture un peu longue ne décale pas les attentes suivantes ; le trajet prend une capture toutes
  les 20 images (t000 à t120) au lieu de 10.
- Deuxième essai (11/12) : les captures arrivent toutes dans PCSX2 (la plus longue à écrire : 1,5 s). Résultats :
  - le fondu : dans PCSX2, l'écran titre est encore noir 40 images après son arrivée (luminosité 1,9) quand celui du
    portage apparaît déjà (29,7) ; 80 images après, PCSX2 montre le logo sans le texte « Appuyez sur la touche Start »,
    le portage le montre déjà. Le fondu de PCSX2 a environ 40 images de retard : le mot d'écran passe à 0x6 avant la
    fin du chargement de l'écran titre, plus long dans PCSX2 (comme les autres chargements). Pas un bug du portage ;
  - mais Start ne fait toujours rien dans PCSX2 sur l'écran titre, même 192 images après son arrivée (texte affiché,
    appui tenu 20 images), alors que le même Start passe bien le film d'intro, et que dans le portage il ouvre le menu
    des modes. Le journal de PCSX2 (`~/.config/PCSX2/logs/emulog.txt`, lu en lecture seule) montre la manette virtuelle
    ouverte comme SDL-0 (« XInput Controller », 6 axes et 11 boutons : le nom que SDL lui donne) et le jeu qui passe
    la manette en mode analogique pendant l'écran titre (« DS2 Config Finished … AL: On - AB: Locked »). Piste : la
    manette virtuelle ne passe plus après ce changement de mode, ou l'écran titre attend autre chose. Test suivant :
    `games/sc3_pal/title_input.route` (Start tenu 30 images 240 images après l'écran titre, puis Croix).
  - corrigé au passage : le portage nomme une capture d'après la première image qu'il affiche après l'image demandée
    (`frame_003048.png` pour 3039 au début de l'écran titre), les captures sont donc renommées dans l'ordre.
- Troisième essai (`title_input.route`, 11/12), réglé : la manette virtuelle marche. Start tenu 30 images, 240 images
  après l'arrivée de l'écran titre : PCSX2 ouvre le menu des modes (0x7) 28 images plus tard (vu à l'écran par Harry).
  Dans PCSX2 l'écran titre n'écoute Start qu'au bout de 3 à 4 secondes (à 192 images, rien) : le jeu finit de charger
  derrière ; le portage l'écoute dès une seconde environ et change d'écran à l'image même de l'appui. De même, Croix
  tenu 30 images, 122 images après l'arrivée du menu des modes, ne fait rien dans PCSX2 (le menu finit d'apparaître)
  alors que le portage ouvre le livre « Solo ». Ce sont les chargements, plus courts dans le portage : pas des bugs.
- Leçons pour les trajets :
  - une attente fixe calée sur le portage tombe trop tôt dans PCSX2 : il faut une commande qui appuie et recommence
    tant que l'écran ne change pas (« press START until change », avec une limite), dans les deux parties ;
  - la recherche du portage relance le jeu depuis le démarrage à chaque appui (6 parties de 20 s environ pour ce
    trajet, plus le démarrage de Proton) : c'est long. À faire : garder le script d'appuis trouvé et le réutiliser
    tant que le trajet et l'exe du portage n'ont pas changé (une seule partie la fois suivante), puis les points de
    reprise (sauvegardes d'état) pour ne plus repartir du démarrage.
- Fait (11/12) :
  - `press START until change` (options `every N`, 30 par défaut, et `within N`, 3000) : appuie, puis recommence
    toutes les N images tant que le mot d'écran ne change pas. PCSX2 le suit en direct ; pour le portage, chaque
    nouvel appui demande une partie de plus (le portage, plus rapide, n'en demande en général qu'un). Le jeu prend un
    appui dans l'image où il le lit : le journal du portage peut montrer le changement d'écran à l'image même de
    l'appui, la recherche en tient compte. Vérifié sur un jeu simulé (changement immédiat ou 5 images plus tard).
  - Les appuis trouvés pour le portage sont gardés dans `results/<jeu>/route_cache/<trajet>.json` avec une empreinte
    de ce dont ils dépendent (le trajet, la carte, l'exe du portage, `built_from.ini`, les réglages) : tant qu'elle
    est la même, `port.py --route` fait une seule partie qui les vérifie ; sinon il cherche à nouveau.
  - `games/sc3_pal/solo_menu.route` : du démarrage au livre « Solo ». Ouvrir le livre ne change pas le mot d'écran
    (toujours 0x7) : cet appui-là est un appui simple, après 240 images pour que le menu ait fini de charger dans
    PCSX2 aussi. Il faudra un repère de plus que le mot d'écran pour les sous-menus (V2 : d'autres valeurs de la
    mémoire du jeu).
- Essai de `solo_menu.route` (11/12) :
  - `press START until change` marche des deux côtés : PCSX2 a pris le quatrième appui sur l'écran titre (environ
    90 images après son arrivée), le portage le troisième (60 images). Le film est passé au premier appui des deux
    côtés.
  - Les appuis gardés n'ont pas resservi : la vérification comparait la liste des appuis telle quelle, et un même appui
    y figurait deux fois (celui qui passe le film est aussi le premier essai sur l'écran titre). Le portage a donc tout
    recherché une deuxième fois (6 parties de plus) : l'ensemble a pris une douzaine de minutes. Corrigé (comparaison
    sans doublons).
  - La recherche du portage reste lente : chaque partie redémarre le jeu sous Proton (une vingtaine de secondes,
    démarrage de Proton compris). Pistes pour plus tard : repartir d'une sauvegarde d'état prise juste avant le
    dernier appui connu (le portage sait sauver et charger un état à une image donnée, `--save-state-at`,
    `--load-state`) ; ou une lecture en direct du portage (le moteur a déjà `LiveScriptInput`, un script d'appuis relu
    à chaque changement, que le portage SC3 n'expose pas encore ; ou le serveur PINE du moteur, BozoEngine#318).
  - Croix sur le menu des modes, 240 images après son arrivée : le portage ouvre le livre « Solo », PCSX2 non (sa
    capture montre le menu, les livres encore en mouvement). Test suivant, PCSX2 seul : `solo_cross.route` (10 s sur
    le menu, puis Croix trois fois, une capture après chacun).
  - Résultat de `solo_cross.route` : le journal de PCSX2 montre la cause, un bug du banc et non du jeu. Après une
    capture (1,5 à 2 s pour PCSX2 pendant lesquelles le jeu avance de 80 images), l'appui suivant était calculé sur
    l'image d'avant la capture : appuyé puis relâché aussitôt (« down CROSS frame 4040 », « up CROSS frame 4120 » à la
    même seconde), trop court pour que le jeu le voie. C'est aussi ce qui avait fait « ignorer » Start sur l'écran
    titre plus tôt (Start juste après une capture). Corrigé dans `route.py` : après une capture, la suite est calculée
    à la lecture suivante, sur l'image atteinte ; l'appui est tenu le temps demandé. Les conclusions d'avant sur
    « l'écran titre qui n'écoute Start qu'au bout de 3 à 4 s dans PCSX2 » sont donc à revoir : il a pris le 4ᵉ appui
    de `press START until change` (vers 90 images), appuis qui ne suivaient pas une capture.
    Vérifié après la correction (11/12, PCSX2 seul) : Croix ouvre le livre « Solo » au premier appui (vu à l'écran
    par Harry). La manette virtuelle et Croix sont donc bons ; l'écart « Croix ignoré dans PCSX2 » n'existait pas.
  - À regarder : sur le menu des modes, « Solo » est écrit en jaune dans PCSX2 et en blanc dans le portage (et les
    livres ne sont pas à la même place). Peut-être une animation prise à un autre moment (le choix qui clignote, les
    livres qui glissent), peut-être un vrai écart : à vérifier sur plusieurs images de suite.
- À regarder : l'écran titre du portage paraît plus clair et délavé que celui de PCSX2 sur la capture (luminosité 225
  contre 158, au même moment du jeu à quelques images près). Peut-être l'éclat animé du logo pris à un autre moment,
  peut-être un vrai écart de rendu (mélange, luminosité) : à vérifier sur plusieurs images de suite.

## Banc d'essai : le setup de référence, la VM pilotée en SSH, les points faibles (11/12)

**Le setup de référence (décision du 11/12).** Le banc ne prend en charge qu'un seul setup, celui sur lequel il est
développé et vérifié ; qui veut toutes ses fonctions utilise le même. Deux niveaux :
- le banc (comparer PCSX2 et le portage, trajets, captures) : Linux (X11 ou Wayland), Python 3.11 ou plus, le portage
  dans Lutris avec un runner Proton (GE-Proton par umu), PCSX2 en AppImage (`~/AppImages/pcsx2.appimage`) avec son
  propre BIOS ;
- la boucle automatique (compiler puis tester sans personne au clavier) : en plus, la compilation Windows du portage
  dans une VM WinBoat (Windows 11 dans Docker, image `dockur/windows` ; la façon la plus rapide de monter une VM
  Windows) avec MSYS2, pilotée depuis le host par SSH. On teste l'exe Windows que les joueurs lancent, compilé par le
  même compilateur que d'habitude (pas de version Linux du portage : Harry préfère compiler sous Windows).
Le guide d'installation pas à pas est dans le README du banc (`tools/bench/README.md`, section « The reference
setup »), en anglais.

**La VM pilotée en SSH (en cours de mise en place, 11/12).** Les termes : « host » = le Linux Mint de Harry, « VM » =
Windows dans WinBoat.
- Ce qui a été lu de WinBoat (`~/.winboat/docker-compose.yml`, en lecture seule) : `dockur/windows:6.05`, 6 cœurs,
  16 Go, Windows 11 en français, utilisateur `harry`. Les ports de la VM joignables depuis le host sont déclarés dans
  ce fichier (8006 web, 7148 le serveur de WinBoat, 7149 QMP, 3389 bureau à distance), tous sur 127.0.0.1 ; aucun ne
  permet de lancer une commande (le serveur de WinBoat n'a que des routes pour les applications, l'état, les icônes et
  sa mise à jour). Le dossier personnel du host est partagé avec la VM (`${HOME}:/shared`, vu dans Windows comme
  `\\host.lan\Data`).
- Les étapes données à Harry :
  1. host : une clé pour le banc, `ssh-keygen -t ed25519 -f ~/.ssh/winboat_bench -N "" -C "sc3-bench"`, sa partie
     publique copiée dans `~/sc3-bench/winboat_bench.pub` (fait) ;
  2. VM : Paramètres → Système → Fonctionnalités facultatives → **Afficher les fonctionnalités** (la liste en dessous
     ne montre que celles déjà installées : le client OpenSSH y est déjà) → **Serveur OpenSSH** → Ajouter (en cours
     d'installation) ; puis `services.msc` → OpenSSH SSH Server → démarrage automatique, Démarrer ; puis, dans
     l'invite de commandes en administrateur (pas MSYS2), la clé copiée depuis `\\host.lan\Data\sc3-bench\` vers
     `C:\ProgramData\ssh\administrators_authorized_keys` (droits limités aux administrateurs et à SYSTEM par
     `icacls ... /inheritance:r /grant *S-1-5-32-544:F /grant *S-1-5-18:F`, les SID marchant dans un Windows en
     français) et vers `C:\Users\harry\.ssh\authorized_keys` ;
  3. host : `~/.winboat/docker-compose.yml` sauvegardé (`docker-compose.yml.bak`) puis réécrit avec deux changements,
     `USER_PORTS: "7148,22"` (les ports que dockur fait passer à Windows) et `- 127.0.0.1:2222:22`, puis
     `sudo docker compose up -d` ;
  4. host : un `Host winboat` dans `~/.ssh/config` (127.0.0.1, port 2222, utilisateur harry, la clé du banc,
     `StrictHostKeyChecking accept-new`), puis `ssh winboat ver`, qui doit afficher la version de Windows sans mot de
     passe.
- Fait et vérifié le 11/12 : le serveur OpenSSH installé dans la VM (long à installer, par Windows Update), la clé
  copiée (« 1 fichier(s) copié(s) », icacls « 1 fichiers correctement traités »), le `docker-compose.yml` réécrit
  (`docker ps` : `127.0.0.1:2222->22/tcp` à côté des ports habituels de WinBoat, qui marche comme avant ; l'interface
  de WinBoat ne montre pas le redémarrage du conteneur), `ssh winboat ver` répond « Microsoft Windows [version
  10.0.26200.9711] » sans mot de passe.
- Sécurité : le port n'écoute que sur 127.0.0.1 (le host seul, jamais le réseau), la connexion est par clé. Une mise
  à jour de WinBoat peut réécrire son `docker-compose.yml` et retirer le port : le banc dira alors que la VM est
  injoignable, et il suffira de remettre les deux lignes.
- `tools/bench/build.py` (11/12) : la compilation lancée dans la VM par SSH puis installée dans le dossier du jeu.
  - Lu dans la VM par SSH : MSYS2 dans `C:\msys64` ; la compilation produit le dossier du jeu dans
    `C:\sc3\build-rae03\SC3` (`built_from.ini`, `disc.iso`, `packs`, `Play SC3.cmd`, `sc3.exe`, `sc3_build.json`,
    `sc3_symbols.txt`, `SCES_533.12`).
  - La section `[build]` de `games/sc3_pal.toml` : l'hôte SSH (`winboat`), le dossier de MSYS2, la commande (la même
    qu'à la main : la branche `rae-support` remise à jour puis `bash scripts/fork_build.sh`), le dossier produit, et
    les fichiers jamais copiés (`disc.iso`, `SCES_533.12`, `Play SC3.cmd`). Ces chemins sont ceux de Harry : chacun met
    les siens.
  - La commande passe par l'invite de commandes de la VM (pas de guillemets doubles dedans), avec `MSYSTEM` réglé sur
    l'environnement où se trouve g++ (UCRT64, sinon MINGW64) ; le journal de la compilation va dans
    `runs/sc3_pal/<date>-build/build.log`, une ligne affichée de temps en temps pour montrer qu'elle avance.
  - L'installation est tirée par le host (scp par le même SSH, pas par le partage `\\host.lan\Data` : une session
    SSH ouverte par clé n'a pas forcément accès aux partages réseau) : la liste des fichiers produits (taille, date)
    lue dans la VM par le `find` de MSYS2, seuls ceux qui diffèrent du dossier du jeu sont copiés (dates gardées),
    rien n'est supprimé. Le dossier du jeu est celui du jeu dans Lutris (`SC3 RAE 03`, celui où Harry joue).
  - `python3 build.py --check` (VM et MSYS2 seulement), `--no-install`, `--install`.
  - Premier essai (11/12) : tout marche. `--check` : « Microsoft Windows [version 10.0.26200.9711], MSYS2 UCRT64 ».
    La compilation : branche remise à jour, les six premières étapes de `sc3_build.py` sautées (rien à refaire), la
    compilation proprement dite en 19,2 s, 19,6 s en tout : seuls les fichiers changés sont recompilés, les
    20 minutes ne valent que pour une compilation complète (code du jeu retraduit, `recompile`). L'installation a
    copié 11 fichiers la première fois (les packs aussi : leurs dates différaient de la copie faite à la main), les
    suivantes ne copieront que ce qui change. Les lignes de la compilation s'affichent maintenant en direct
    (`--quiet` pour une ligne de temps en temps).

**Les points faibles du setup, à corriger (ordre : le SSH, puis les cœurs, puis ccache).**

| Point faible | Concerne | Correction |
|---|---|---|
| Une compilation complète (code du jeu retraduit) prend environ 20 minutes, la VM n'a que 6 fils sur les 16 du Ryzen 7 3800X (8 cœurs) ; une compilation ordinaire, elle, ne prend que quelques dizaines de secondes | le setup (config WinBoat) | fait le 11/12 : `CPU_CORES: "12"` dans `~/.winboat/docker-compose.yml` (fichier réécrit en entier, l'ancien gardé en `docker-compose.yml.bak`, puis `sudo docker compose up -d`). Sans risque pour la machine (le processeur gère sa température) ; le host garde 4 fils : ne pas compiler en jouant. Ne compte que pour les compilations complètes |
| Pas de cache de compilation : tout le code traduit du jeu (d'énormes fichiers C++) est recompilé | le setup (ccache dans MSYS2) et le portage (le script de compilation doit s'en servir) | à réévaluer : la compilation ne refait déjà que ce qui a changé (19 s au premier essai de `build.py`) ; ccache ne servirait qu'après un nettoyage ou une retraduction. Si le moteur doit changer sa façon de générer ce code, PR à part |
| Trois endroits à garder en phase : le dépôt dans la VM, le dossier du jeu sur le host, les scripts du banc | le banc | la commande de compilation du banc par SSH (ci-dessus) |

**Résultats du premier trajet (`games/sc3_pal/title.route`, 11/12).** Les deux l'ont suivi jusqu'au bout.
- Portage : Start à son image 3033 passe le film (écran titre 0x6 à 3039), Start à 3099 ouvre le menu des modes (0x7,
  « Choix du mode » : Solo, Combat VS, Magasin, Options) ; son script d'appuis : `3033:START/6,3099:START/6`.
  Quatre parties de recherche puis la partie finale, quelques secondes chacune.
- PCSX2 : Start à 3337 passe le film (0x6 à 3348), mais Start à 3408, 60 images après l'arrivée de l'écran titre,
  le laisse sur l'écran titre ; la capture à ce moment montre l'écran titre encore en train d'apparaître (luminosité
  moyenne 18 contre 60 dans le portage). Premier écart à étudier : le fondu d'apparition de l'écran titre et le moment
  où il accepte Start (fondu plus lent dans PCSX2, ou appui qui tombe trop tôt). Prochaine étape pour trancher : des
  captures toutes les 10 images pendant l'écran titre des deux côtés.
- Les captures n'ont pas la même forme : le réglage 16:9 du jeu est actif par défaut dans R-AE (le portage l'a noté
  dans `cards/screen_wide.txt` : 1), le portage montre donc une image 16:9 avec des bandes noires dans sa fenêtre
  1280×960 ; PCSX2 montre l'image du jeu en 4:3 (903×677). La comparaison d'images devra retirer les bandes et
  ramener les deux à la taille d'image du jeu.

## Banc d'essai : les trajets calés sur les écrans (11/12)

- L'outil reste entièrement en anglais (code, messages, README, fichiers de trajets) : il doit servir à tous, pas
  seulement aux francophones. Seule cette doc du fork est en français.
- `tools/bench/route.py` : un trajet est un fichier texte écrit une seule fois pour les deux parties, calé sur les
  écrans du jeu et non sur les numéros d'image (les chargements diffèrent) :
  `screen 0x6` (attendre cet écran, tout de suite s'il y est déjà ; `within N` : abandon après N images, 3000 par
  défaut), `wait 30` (laisser passer N images), `press START` (tenu 6 images ; `press CROSS 10`), `shot title` (une
  capture nommée, des deux côtés). Les trajets sont rangés à côté des réglages du jeu : `games/<jeu>/*.route`.
- PCSX2 suit un trajet en direct (`probe.py --route`) : PINE lit l'écran à chaque lecture, la manette virtuelle
  appuie, les captures prennent le nom donné. La partie s'arrête à la fin du trajet.
- Le portage ne se lit pas encore en direct (pas de serveur PINE dans le moteur) : `port.py --route` trouve l'image de
  chaque appui dans son propre journal, et relance le portage après chaque nouvel appui (en mode déterministe, les
  images avant un appui sont les mêmes à chaque fois ; une partie de menus prend quelques secondes). Une dernière
  partie prend les captures. Le script d'appuis du portage pour ce trajet est gardé
  (`results/<jeu>/port_route_pad_script.txt`) : il rejoue le trajet à l'identique.
- Limite connue : le script d'appuis du portage compte ses images finies, ses écrans le compteur du jeu ; quelques
  images d'écart au plus (premier écran à l'image 3 du portage, 0 dans PCSX2). Les attentes d'un trajet gardent de la
  marge.
- Premier trajet : `games/sc3_pal/title.route` (le film d'intro passé avec Start, l'écran titre, Start, puis une
  capture) : les numéros des écrans après l'écran titre ne sont pas encore connus, ce trajet sert à les découvrir.

## Banc d'essai : la manette virtuelle pour PCSX2 (11/12)

- `tools/bench/vpad.py` : une manette faite avec uinput du noyau (`/dev/uinput`) : un périphérique d'entrée, pas un
  événement de fenêtre, donc pareil sous X11 et Wayland. Bibliothèque standard seulement (les ioctl de uinput écrits
  d'après `uinput.h`, vérifiés contre l'en-tête du noyau). Ses propres identifiants USB (1209:5343, le vendeur de test
  de pid.codes) : PCSX2 est lancé avec `SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT=0x1209/0x5343`, il ne voit qu'elle
  (la vraie manette de Harry n'interfère pas) ; `SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1` (pas besoin que la fenêtre
  ait le focus). Codes de manette Linux (disposition Xbox) que SDL associe seul : Croix au sud, Rond à l'est, Carré à
  l'ouest, Triangle au nord ; gâchettes L2/R2 en axes, croix directionnelle en chapeau.
- Mise en place une seule fois sur le PC (si `python3 vpad.py check` le demande) : charger le module `uinput` au
  démarrage (`/etc/modules-load.d/uinput.conf`) et une règle udev qui donne `/dev/uinput` à l'utilisateur devant
  l'écran (`/etc/udev/rules.d/60-bozo-bench-uinput.rules`, `TAG+="uaccess"`). Les commandes sont affichées par
  `vpad.py check`. `python3 vpad.py test` appuie sur chaque bouton pendant 20 s.
- `probe.py --press FRAME:BOUTON[/IMAGES]` : un appui à une image du jeu (tenu 6 images par défaut).
  `--shots N,N` : des captures à ces images. Le port 1 de PCSX2 est lié à la manette virtuelle (`SDL-0`), le port 2
  vide, et sa capture d'écran est liée au bouton guide de la manette : ni clavier ni fenêtre au premier plan. Les
  captures vont dans `runs/<jeu>/<date>-pcsx2/shots/`, renommées `frame_N.png`.
- `port.py --shots N,N` : les captures du portage (`--capture-dir`, `--capture-frames` du portage), dans le `shots/`
  de sa partie (`frame_00000N.png` : ses images finies, quelques-unes de plus que le compteur du jeu au départ).
- Premier essai (11/12, `probe.py --frames 4000 --shots 3300,3600 --press 3400:START`) : tout marche. `/dev/uinput`
  était déjà accessible sur le PC (rien à installer). Start appuyé à l'image 3400 pendant le film d'intro (0xc) : le jeu
  passe à l'écran titre (0x6) à l'image 3402. Les deux captures sont prises par le bouton guide (903×677, la taille de
  la fenêtre) : 3300 noire (le début du film), 3600 l'écran titre. Reste à vérifier : Croix, Rond, Carré, Triangle au
  bon endroit (dans les menus, étape des trajets).
- Trouvé grâce à la capture : la console du PCSX2 du banc est en français (BIOS réglé ainsi), le portage en anglais
  par défaut. `games/sc3_pal.toml` met `SC3_LANGUAGE=fr` (la langue de la console du banc), sinon les captures ne
  se compareraient pas.

## Banc d'essai : l'outil rendu générique, branche `tools/bench` du moteur (11/12)

- La vérification du film de l'éditeur : avec `SC3_LOGO_FILM=1`, 0x1e dure 2222 images dans PCSX2 et 2174 dans le
  portage (-48 : le chargement du film, plus court) ; « Produced by NAMCO » 241 des deux côtés. La base est validée.
- Le banc est dans le fork du moteur : `tools/bench/` (branche `tools/bench`, faite sur `tools/ps2-memcard` car elle
  utilise `tools/memcard/ps2_memcard.py` ; à refaire sur `master` du moteur quand la PR des cartes sera fusionnée).
  En anglais, comme le reste du moteur ; `README.md` décrit chaque fichier et le premier résultat. Python 3.11 ou plus
  (lecture des `.toml`), bibliothèque standard seulement.
- Ce qui est propre au jeu est sorti des scripts dans un fichier de réglages par jeu, `games/<jeu>.toml`
  (`games/sc3_pal.toml` pour SC3, l'exemple ; un portage gardera le sien dans son propre dépôt) :
  - `[game]` : le nom, la clé (le nom des dossiers `runs/<jeu>/` et `results/<jeu>/`), le numéro du disque
    (`SCES-53312`, vérifié par PINE : une partie sur un autre disque s'arrête) ;
  - `[pcsx2]` : l'ISO ;
  - `[anchors]` : les adresses du compteur d'images et du mot d'écran ;
  - `[port]` : le programme, l'ELF et le disque à côté, le slug Lutris (vide : trouvé tout seul), la ligne du journal
    qui donne un nouvel écran (une expression régulière, en attendant le serveur PINE du moteur) ;
  - `[port.env]` : les variables du portage pour les réglages d'origine (les `SC3_...`).
  Les réglages du moteur (`PS2X_...`) et de PCSX2 restent dans les scripts : les mêmes pour tous les jeux.
- Chaque script prend `--game <nom ou fichier>` (par défaut le seul fichier de `games/`). Les résultats sont
  maintenant dans `results/sc3_pal/` et les parties dans `runs/sc3_pal/` (les anciens à la racine de `results/` et
  `runs/` restent tels quels).
- Les copies des scripts qui étaient dans `docs/fork/tools/bench/` sont retirées : la source est la branche du moteur.
- Vérifié après le remaniement (11/12) : le disque reconnu (`SCES-53312`), les dossiers `runs/sc3_pal/` et
  `results/sc3_pal/`, les mêmes écrans qu'avant. `compare.py` sépare maintenant les écrans du portage venus après la
  fin de la partie PCSX2 (le portage va plus loin dans le même nombre d'images, ses chargements étant plus courts :
  pas un écart) des écrans que PCSX2 aurait sautés (un vrai écart).

## Banc d'essai : les mainteneurs prévenus (BozoEngine#318, 11/12)

L'issue BozoEngine#318 (« Proposal: a PCSX2 comparison bench ») présente le banc aux mainteneurs : le but, la sonde
sur SC3, la manette virtuelle, le calage sur les écrans, la même carte mémoire (SoulCaliburIII_Recomp#111), la
comparaison d'images avec tolérance ; la partie générique viendrait dans BozoEngine (Python sous `tools/`, comme les
outils de capture). Un commentaire ajoute : Linux seulement, PCSX2 puis le portage l'un après l'autre, et la question
du petit serveur PINE dans le moteur (option de débogage, TCP local, PR à part, coupé par défaut). En attente de leur
réponse avant d'écrire ce serveur.

Ordre de travail retenu (11/12) : la vérification du film de l'éditeur ; le banc dans une branche `tools/bench` du
fork du moteur ; le fichier de réglages par jeu (tout ce qui est propre à SC3 sorti des scripts) ; la manette
virtuelle (appuis et captures de PCSX2) ; les trajets calés sur les écrans (jusqu'au menu principal d'abord) ; les
captures au même moment et un premier rapport ; les points de reprise ; le chien de garde.

## Banc d'essai contre PCSX2 : le portage lancé par le banc (11/12)

Les scripts du banc sont dans `~/sc3-bench` sur le PC. Depuis le 11/12 leur source est `tools/bench/` du fork du moteur
(branche `tools/bench`, partie de `tools/ps2-memcard`, voir plus bas) ; `~/sc3-bench` en est une copie, avec
`ps2_memcard.py` (`tools/memcard/`) à côté. Une comparaison d'un démarrage sans appui :

    cd ~/sc3-bench && python3 probe.py && python3 port.py && python3 compare.py

- `port.py` lance le portage comme Lutris le lance, sans rien installer et sans toucher au jeu de tous les jours :
  - il lit la configuration du jeu dans Lutris (le `.yml` du dossier `games` de Lutris : le programme, le préfixe, le
    runner, ses variables comme `GAMEID=umu-5`) ; le jeu est trouvé tout seul (celui dont le dossier contient
    `sc3.exe`), ou par `--lutris-game <slug>` ;
  - il lance `sc3.exe` (pas `Launch.bat`) avec umu, le lanceur que Lutris utilise pour les runners Proton
    (`runtime/umu/umu-run` de Lutris, avec `PROTONPATH` = le runner GE-Proton, `WINEPREFIX` = le préfixe), dans le bac à
    sable de la Flatpak de Lutris (`flatpak run --command=umu-run --env=... net.lutris.Lutris`). Un Lutris installé sans
    Flatpak est pris en charge aussi (umu lancé directement). La commande de suivi de Lutris (`prefix_command`, le
    script `lpm-winetrace` de Ludis) n'est pas utilisée ;
  - chaque partie a son dossier `runs/<date>-port/` : le dossier utilisateur du portage (`PS2X_USER_DIR`, vide : pas de
    `video.ini`, donc pas de pack HD), sa carte mémoire (`--card-dir`), son journal (`PS2X_LOG_FILE`), `run.txt` (la
    fiche de la partie : runner, carte, variables, `built_from.ini` du portage), `runner.txt` (les messages de Proton).
    Les chemins sont passés au portage en chemins Windows (`C:` dans le préfixe, `Z:` pour le reste) ;
  - les réglages d'origine par variables : `PS2X_DETERMINISTIC=1`, `PS2X_RENDER_SCALE=1`, `PS2X_TEXTURE_UPSCALE=off`,
    `SC3_MODERN_START=0`, `SC3_LOGO_FILM=1` (le film de l'éditeur, que le portage saute par défaut), `SC3_QUICK_SAVES=0`, `SC3_MOVIE_PACK=0`, `SC3_TTF_FONTS=0`, `SC3_WIDE_2D=0`,
    `SC3_WIDE_ZOOM=0`, plus `SC3_TRACE_SCENE=1` (les écrans dans le journal), `PS2X_NO_DIALOGS=1`,
    `PS2X_PAUSE_IN_BACKGROUND=0`, `UMU_RUNTIME_UPDATE=0`. Le 4:3 vient de la carte (vide : 4:3). Les packs du jeu
    (`packs/` : 2D, textures et modèles d'origine, ce avec quoi le portage dessine) restent : ce ne sont pas des packs HD ;
  - le portage se ferme seul à l'image demandée (`--quit-after`, 3000 par défaut). Au-delà de `--timeout` (900 s), seul
    le groupe de processus de la partie est arrêté (jamais `wineserver -k` : les autres jeux du préfixe continuent) ;
  - le résultat : `results/port_probe.txt`, les écrans avec le compteur d'images du jeu, au même format que
    `results/pcsx2_probe.txt`.
- `probe.py` (PCSX2) donne maintenant à PCSX2 une carte neuve à chaque partie (`runs/<date>-pcsx2/memcards/Mcd001.ps2`,
  le dossier des cartes de l'AppImage pointé dessus, le port 2 coupé) : vide par défaut, ou avec les sauvegardes de
  `--card`. Les deux scripts prennent la même `--card` (une carte `.ps2` ou un dossier de carte du portage) : les deux
  partent de la même carte. Les réglages de l'AppImage sont ceux du banc (sauvegarde d'origine :
  `PCSX2.ini.bench-backup`).
- `compare.py` : les deux côte à côte, écran par écran (calés sur l'ordre des écrans, pas sur le compteur), la durée de
  chaque écran dans chacun et l'écart ; dans `results/compare.txt`.
- Premier essai (11/12, carte vide des deux côtés) : tout marche du premier coup. umu se lance depuis la Flatpak
  (`steamrt4`, GE-Proton11-12, protonfixes de `umu-5`) ; les messages « Not sharing /usr/lib/lpm » et « unable to use
  parent for game drive » de `runner.txt` sont sans effet. En mode déterministe le portage ne suit plus l'horloge :
  environ 550 images du jeu par seconde, les 3000 images en 14 s (PCSX2 : 55 s).

  | Écran | PCSX2 (début, durée) | Portage (début, durée) | Écart |
  |---|---|---|---|
  | 0x0 | 0, 288 | 3, 92 | -196 (chargement) |
  | 0x1 | 288, 55 | 95, 18 | -37 (chargement) |
  | 0x22 | 343, 3 | 113, 3 | 0 |
  | 0x23 (carte) | 346, 68 | 116, 68 | 0 : la même carte vide, la même vérification |
  | 0x2 | 414, 151 | 184, 124 | -27 (chargement) |
  | 0x1d (logos) | 565, 249 | 308, 250 | +1 |
  | 0x1e (film de l'éditeur) | 814, au moins 2186 | 558, 72 | le portage saute ce film (réglage, voir plus bas) |
  | 0x31 (« Produced by NAMCO ») | absent | 630, 241 | |
  | 0xc (film d'intro) | absent (pas encore atteint) | 871 | |

  Premier écart trouvé par le banc : dans PCSX2 le mot d'écran reste à 0x1e jusqu'à la fin (image 3000), alors que le
  portage passe par 0x31 puis 0xc et joue le film. À regarder à l'écran des deux côtés (ce que PCSX2 affiche pendant
  0x1e) avant de conclure : bug du portage, ou même affichage avec un autre mot d'écran.
  Vu à l'écran (second passage de PCSX2) : pendant 0x1e, PCSX2 joue le film d'intro, et l'arrêt à l'image 3000 tombe à
  la fin du film. Le journal du portage n'a aucune ligne `[sc3:movies]` pendant son 0x1e (72 images) : le film n'y est
  pas joué ; il ne l'est qu'en 0xc, après « Produced by NAMCO » (0x31). Piste : le portage saute le film d'intro en
  0x1e (peut-être seulement en mode déterministe), puis le joue plus tard. Suite : les deux jusqu'à l'image 6000, et le
  portage une fois en temps réel (`port.py --real-time`, ajouté pour séparer un écart du mode déterministe d'un écart
  du portage).
- Jusqu'à l'image 6000 (11/12) : réglé. PCSX2 : 0x1e dure 2222 images (le film de l'éditeur, THX), puis 0x31
  « Produced by NAMCO » (241 images) et 0xc (le film d'intro). Le portage, en déterministe comme en temps réel (le même
  déroulement à une image près, 60 images/s en temps réel, 511 en déterministe) : 0x1e 72 images, puis 0x31 241 images
  (le même que PCSX2) et 0xc. L'écart vient du réglage **Publisher's logo** du portage (`SC3_LOGO_FILM`), coupé par
  défaut : le portage saute le film de l'éditeur. Ce n'est pas un bug ; le banc le met désormais (`SC3_LOGO_FILM=1`
  dans les réglages d'origine de `port.py`). À la prochaine comparaison, 0x1e doit durer pareil des deux côtés.
  L'écran 0x1e est donc le film de l'éditeur, 0xc le film d'intro (pas l'inverse, comme supposé au premier essai).

## Banc d'essai contre PCSX2 : la conception revue (11/12)

Trois tours de réflexion, puis chaque point repris. V1 : la première version ; V2 : ensuite ; V3 : plus tard.

**Les fondations (V1)**
- PCSX2 piloté par PINE : fait (la sonde).
- Les appuis : une manette virtuelle (uinput) pour PCSX2 (PINE n'appuie pas), autorisée une fois ; elle sert aussi de
  clavier virtuel pour les touches de PCSX2 (capture d'écran, dump du GS). Pour le portage : ses scripts d'appuis,
  à rendre relatifs aux écrans (un appui « 30 images après l'entrée dans l'écran 0x6 ») au lieu du numéro d'image.
- Le portage lancé par le banc : sous Proton (le runner GE-Proton de Lutris, préfixe `~/Games/soul-calibur-3`) avec ses
  réglages d'origine en variables (4:3, Standard, sans pack ni upscale, déterministe). Fait le 11/12 : `port.py`
  (section « le portage lancé par le banc » ci-dessus).
- Le calage sur les écrans et les compteurs du jeu : validé par la sonde.
- Une carte mémoire identique : l'outil d'import/export des cartes `.ps2` (SoulCaliburIII_Recomp#111), pour le moteur.
  Fait le 11/12, branche `tools/ps2-memcard` du fork du moteur :
  - `tools/memcard/ps2_memcard.py` (le banc ; copie dans `~/sc3-bench`) : `list`, `check`, `import`, `export`,
    `selftest`. Validé sur les cartes de Harry : ECC identique à celui de PCSX2 sur toutes les pages, aller-retour
    portage → carte → portage identique ; une carte faite par l'outil est lue par PCSX2 (les deux sauvegardes R-AE
    vues et chargées en jeu) ; la sauvegarde à 100 % de PCSX2 importée dans le portage se charge (tout débloqué, les
    touches de la sauvegarde avec : le jeu les garde dans la sauvegarde). La sauvegarde du portage d'avant ce test est
    dans `resurrected-arcade-edition/mc0.backup-20261211-184959`.
  - Pour les joueurs : l'onglet **Memory cards** de F2 (`runtime/libs/mc_image.cpp` pour le format, le même octet pour
    octet que le script ; `runtime/app/memcard_tab.cpp` pour l'onglet ; test `mc_image`, 85 tests passent). Côté jeu :
    `game.memoryCards = opt.cardDir` (`sc3_window.cpp`), à proposer après la PR du moteur. Dans le fork par
    `bozoengine-memory-cards.patch` (doc 02). Essayé en jeu le 11/12 : import et export fonctionnent ; les fenêtres
    s'ouvrent dans le dossier des cartes de PCSX2 (la fenêtre de Wine ne montre pas les dossiers cachés), les
    sauvegardes déjà sur la carte du portage sont cochées. Reste : ouvrir la PR du moteur, puis la ligne côté jeu.
- La vitesse : le portage aussi vite que le PC le permet (mode déterministe, il ne suit plus l'horloge) ; PCSX2 en
  vitesse illimitée, limité par son rendu (logiciel, le plus fidèle, pour les images ; matériel, rapide, pour le
  déroulement).
- La sûreté : chaque partie dans un dossier jetable (copie de la carte et des réglages) ; un chien de garde qui note
  un blocage ou un plantage (derniers appuis, état), relance et continue ; la fiche de chaque partie (versions du
  portage, du moteur, de PCSX2, BIOS, réglages).
- Le contrat moteur / jeu dès le départ : le moteur fournit le mécanisme, chaque portage déclare où lire son écran et
  son compteur, ses trajets, ses points de synchronisation.

- Les points de reprise (passés en V1 le 11/12, idée de Harry : aller droit à la section à revoir) : une sauvegarde
  d'état prise dans les deux au même moment du jeu (entrée du menu principal, début d'un combat), les parties
  suivantes repartent de là. PCSX2 sauve et charge par PINE ; le portage charge un état au lancement (le moteur sait
  le faire). Les deux formats ne se mélangent pas : un état par côté. Un état du portage devient illisible quand une
  nouvelle version change ce qu'il contient : le banc le refait seul en rejouant le trajet jusque-là.

**Les rapports (V1)**
- Les captures prises au même moment du jeu, la meilleure des quelques images voisines (PINE ne sait pas mettre en
  pause : pas de gel exact).
- Une carte des différences avec des cadres sur les zones ; les problèmes semblables regroupés (une texture absente
  sur 300 images = un rapport) ; un classement simple par gravité (écran noir, blocage, grande zone, le reste).
- Chaque problème reproductible : le script d'appuis jusque-là et une sauvegarde d'état du portage juste avant.
- Les détecteurs du portage relevés dans le même rapport (textures sans HD, surveillance des bugs, tas, erreurs).
- Le portage contre lui-même (deux passages identiques, comme DeterminismFight.bat) : une perte de déterminisme est un
  bug à part (le netplay en dépend).
- Une liste des différences connues (un fichier texte) ; une page HTML simple (côte à côte, carte des différences,
  comment reproduire).

**Ensuite (V2)**
- La première différence : les variables clés lues à chaque image dans les deux pendant la partie, la première image
  où elles s'écartent notée directement (plutôt qu'une recherche par dichotomie qui relance la partie).
- Les dessins comparés : le dump du GS de PCSX2 (`archive/pcsx2-oracle`'s `gsdump.py`) contre la liste de dessin du
  portage, par texture (le portage ne refait pas le GS primitive par primitive : on compare les textures utilisées).
- Les sons déclenchés lus en mémoire dans les deux (la file des demandes du pilote son), pas l'onde.
- Toute la mémoire comparée à un point de synchronisation, nommée par la table des symboles (le tas est le même des
  deux côtés depuis #317).
- Le hasard calé au début d'un combat (trouver où SC3 garde l'état de son générateur), pour les combats CPU contre CPU.
- Les balayages générés (chaque arène, personnage, costume, menu) et la carte de couverture.
- Les références gardées : PCSX2 ne rejoue que quand un trajet change ; les nuits suivantes, le portage seul.
- Le suivi d'une nuit à l'autre (nouveaux, corrigés).
- Sans PCSX2 : les tests d'endurance (des heures, des dizaines d'arènes : musique qui s'arrête, arène qui ne charge
  pas), le portage de base contre le portage en HD (pack de textures), les performances écran par écran.

**Plus tard (V3)**
- Les deux rendus de PCSX2 comparés entre eux, seulement sur un écran contesté (PCSX2 douteux là).
- L'avis enregistré depuis le rapport (vrai bug / normal) vers la liste des différences connues.
- Retrouver le commit fautif : demande de compiler chaque version (20 min dans la VM) ; seulement avec une compilation
  Linux rapide sur le PC.

**Écarté après réflexion**
- « Apprendre le bruit en faisant tourner PCSX2 deux fois » : PCSX2 est déterministe, deux passages donnent la même
  chose. Le vrai bruit vient du hasard du jeu qui n'est pas au même point dans les deux : à caler (V2), pas à masquer.

**Pour tous les jeux, pas seulement SC3 (deux passes de plus, 11/12)**
- Règle : n'importe quel portage, sans rien déclarer au départ ; chaque information ajoutée rend le banc plus précis.
- Générique : PINE et la manette virtuelle, les cartes mémoire PS2, le lancement du portage dans le mode de base du
  moteur (ses variables `PS2X_` communes), la comparaison des images et de toute la mémoire, les dossiers jetables,
  le chien de garde, les rapports, le suivi.
- Par jeu, dans un petit fichier de réglages : ses repères (écran en cours, compteur), ses trajets dans un langage
  commun du moteur (« quand l'écran vaut 0x6, attendre 30 images, START »), sa table des symboles (facultative).
- En option par jeu : le calage du hasard, les sons déclenchés (chaque jeu a son pilote son ; sinon le volume au fil du
  temps, à vitesse normale), les balayages.
- Les repères en trois niveaux : aucun (alignement sur la ressemblance des images), découverts (un outil cherche dans la
  mémoire, pendant un démarrage dans PCSX2, les valeurs qui changent pile aux changements d'écran, un humain confirme),
  déclarés par le portage.
- Les appuis ne sont pas exacts à l'image près dans PCSX2 (la manette virtuelle peut tomber une image avant ou après) :
  les comparaisons au coup près se font sans appui en cours de jeu (combats CPU contre CPU, démos d'attente que le jeu
  joue seul, départ d'un point de reprise de PCSX2 juste avant).
- Vérifications avant de comparer : le même disque et le même exécutable des deux côtés (pas USA contre PAL, pas SC3
  contre R-AE), le même mode vidéo (PAL 50, PAL60, NTSC). Chaque référence garde sa version de PCSX2 (à refaire après
  une mise à jour de PCSX2).
- Rien n'est partagé par le banc : BIOS, ISO et captures restent sur la machine de chacun.
- Une commande d'accueil pour un nouveau jeu : vérifie PCSX2, le BIOS, le disque, la manette virtuelle, puis lance la
  découverte des repères.
- La partie émulateur interchangeable (BozoEngine fait aussi du PS1, que PCSX2 ne fait pas).
- **Linux seulement** (décision du 11/12) : rien n'est fait pour Windows. La manette virtuelle reste une pièce à part
  (le seul endroit lié au système) : si les mainteneurs veulent Windows, ils l'écriront eux-mêmes (ViGEm).

**Cible : Linux, Lutris et l'AppImage de PCSX2 (dernière passe de vérification, 11/12)**

Les outils de départ : Linux, Lutris (le portage sous Proton, son runner GE-Proton) et PCSX2 en AppImage, tous libres,
gratuits et faciles à installer ; le banc sert d'abord au fork. Chaque point de la conception revu avec cette cible :
- Lancer le portage : avec le runner que Lutris a installé et le préfixe du jeu, lus dans la configuration du jeu dans
  Lutris (ou donnés une fois dans un fichier de réglages du banc). Lutris étant en Flatpak ici, le portage se lance
  dans le bac à sable de Lutris (`flatpak run --command=...`), où son runner marche sans rien installer d'autre. Les
  variables du moteur (`PS2X_...`) passent telles quelles à travers Wine. La version Linux native du portage n'est pas
  utilisée : on teste ce que les joueurs jouent.
- Ne rien toucher au jeu de tous les jours : chaque partie du portage a son propre dossier utilisateur jetable
  (`PS2X_USER_DIR`, que le moteur connaît déjà) avec une copie de la carte mémoire ; le préfixe et `SC3 RAE 03` ne sont
  que lus. Arrêter le portage : seulement son propre processus (pas un `wineserver -k` qui couperait d'autres jeux).
- Les appuis du portage : ses scripts d'appuis (`ScriptInput`, ou `LiveScriptInput`, un fichier relu à chaque
  changement) ; une manette branchée n'est pas lue quand un script est donné. La manette virtuelle (uinput) ne sert
  qu'à PCSX2, dont les réglages du banc la lient à son seul Pad 1 (ta vraie manette n'interfère pas).
- Les deux l'un après l'autre, pas en même temps : la comparaison se cale sur les écrans du jeu, pas sur l'heure. PCSX2
  d'abord (ses relevés deviennent des références), puis le portage. Plus de manette virtuelle vue par les deux, plus de
  partage du processeur et de la carte graphique.
- Lire l'état du portage pendant sa partie : il n'a pas de PINE. Amélioration retenue : un petit serveur PINE dans le
  moteur (option de débogage), en TCP sur la machine (comme le PINE de PCSX2 sous Windows ; Wine fait passer le TCP
  vers Linux). Le même code du banc lit alors les deux (écran en cours, compteur, mémoire, sauvegarde d'état), et les
  appuis du portage peuvent se caler sur les écrans en direct. Générique : utile à tous les portages.
- PCSX2 : AppImage, réglages à part dans `~/.config/PCSX2` (ceux de la Flatpak intacts), version figée (pas de mise à
  jour automatique), BIOS du joueur. Sous X11 comme sous Wayland : aucune commande propre à un bureau.
- Les cartes mémoire : celles du portage sont des dossiers dans le préfixe (`.../AppData/Roaming/SoulCaliburIII_Recomp/`
  `resurrected-arcade-edition`), celles de l'AppImage des `.ps2` dans `~/.config/PCSX2/memcards` : l'outil d'import /
  export passe de l'une à l'autre.
- Le reste de la conception reste valable tel quel (repères, rapports, V2, V3).

**Règle de licence (11/12, à respecter pour tout le banc et l'outil des cartes)**
- BozoEngine est sous licence MIT et sa doc exige qu'aucun fichier ne vienne d'un émulateur (PCSX2, DuckStation…).
  Donc : **ne jamais copier de code de PCSX2 ni d'un autre outil sous GPL** (mymcplus, …) dans le moteur, le portage
  ou les outils.
- Permis : piloter PCSX2 de l'extérieur par son protocole PINE (notre client est écrit par nous) ; écrire nous-mêmes un
  serveur PINE dans le moteur d'après la description du protocole ; écrire l'outil des cartes mémoire d'après la
  description publique du format des cartes PS2.
- Les boutons HD (Input Prompts de Kenney, CC0) et les polices modernes (EB Garamond, BIZ UDPMincho, Della Respira, SIL
  Open Font License, licences jointes) restent compatibles : ce ne sont pas du code d'émulateur, et leurs licences
  permettent de les distribuer avec le projet.


## Banc d'essai : des données pour trouver la cause, le portage qui suit PCSX2 (11/12)

Le rapport du test `solo_menu` du 11/12 au soir ne comparait pas les mêmes moments :

- PCSX2, sans limite de vitesse, prenait ses captures « au repos » jusqu'à 8 fois de suite (environ 250 images du jeu
  passent pendant qu'il en écrit une) : l'écran titre a tenu environ 2000 images et le jeu est passé à sa démo (le
  combat filmé avec « APPUYEZ SUR LA TOUCHE START ») ; START l'a ramené au titre et CROSS est tombé ailleurs.
- Le portage avait une capture de retard : « mode_menu » montrait encore le titre, « solo » montrait le menu des modes
  (CROSS appuyé avant que le menu soit affiché).

Ce qui a été fait :

- **Captures de PCSX2 bornées** : une série « au repos » s'arrête au plus tard 600 images du jeu après sa première
  capture ; l'image de chaque capture est lue au moment où le bouton s'enfonce (avant, c'était celle d'avant la série).
- **Le portage suit PCSX2** (`port.py --follow`, ce que fait `bench.py`) : PCSX2 note tout ce qu'il fait avec l'image du
  jeu (`results/<jeu>/pcsx2_timeline.json`), le portage refait chaque appui, capture et lecture de mémoire au même
  moment du jeu, compté depuis l'écran où il a eu lieu (les chargements diffèrent, le temps du jeu depuis un écran non).
  Le portage n'est relancé que quand de nouveaux appuis sont placés : 4 lancements pour le trajet Solo au lieu de 11,
  un seul quand rien n'a changé (cache). Si le portage n'arrive pas à l'écran suivant de PCSX2, le banc s'arrête là
  et le dit (`DIVERGED`, problème 2), avec l'image du portage à ce moment-là.
- **La mémoire du jeu comparée** : à chaque capture, PCSX2 lit la mémoire du jeu par PINE (la partie de l'exécutable,
  ses variables, trouvée dans l'ISO : `ps2_disc.py`), deux fois de suite ; le portage écrit la sienne aux mêmes moments
  (nouvelle option du moteur `PS2X_RAM_DUMP=<image>,…` et `PS2X_RAM_DUMP_DIR`, patch `bozoengine-ram-dump.patch` ici,
  branche `tools/bench` du moteur). Ce qui change entre deux lectures d'un même côté (minuteries, animations) est
  écarté ; le reste qui diffère est listé par adresse, avec la section de l'exécutable et les deux valeurs, les petits
  écarts en premier (une variable fait quelques octets).
- **Le rapport** : en haut de chaque trajet, la première différence ; pour chaque capture, l'image du jeu, l'écran et le
  nombre d'images depuis son début, la zone qui diffère le plus découpée et agrandie, la mémoire qui diffère, les
  lignes du journal du portage sur cet écran ; puis les avertissements et erreurs du journal. Le tout aussi dans
  `<trajet>/bug_report.md`, à coller tel quel dans une issue (bouton Copier dans la page).

Pas encore vérifié sur la machine de test : le build avec le nouveau patch (à faire avec `bench.py --build`), la
lecture de la mémoire par lots dans PCSX2 (si PCSX2 la refuse, le banc le note et continue sans), le premier passage
du portage en mode « suivi ».

Premier passage sur la machine de test (11/12) : le build avec le patch passe, PCSX2 accepte la lecture de la mémoire
par lots (5,6 Mo en 0,1 s), le portage suit PCSX2 en 4 lancements. Deux causes de fausses différences restaient :

- **PCSX2 sans limite de vitesse** prend ses captures des dizaines d'images après qu'on les demande (le livre Solo
  déjà ouvert sur une capture demandée au relâché de CROSS ; l'écran titre déjà allumé chez PCSX2, encore noir chez le
  portage au même moment) et sa série « au repos » n'avait le temps que d'une capture. PCSX2 tourne maintenant à la
  vitesse de la console (`--fast` pour l'ancien comportement, sur un simple démarrage).
- **Les icônes HD des boutons** du portage (par défaut) diffèrent de celles du jeu chez PCSX2 : le banc lance le
  portage avec `SC3_BUTTONS=game`.

Deuxième passage (11/12) : les trois captures montrent enfin la même page au même moment chez PCSX2 et chez le portage
(titre, menu des modes, livre Solo ; le « Solo » jaune contre blanc était un clignotement). Restaient deux bruits du
banc, corrigés : la comparaison tolère qu'une image soit décalée d'un pixel (chaque contour sortait en différence), et
la mémoire écarte les mots qui sont des adresses des deux côtés (où une chose a été rangée en mémoire diffère, pas ce
que le jeu contient). La luminosité est maintenant mesurée à part (« port brighter » par couleur, puis ce qui diffère
encore une fois les luminosités ramenées au même niveau).

**Premier vrai écart trouvé : le portage est plus clair que PCSX2 sur toutes les captures**, × 1,25 à × 1,6 (titre :
luminosité moyenne 205 contre 146, presque saturé ; menu des modes 110 contre 81 ; livre Solo 95 contre 75). Ce n'est
pas un réglage du jeu : au même moment, la structure d'affichage du jeu (pointeur `Display` 0x46EA34 → 0x46E880) a les
mêmes valeurs des deux côtés (luminosité +0x54 = 1, échelle +0x160 = 1, fondu +0xE0 = 0, couleurs +0x60/+0x64/+0x68
identiques). L'écart vient donc du rendu du portage (copie de l'écran en `Highlight2`, mélanges, couleurs des
sommets…). Courbe mesurée sur le livre Solo (centiles de luminosité PCSX2 → portage) : 29→38, 56→70, 72→93, 89→115,
120→149, 221→232 ; sur le titre : 42→94, 88→167, 146→240. À creuser.

Trajet `boot_screens` (démarrage sans appui, 11/12) pour savoir d'où vient le surplus de clarté du portage
(« × » : le portage par rapport à PCSX2) :

| Capture | Luminosité PCSX2 / portage | × | Différent ensuite |
|---|---|---|---|
| Logos (Sofdec, ADX) | 34,8 / 38,4 | 1,10 | 9,6 % |
| « Produced by NAMCO » | 65,8 / 68,8 | 1,05 | 4,6 % |
| Film de l'éditeur (0x1e) | 243,5 / 242,8 | 1,00 | 2,8 % |
| Film d'intro (0xc) | — | — | pas la même image du film (le lecteur du portage n'est pas calé image par image sur celui du jeu) |

Le film de l'éditeur est identique : la sortie finale du portage (présentation, fenêtre) n'éclaircit pas l'image. Les
images 2D simples le sont à peine (5 à 10 %). Le gros de l'écart (× 1,3 à × 1,6) est sur l'écran titre et les menus :
il vient de la façon dont le portage dessine ces écrans (mélanges de couches, modulation des textures par la couleur
des sommets, effets de lueur), pas de l'affichage. Prochaine étape : sur l'écran titre, couper une à une les catégories
de dessins dans le portage pour voir laquelle apporte la clarté en trop.

**Cause trouvée (11/12) : la lueur des menus prenait toute l'image.** Le journal du portage montre deux lueurs gardées
par des objets des menus (0x1705B0 sur NTSC, 0x170658 sur SCES : mode 0x48, ajout Cs × FIX ; FIX 0x1E et 0x88 ;
références 0x28 et 0xDE). Le code du jeu (lu dans la mémoire du jeu relevée par le banc, 0x170100 sur SCES) copie l'image
à demi-taille avec un test d'alpha : TEST_2 = référence << 4 | 0x3000B, soit ATE, ATST GEQUAL, AREF la référence, AFAIL
KEEP, sur une demi-image d'abord effacée en noir. Seuls les pixels dessinés avec un alpha au moins égal à la référence
brillent. Le portage (`sc3_offscreen.cpp`, `drawGlow`) copiait toute l'image, sans test : toute l'image était floutée
puis ajoutée sur elle-même (jusqu'à × 1,06 avec FIX 0x88), d'où l'écran titre presque saturé et les menus × 1,3.

Corrigé : `drawGlow` efface la demi-image et teste l'alpha comme le jeu. Le moteur ne savait pas lire l'alpha de l'image
en la copiant (il valait toujours 1) : nouvelle option `Material::frameAlpha` (patch `bozoengine-frame-alpha.patch`,
à proposer au moteur). Limite connue : le moteur garde l'alpha de l'image jusqu'à 0x80 ; une référence au-dessus (0xDE)
ne laisse donc rien passer, ce qui est juste pour tout pixel dessiné à 0x80 ou moins, comme sur la console.
À vérifier avec le banc (`bench.py --build`).

Vérifié avec le banc après la correction (11/12, `bench.py --build`) :

| Capture | Avant (× portage / PCSX2, % différent) | Après |
|---|---|---|
| Écran titre | × 1,41, 89 % | × 0,89, 35 % |
| Menu des modes | × 1,36, 38 % | × 1,15, 22 % |
| Livre Solo | × 1,26, 16 % | × 1,08, 12 % |

Le gros de l'écart a disparu. Reste : l'écran titre est maintenant un peu plus sombre que sur la console (sa lueur de
référence 0xDE ne laisse plus rien passer chez le portage, alors que des pixels du jeu ont un alpha au-dessus de 0x80 :
le moteur ne garde pas l'alpha au-delà de 0x80), et les menus restent × 1,15 plus clairs (lueur de référence 0x28, ou
une autre cause). Pistes : garder l'alpha jusqu'à 0xFF dans l'image du moteur ; regarder la lueur 0x28 de près.

Les captures n'étaient pas tout à fait au même moment (les rochers de l'écran titre, l'eau du menu décalés, remarqué
à l'œil) : PCSX2 prend sa capture quelques images après l'appui sur son bouton, et sans `--lockstep` le portage nommait
la sienne d'après l'image du jeu au moment de l'afficher, pas forcément la sienne. Maintenant le portage capture chaque
image de 4 avant à 16 après le moment (en `--lockstep` : chaque capture porte le numéro de sa propre image), et le banc
garde celle qui ressemble le plus à la capture de PCSX2, en notant le retard trouvé. Les écarts de luminosité restants
(titre × 0,89, menus × 1,15) sont à remesurer ainsi avant toute nouvelle correction.

Premier essai du recalage (12/12) : sur 6 captures sur 7, l'image la plus proche du portage était au bord de la
fenêtre, 4 images avant le moment. L'image que PCSX2 enregistre est donc en retard sur son compteur d'images (il
affiche une image quelques images après que le jeu l'a comptée), et non en avance comme supposé. Fenêtre élargie à
30 images de part et d'autre ; le rapport signale une image choisie au bord de la fenêtre (comparaison non fiable).

Deuxième essai du recalage (12/12) : l'image la plus proche du portage était 20 à 30 images avant le moment, et au bord
de la fenêtre sur deux captures. Cause : le banc mélangeait deux compteurs dans le portage. La ligne `[sc3:scene]` donne
le compteur du jeu (`FrameNumber`), alors que le script de manette, les captures et les relevés de mémoire du portage
sont réglés sur les images terminées du moteur (`framesEnded`) ; les deux s'écartent (environ 25 images sur les
menus). La ligne donne maintenant aussi `ended <n>` (les images terminées du moteur), que le banc utilise
(`scene_log` à trois groupes). `docs/fork/tools/sc3_input_lag.py` lit la nouvelle ligne. Il faut recompiler.

Troisième essai (12/12) : la ligne `[sc3:scene]` montre que les deux compteurs du portage sont identiques (`frame 3206
… ended 3206`) : la piste des compteurs était fausse. La vraie cause : après chaque changement d'écran, le jeu charge
ses données en comptant ses images ; PCSX2 met le temps de la console, le portage presque rien. Au même nombre
d'images depuis le début d'un écran, le portage est donc plus avancé dans l'animation (de 20 à 30 images sur les menus).
Le banc mesure maintenant ce retard : le portage capture de 90 images avant à 30 après chaque moment, le banc trouve
l'image la plus proche de celle de PCSX2, décale cette capture et ce qui la suit sur le même écran (relevés de mémoire,
appuis) d'autant, et relance le portage ; une deuxième vérification confirme. La ligne `ended` reste (utile pour
d'autres jeux où les deux compteurs diffèrent).

Quatrième essai (12/12) : le recalage marche. Six captures sur sept tombent sur la même image (retard résiduel 0) ; les
écrans du démarrage sont presque identiques (film de l'éditeur 0,9 % de différence, « Produced by NAMCO » 2,3 %, logos
2,9 %, film d'intro 13 %), le titre 14 % (× 1,08), le livre Solo 7,6 % (× 1,05). Le menu des modes n'a pas été recalé :
l'image la plus proche était au bord de la fenêtre (90 images avant), le chargement du menu étant plus long dans PCSX2.
Une fenêtre dont l'image la plus proche est au bord est maintenant élargie de ce côté (× 3, jusqu'à 900 images avant
et 300 après) et le portage relancé ; parmi des images aussi proches les unes que les autres (écran fixe), celle la
plus près du moment est gardée (sans quoi le portage était déplacé d'une ou deux images à chaque tour).

Le titre « pas sur la même image » à l'œil (12/12) : c'était bien la même image, mais celle du portage est 3 pixels plus
haut (dans les pixels du jeu) que celle de PCSX2. Le banc ne tolérait qu'un pixel de décalage : tout le titre sortait
différent (14,4 %). Une fois l'image du portage replacée sur celle de PCSX2 : 1,7 %. Le banc cherche maintenant ce
décalage (jusqu'à 8 pixels de chaque côté) avant de comparer, et le note (« moved +0,-3 »). À regarder : pourquoi
l'image du portage est 3 pixels plus haut que sur la console (position verticale de l'affichage).

Cinquième essai (12/12) : les captures sont calées. Menu des modes 1,1 %, livre Solo 1,1 %, titre 2,8 % de différence ;
l'image du portage 3 pixels plus haut partout. Écart visible restant : dans le menu des modes, le libellé « Combat VS »
est gris foncé chez PCSX2 et blanc chez le portage (Magasin et Options blancs des deux côtés). À trancher : un effet du
jeu sur les libellés (clignotement, balayage) que le portage ne fait pas ou pas au même moment, ou un libellé que le
portage n'assombrit pas. Les captures de la fenêtre du portage s'appellent maintenant `nom__at<image>.png` (le « ~ »
était refusé par le pont vers la machine de test) : les images autour du moment pourront être regardées.

Sixième essai (12/12), deux constats :

- **Écran titre : il manque le halo brillant sur les éclats de pierre qui tournent** (remarqué à l'œil). Piste : c'est
  la lueur de référence 0xDE (FIX 0x88). Depuis la correction de la lueur, elle ne laisse plus rien passer chez le
  portage, car le moteur ne garde pas l'alpha de l'image au-delà de 0x80, alors que les éclats sont sans doute
  dessinés avec un alpha plus haut (c'est ce qui les fait briller sur la console). À corriger : garder l'alpha jusqu'à
  0xFF dans l'image du moteur (ou au moins pour ce test).
- **Menu des modes, le libellé « Solo » qui clignote** (jaune / blanc) : jaune chez PCSX2, blanc sur l'image retenue du
  portage, alors que les images voisines du portage (une ou deux images avant ou après) sont jaunes. Le calage tombe
  donc à une ou deux images près, ce qu'on ne peut pas faire mieux avec la capture de PCSX2 ; un élément qui clignote
  ou bouge vite en ressort différent. Piste : comparer chaque pixel à la plus proche des images du portage à deux
  images près.
- **« Combat VS » gris foncé chez PCSX2, blanc chez le portage, sur toutes les images du portage** autour du moment
  (de 4000 à 4179) : une vraie différence du portage, pas un décalage.

**Image exacte dans PCSX2 : ça marche (12/12, `exact_test.py`).** Les raccourcis de PCSX2 « TogglePause » et
« FrameAdvance », liés à une deuxième manette virtuelle (que le jeu ne voit pas), le tiennent sur une image : en pause,
PINE dit « paused » et le compteur ne bouge plus (3825 sur une seconde) ; chaque avance fait +1 exactement. Une capture
demandée en pause n'est écrite qu'à l'image suivante affichée : on la demande, puis on avance d'une image, et elle montre
cette image-là. Sept captures de suite (images 3826 à 3832) : le portage retrouve sept images consécutives (3469 à
3475), toutes avec le même décalage (−41 images sur cet écran, le chargement plus long chez PCSX2) et la même position
(3 pixels plus haut). La correspondance image par image est donc exacte.

À cette image exacte, deux vraies différences ressortent sur l'écran titre :
- **les éclats de pierre n'ont pas leur halo chez le portage** (chez PCSX2 ils brillent fort et éclaircissent le fond) :
  c'est la lueur de référence 0xDE, qui ne laisse plus rien passer chez le portage (le moteur ne garde pas l'alpha
  au-delà de 0x80) ;
- **« APPUYEZ SUR LA TOUCHE START » est affiché chez le portage et éteint chez PCSX2** à la même image : le clignotement
  n'est pas au même moment (à creuser : son compteur).

Suite : faire prendre au banc toutes ses captures et ses relevés de mémoire ainsi (pause, capture, une image), puis
laisser PCSX2 aller à pleine vitesse le reste du temps ; plus besoin de la recherche par fenêtre.

Intégré au banc (12/12) : `probe.py` tient maintenant PCSX2 sur l'image exacte pour chaque appui (le bouton enfoncé
exactement pendant ses images, image par image), chaque capture et chaque relevé de mémoire, et le laisse aller à pleine
vitesse entre les deux. `--live` garde l'ancienne façon. Le portage garde sa recherche de l'image la plus proche : elle
sert désormais à trouver l'écart dû aux chargements de chaque écran (un seul nombre par écran), plus à rattraper le
retard des captures de PCSX2.

Image exacte dans le banc, premiers passages (12/12) : en pause, une capture n'est écrite que si le bouton de capture a
été vu par PCSX2 avant l'avance d'une image (0,1 s ne suffisait pas, 0,5 s oui). À pleine vitesse entre les moments,
PCSX2 mettait environ 100 images à ralentir puis à se mettre en pause : les captures tombaient trop tard, l'écran titre
passait à sa démo (0x8) et le menu des modes n'était jamais atteint. Le banc reste donc à la vitesse de la console
pendant tout le parcours (`--fast-between` garde l'essai à pleine vitesse). À noter au passage : chez PCSX2, l'écran
titre lance sa démo vers +760 images ; le portage ne l'a pas fait au même moment (à vérifier quand un trajet ira
jusque-là).

Passage à la vitesse de la console avec l'image exacte (12/12) : le parcours va jusqu'au bout chez PCSX2 (titre, menu
des modes, livre Solo), mais trois défauts du banc restaient :
- le portage était déplacé de −2 images à chaque tour sans jamais converger (−12 au total sur six tours) : un écart de
  deux images ou moins n'est plus corrigé (la comparaison prend de toute façon l'image la plus proche) ;
- sur l'écran titre qui s'assombrit, des lignes sombres étaient prises pour des bandes noires d'un côté et pas de
  l'autre : les deux images étaient mises à l'échelle différemment (« moved +1,-8 », le haut de l'image du portage
  replié en bas). Les bandes ne sont plus coupées que si elles sont noires, et celles de la fenêtre 640×480 du
  portage à leur place connue (16 lignes en haut et en bas) ;
- la série « au repos » prend 27 captures exactes (environ 70 secondes par écran animé, qui ne se pose jamais) : à revoir.
« Combat VS » reste blanc chez le portage et gris chez PCSX2.

Test de capture (12/12) : `capture_test.py`, à lancer avant le banc et après tout changement du banc. Sans parcours ni
alignement automatique, sur les logos (scène 0x1d, un fondu sans hasard) : 10 captures exactes de frames consécutives
chez PCSX2, et chez le portage toutes les frames autour des mêmes moments. Chaque image PCSX2 doit trouver son image
du portage au même décalage pour toutes (verdict OK / FAILED / INCONCLUSIVE). Tant qu'il n'est pas OK, les
comparaisons du banc ne valent rien.
Au passage, la coupe forcée de 16 lignes sur la fenêtre 640×480 du portage est annulée : l'image du jeu la remplit en
entier, sans bandes, et cette coupe décalait l'échelle des deux images (menu Solo passé de 0,8 % à 12,9 % d'écart).
Constaté aussi : les éclats de pierre de l'écran titre ne sont pas aux mêmes places chez PCSX2 et chez le portage
(hasard possible, à vérifier).
Premier passage du test de capture (12/12) : échec, mais pas à cause de la capture. À 40 frames dans la scène des
logos (0x1d), PCSX2 fait encore disparaître le logo namco en fondu, alors que le portage n'affiche aucune nouvelle image
pendant 63 frames (481 à 543 : rien de présenté) puis passe aux logos Sofdec/ADX. Le fondu de sortie du logo namco
semble absent chez le portage : à vérifier dans le jeu. Le test se place maintenant à 120 frames, sur Sofdec/ADX.
Troisième passage (12/12) : là où les deux images sont pareilles, chaque frame PCSX2 tombe sur la frame du portage au
décalage 0 (806-807, 814-817, 822-827) : la capture paraît exacte. Les écarts viennent d'un vrai défaut du portage :
à partir de sa frame 551 (logos Sofdec/ADX), le fond de l'écran passe du noir à un gris foncé, alors qu'il reste noir
chez PCSX2 ; un fondu ne permet alors plus de reconnaître la bonne frame. Le test se fait maintenant sur le film de
l'éditeur (scène 0x1e), dont les images bougent, et accepte une image affichée deux frames de suite.

Capture à la frame près : VALIDÉE (12/12). Test de capture sur l'écran titre (intro passée avec START, 300 frames
dans le titre, 20 frames consécutives) : chaque frame PCSX2 (3824 à 3843) retrouve sa frame du portage (3467 à 3486),
toutes au même décalage −41, vérifié à l'œil image par image (les astéroïdes aux mêmes places). Les écarts visibles
sur ces images sont du rendu (halo des astéroïdes absent chez le portage, teinte du fond), pas un décalage de frame.
Point de référence : jusqu'à cet endroit du jeu, la synchronisation est bonne ; une désynchronisation plus loin se
cherchera à partir de là.
Déterminisme constaté : deux passages PCSX2 donnent la même image au bit près à la même frame (4042), le portage refait
les mêmes frames de scène à chaque passage, et la logique du jeu (les astéroïdes du titre) avance pareil des deux côtés
depuis l'arrivée de l'écran titre. Le décalage de −41 vient du chargement avant l'image (plus rapide chez le portage).
Conséquence dans le banc : le décalage trouvé est appliqué une seule fois (plus de boucle de recalage), et les petits
écarts (1 ou 2 frames) sont corrigés comme les autres.

Tests sans fenêtre (12/12) : option `--hidden` du portage (fenêtre jamais affichée, les captures lisent directement
l'image du moteur), et option `--hidden` du banc (`bench.py`, `probe.py`, `port.py`, `capture_test.py`) : PCSX2 lancé
dans un compositeur Wayland sans écran (weston en mode headless, `headless.py`), qui marche que le bureau soit en X11
ou en Wayland. Rien n'apparaît sur le bureau et rien ne prend le focus. À valider par le test de capture en mode caché
(les frames doivent rester exactes) avant d'en faire le mode par défaut. Paquet nécessaire : weston.
Mode caché validé (12/12) : le test de capture en mode caché donne les mêmes frames qu'en mode visible (PCSX2 3824 à
3843 = portage 3467 à 3486, −41), vérifié à l'œil ; les captures du portage sont identiques au bit près dans les deux
modes. Le banc tourne désormais sans fenêtre par défaut (`--visible` pour les montrer).
Banc corrigé (12/12) : le banc choisissait encore ses frames avec son ancienne comparaison (départage vers la frame
demandée), pas celle du test de capture validé : sur l'écran titre il prenait 3697 au lieu d'environ 3688. Les deux
utilisent désormais la même fonction (`shots.py`, image grise, image entière, un seul recalage, l'image la plus
proche, rien d'autre) ; sur les images du test validé elle redonne bien 3824→3467, 3834→3477, 3843→3486.

Idée pour plus tard (12/12) : le banc dans Docker. Décidé : les versions sont fixées (PCSX2, GE-Proton, umu, weston,
Python), la même chez tout le monde : ce point est réglé, inutile d'en reparler. Dans le conteneur : PCSX2 (l'AppImage
extraite, la FUSE n'existant pas dans Docker), piloté par PINE comme aujourd'hui ; le portage lancé directement par umu
et GE-Proton (sans Lutris ni Flatpak, qui ne servent sur le host qu'à retrouver ce runner) ; weston sans écran ; la carte
graphique et /dev/uinput donnés au conteneur ; la VM de compilation (WinBoat, déjà sous Docker) dans le même
compose.yml. Après la migration, le test de capture doit redonner les mêmes frames (3824→3467) et les mêmes images.

Recherche d'une horloge commune dans la mémoire du jeu (12/12) : abandonnée. Sur les frames appariées par l'image
(validées à l'œil), aucune variable propre du jeu ne compte le temps de la même façon des deux côtés ; seules des
variables qui tournent en boucle (toutes les 5 ou 10 frames) concordent. Le compteur « temps sur l'écran titre »
(0x473dbc) vaut 302 chez PCSX2 à la frame 3824, et environ 255 chez le portage sur la frame à l'image identique :
l'image et la logique du jeu ne sont pas au même point au même moment (environ 47 frames d'écart), à garder en tête
pour la comparaison de la mémoire. Le portage n'est pas modifié pour le banc.
Méthode retenue pour le banc : chaque capture de PCSX2 est une rafale de 10 frames consécutives exactes (au lieu d'une
seule image, et au lieu de la série « au repos » de 6 images), et la frame du portage est choisie pour toute la rafale à
la fois (`shots.burst_choice`, la même fonction pour le banc et le test de capture). Une capture « still » laisse
120 frames à l'image pour se poser, puis prend sa rafale. Ne dépend d'aucune adresse ni d'aucun écran propre au jeu.

Important, à faire (12/12) : départager les différences douteuses. Le banc compare le portage à PCSX2, mais le rendu
matériel de PCSX2 (carte graphique) a lui-même des défauts. Quand une différence est trouvée, il faut pouvoir refaire
la capture PCSX2 avec son rendu logiciel, le plus fidèle à la console (sans être exact à 100 %) : si la différence
disparaît, c'est PCSX2 qui se trompait ; si elle reste, c'est le portage. Idée retenue, à la demande pendant la revue
des bugs et sans relancer tout le parcours : à chaque capture, PCSX2 enregistre aussi un « GS dump » d'une frame (les
ordres de dessin de cette frame, que PCSX2 sait rejouer seul) ; pendant la revue, une commande rejoue ce dump avec le
rendu logiciel et donne l'image en quelques secondes. Le raccourci de PCSX2 qui fait ce dump est à vérifier.
Décidé : l'enregistrement du GS dump à chaque capture est fait par défaut (il ne coûte presque rien) ; le rejeu en rendu
logiciel reste un choix proposé dans le rapport, à côté de chaque différence, jamais imposé.
Le rejeu se déclenche depuis la page HTML du rapport : `bench.py --review` lance un mini-serveur local (127.0.0.1
seulement, rien d'ouvert vers l'extérieur) et ouvre le rapport ; un bouton « Rejouer en rendu logiciel » à côté de
chaque différence lance le rejeu du GS dump, et l'image s'affiche dans la page.
Premier passage du banc avec les rafales (12/12) : l'écran titre retombe sur le décalage validé (−41). Mais j'avais
remplacé l'attente « au repos » des captures « still » par 120 frames fixes : chez PCSX2, le menu des modes était encore
en chargement (écran noir), l'appui sur CROSS est tombé pendant ce chargement et a été perdu, et PCSX2 n'est jamais
arrivé sur Solo (le portage, qui charge plus vite, si). L'attente « au repos » est remise avant chaque rafale.
Validé à l'œil (12/12) : sur l'écran titre, le banc avec les rafales tombe sur la bonne frame (les astéroïdes aux
mêmes places). Remarque importante : sur cette même frame, « APPUYEZ SUR LA TOUCHE START » est affiché chez le portage
et pas chez PCSX2. Le clignotement suit la logique du jeu (son compteur d'images), les astéroïdes suivent son horloge :
c'est le même écart d'environ 47 frames entre l'image et la logique, trouvé dans la mémoire. Ce n'est pas une erreur
du banc mais un vrai décalage du portage, à étudier (avec le halo manquant). Les éléments qui clignotent seront
signalés comme tels dans le rapport.

Validé à l'œil (12/12) : à 522 frames dans l'écran titre (là où le banc s'était trompé), la frame du portage donnée
par le calcul (3687 pour PCSX2 4044) est la bonne. Dans un même écran le décalage ne bouge pas : −41 de 300 à 520
frames dans le titre, par le temps (les vblanks, option moteur PS2X_VBLANK_LOG, lecture seule) comme par les frames.
L'erreur venait de la comparaison d'images à un moment où l'écran bouge peu.
Méthode retenue : un décalage par écran, mesuré sur la rafale de cet écran qui bouge le plus (chez PCSX2, l'attente
« au repos » prend désormais une rafale de 5 frames tous les 100 frames), et appliqué à toutes les actions de l'écran
(captures, mémoire, appuis). La capture comparée est celle de ce moment, plus jamais remplacée par « l'image la plus
proche ».

À faire, banc clé en main pour n'importe quel jeu (12/12) : plus aucun réglage propre au jeu, le développeur ne donne
que son ISO et ses parcours.
- Le compteur de frames du jeu trouvé automatiquement : PCSX2 avancé d'une frame à la fois, la variable qui augmente
  d'une unité à chaque fois (aujourd'hui l'adresse est écrite à la main dans games/sc3_pal.toml).
- Le découpage en écrans trouvé automatiquement sur l'image (fondus, coupures nettes), au lieu de la variable de scène
  propre à SC3 (aujourd'hui écrite à la main aussi). Il sert à mesurer un décalage par écran.
Aussi à faire après la validation de la méthode :
- Une barre de progression avec le temps restant (durées des étapes gardées d'un passage à l'autre).
- Resserrer les filets : garder le décalage de chaque écran d'un passage à l'autre tant que le jeu et le parcours ne
  changent pas, le portage lancé une seule fois sans fenêtres autour des moments, plus de rafales de mesure chez
  PCSX2 quand le cache est valable, PCSX2 et le portage lancés en même temps.

Constat validé à l'œil (12/12) : sur l'ouverture du livre Solo, la frame est bonne pour le livre (la logique du jeu,
comptée depuis l'appui sur CROSS) mais l'eau du fond suit un autre déroulé (le temps, les vblanks). Même chose à
l'envers sur l'écran titre (astéroïdes : temps ; « APPUYEZ SUR LA TOUCHE START » : logique). Dans le portage, la
logique et le temps ne gardent pas le rapport qu'ils ont sur la console : aucune frame du portage ne colle partout avec
PCSX2. C'est un vrai défaut de rythme du portage, à étudier (et peut-être la cause du halo et du fond gris ? non, ceux-là
sont du rendu).
Décidé : le banc se cale sur la logique du jeu, chaque action au même nombre de frames depuis le début de son écran que
chez PCSX2, sans aucune recherche dans les images (c'était déjà le principe du banc au départ ; ses différences
visibles étaient ce défaut de rythme, pas de mauvaises frames). Plus besoin de fenêtres ni de rafales : le portage
tourne une fois. L'ancienne recherche par les images reste disponible (BENCH_LINE_UP_BY_PICTURES=1).
À faire : signaler dans le rapport les fonds et animations qui suivent le temps comme « rythme différent ».
Prochaine vérification : en jeu, dans un combat.

Parcours en jeu enregistré en jouant (12/12) : `python3 port.py --record <nom>` lance le portage avec les réglages du
banc (comme chez PCSX2 : même carte, 4:3, sans démarrage moderne), fenêtre visible, au rythme de la console, son actif ;
on joue à la manette puis on ferme le jeu. Les boutons du joueur 1 sont écrits frame par frame (l'enregistreur du
portage, SC3_PAD_RECORD, même format que Record.bat et --pad-script) dans games/sc3_pal/records/<nom>/ avec les écrans
du passage. Réutilisable. À faire ensuite : le rejouer dans le portage (deux fois : déterminisme) et dans PCSX2 à la
frame exacte, recalé écran par écran, puis comparer les captures.

Décidé (12/12) : synchroniser le hasard entre le portage et PCSX2 plutôt que d'éviter les modes à hasard. Au début de
chaque écran, le banc recopie dans PCSX2 (écriture mémoire par PINE) l'état du générateur de hasard du jeu tel que le
portage l'a au même moment : les deux tirent alors la même chose (adversaire de la partie rapide, etc.), et tous les
modes deviennent comparables. Le portage n'est pas touché. L'adresse du générateur est à trouver une fois par jeu,
automatiquement (une variable du jeu qui change de façon désordonnée à chaque frame). À faire si le rejeu de
« partie1 » (partie rapide) montre un autre adversaire chez PCSX2.

Rejeu de « partie1 » (12/12) : le portage rejoue la partie deux fois à l'identique (mêmes écrans, 16 images sur 16
identiques au bit près) : déterminisme confirmé. Chez PCSX2, les appuis des menus sont tombés pendant ses chargements
(plus longs que ceux du portage) et ont été perdus : PCSX2 est resté sur le menu des modes. Correction : un appui fait
sur un écran immobile (qui attend le joueur), et le premier appui de chaque écran, attendent chez PCSX2 que son image
soit celle du portage à cet appui ; les appuis suivants (un combat) gardent leur écart, frame pour frame.

Deuxième rejeu de « partie1 » (12/12) : PCSX2 a décroché après l'écran titre. L'attente sur les images a jugé PCSX2
prêt trop tôt, ou attendu une image que seul l'appui fait apparaître ; puis chaque appui suivant a attendu deux
minutes pour rien (1 h 15 de rejeu, inutilisable après le titre). Correction : chaque appui se cale d'abord sur
l'écran (même nombre de frames depuis son début que dans le portage, lu par PINE). Seuls les appuis sur un écran
immobile attendent en plus l'image du portage juste avant l'appui (jamais plus tôt que le calage sur l'écran, au plus
20 secondes, abandon si l'écran change). Un écran que le portage atteint par un appui et qui ne vient pas chez PCSX2
reçoit l'appui à nouveau (jusqu'à 5 fois). Un écran qui ne vient jamais arrête le rejeu tout de suite (« STOPPED » dans
replay.txt), avec les planches des captures déjà prises. PCSX2 tourne à pleine vitesse entre les appuis.

Troisième rejeu (12/12) : PCSX2 suit jusqu'au menu des modes puis s'arrête proprement (« STOPPED », 2 minutes) : ses
appuis pour entrer dans Solo partent pendant son chargement du livre (plus long que celui du portage) et sont perdus.
Correction : un appui attend l'image du portage quand celle-ci est surtout faite de parties fixes (un menu : 60 à 90 %
de l'image ; un combat : 10 à 25 %, il n'attend jamais). La comparaison ne porte que sur ces parties fixes et
éclairées (le livre, les textes), pas sur le fond animé (l'eau suit le temps et diffère chez PCSX2) ni sur le noir
(un chargement noir ressemblerait sinon à tout). Mesuré sur des images réelles : même menu ≈ 10, autre menu ou
chargement 34 et plus ; seuil 20.

Quatrième rejeu (12/12) : PCSX2 va jusqu'au combat. Les menus (choix du mode, livre Solo, Combats d'arènes)
correspondent. Mais à l'écran de choix du personnage, PCSX2 chargeait encore (portraits absents) quand les appuis
droite ont été envoyés : le curseur n'a pas bougé (Zasalamel au lieu de Siegfried). L'adversaire diffère aussi
(Ivy au lieu de Sophitia) : c'est le hasard, voir la synchronisation prévue. Correction : chez PCSX2, le disque est
lu sans délai (« fastCDVD », réglage de PCSX2 seulement pour le rejeu, la logique du jeu n'est pas touchée), comme le
portage lit ses fichiers ; ses chargements se rapprochent de ceux du portage. Seuil d'attente des menus : 26.

Synchronisation portage ↔ PCSX2 (12/12, décidé). Le portage reste déterministe (ses rejeux identiques au bit près) ;
ce qui casse l'accord avec PCSX2, ce sont les chargements de durées différentes et le hasard. Principe : se caler sur
l'état du jeu, plus sur les seuls numéros de frame.
- Fait : `discover.py <enregistrement>` trouve une fois par jeu l'état du générateur de hasard. Le portage rejoue
  l'enregistrement et écrit la mémoire du jeu (mêmes adresses que chez PCSX2) sur 8 frames de suite dans ses deux plus
  longs écrans ; on cherche un mot qui change à chaque frame et dont chaque valeur suit la précédente par un pas de
  générateur connu (congruentiels usuels 32 et 64 bits, xorshift32), appliqué une ou plusieurs fois par frame. Résultat
  dans games/<jeu>/state.txt.
- Fait : `replay.py` lit cet état dans le portage juste avant chaque appui de menu (le premier de chaque écran, ceux
  qui attendent l'image) et l'écrit chez PCSX2 (PINE) au même appui : mêmes tirages (adversaire, arène). Pas pendant
  un combat : une différence y reste visible (c'est ce qu'on cherche).
- Fait (moteur, pour le banc seulement, inactif sans ses variables) : patches/bozoengine-watch-poke.patch.
  PS2X_WATCH (des mots de la mémoire du jeu dans le journal à chaque frame, lecture seule) et PS2X_POKE (une valeur
  écrite à une frame donnée). Options `port.py --watch` / `--poke`.
- À faire : dans l'autre sens (phase alpha d'un portage). On joue dans PCSX2 avec sa manette ; le banc relaie les
  appuis à la manette virtuelle et note à chaque frame (PINE) l'écran, les boutons et l'état du hasard. Puis le
  portage rejoue : chaque appui au même nombre de frames depuis le début de son écran, et l'état du hasard de PCSX2
  donné au portage par PS2X_POKE.
- À faire : trouver aussi automatiquement le curseur des menus (un mot qui change exactement aux appuis de direction)
  et attendre, avant un appui, que PCSX2 ait le même curseur que le portage.

Hasard de SC3 trouvé (12/12). `discover.py` n'a reconnu aucun générateur simple ; son relevé montrait un bloc de
650 mots tirés au hasard à chaque frame (0x5f9a98-0x5fa4c0). Le code du jeu (SCES_533.12) a une bibliothèque de
hasard (0x153138-0x154300) qui tire de trois sources : rand() de la bibliothèque C (newlib, état de 64 bits à
*0x579de0 + 0xa8), un Mersenne Twister (MT19937, 624 mots à 0x5f9a98, index à 0x4b5c10) et un TT800 (25 mots à
0x5fa460, index à 0x5fa4c4), ses autres variables à 0x4b5c10-0x4b5c57. Tout est décrit dans
games/sc3_pal/state.txt (adresses directes ou « *pointeur+décalage ») et recopié chez PCSX2 par `replay.py` avant
chaque appui de menu (seuls les mots différents sont écrits). À faire pour d'autres jeux : apprendre à
`discover.py` à reconnaître un Mersenne Twister ou un TT800 (bloc de 624 ou 25 mots), sans lire le code.

Cinquième rejeu (12/12) : avec la lecture du disque sans délai, PCSX2 arrive au choix du personnage chargé, et le
hasard est recopié à chaque appui de menu (16 fois). Mais l'écran de choix du personnage reste plus lent chez PCSX2
(environ 240 frames) : un appui droite est tombé avant qu'il soit prêt, curseur sur Mitsurugi au lieu de Siegfried,
d'où un autre combat (Mitsurugi contre Rock). Correction : le curseur des menus est trouvé tout seul. Dans la mémoire du
portage, juste avant et 4 frames après chaque direction, ce sont les mots qui changent à chaque direction de l'écran
et ne bougent pas entre deux (écrans de 12 directions au plus : un menu, pas un combat). Au rejeu, avant chaque
direction, PCSX2 tourne jusqu'à ce que son curseur soit là où était celui du portage (menu chargé et prêt). Après,
si son curseur n'a pas bougé, la direction est refaite jusqu'à ce qu'il bouge (60 fois au plus). Les appuis suivants
de l'écran gardent leur écart avec ce moment.

Sixième rejeu (12/12) : aucun curseur trouvé (écran des modes : 4064 mots, choix du personnage : 267 092), car
l'écran charge et anime beaucoup de choses entre deux directions. Examiné à la main dans la mémoire gardée : avec en
plus « petite valeur, même pas à chaque direction du même bouton », il reste 6 mots sur l'écran des modes et 4 sur le
choix du personnage, dont deux communs (0x5bc468, 0x614e70) qui comptent les déplacements des menus (10→13, 16→20).
Comme ce sont des compteurs, PCSX2 peut en avoir d'autres valeurs : on ne compare que le pas. Au rejeu, on relève ces
mots au moment de la direction, puis juste avant l'appui suivant : si la plupart n'ont pas avancé du pas du portage,
la direction n'a pas été prise (écran encore en chargement) et elle est refaite jusqu'à l'être. L'attente « curseur à
la même valeur que le portage » est retirée (les compteurs peuvent partir d'ailleurs). À vérifier aussi plus tard pour
nous : Greed (modèle Namco d'origine, selon Zephix) et Abelia, cheveux qui traversent, probablement un défaut du
portage.

Septième rejeu (12/12) : curseurs trouvés (écran des modes : 6 mots, choix du personnage : 4). Mais les trois
directions de l'écran des modes ont été jugées « pas prises », refaites, donc prises deux fois : le menu est allé trop
loin et PCSX2 est parti sur un autre écran (0x27), arrêt propre. Certains de ces mots n'existent que dans le portage
(ex. pile, 0x1ff…). Correction : une direction est prise dès qu'un seul de ses mots a avancé du pas du portage, et elle
n'est refaite que si aucun mot n'a bougé du tout.

Huitième rejeu (13/12) : plus de double appui, le combat est atteint. Mais au choix du personnage, la première
direction est tombée pendant que le menu se mettait en place (ses mots bougeaient « autrement » que dans le portage) :
toujours Mitsurugi au lieu de Siegfried, donc un autre combat (Mitsurugi contre Yun-seong). Correction : avant la
première direction de chaque menu, PCSX2 tourne jusqu'à ce que les mots du menu restent immobiles 15 frames (menu en
place), puis la direction part ; les appuis suivants gardent leur écart avec ce moment.

Neuvième rejeu (13/12) : même personnage (Siegfried) et même adversaire (Sophitia, hasard recopié), même arène. Le
menu attendu « en place » avant sa première direction a suffi. Reste : les attentes sur l'image se terminaient souvent
au bout de 20 s sans correspondance ; au choix du personnage, le compte à rebours du jeu a alors expiré et choisi tout
seul, et en combat les appuis sont partis 1300 frames trop tard. Cause trouvée : le décalage de l'image (quelques
pixels) n'était calculé que sur la première capture, souvent encore noire (chargement) ; faux, il éloignait toutes les
captures suivantes de celle du portage. Correction : décalage cherché sur chaque capture ; le journal donne aussi la
plus petite différence vue et le nombre de captures quand une attente échoue.

Décidé pour le banc (13/12) :
- Il reste pour l'instant dans tools/bench (branche tools/bench du fork de BozoEngine). Une fois stable, il deviendra
  un dépôt à part (par exemple RogerBytes/bozo-bench), avec un dossier par jeu : ce n'est pas du code de l'engine, il
  pilote PCSX2 et le portage de l'extérieur, a son propre setup (Linux, Lutris, AppImage de PCSX2, WinBoat) et des
  réglages propres à chaque jeu. Un lien pourra être proposé aux mainteneurs.
- Le manuel (README du banc, chapitre de la doc du fork) s'écrit à la fin, quand l'outil sera stable, à partir de ces
  notes. D'ici là, chaque étape, découverte et décision est notée ici au fur et à mesure, assez complètement pour
  reprendre le travail sans rien d'autre que cette doc.
- Ordre de travail : 1) caler le combat du rejeu de « partie1 » ; 2) accélérer le rejeu (PCSX2 à vitesse normale le plus
  possible, image par image seulement aux captures) ; 3) une longue partie, 20-30 min puis 2 h ; 4) le sens PCSX2 →
  portage, surtout utile pour un portage débutant (on joue sur PCSX2, le banc montre où le portage diverge). Ce sens
  réutilise la synchronisation par écrans, les curseurs et les attentes, plus PS2X_POKE pour donner le hasard au portage.
- Le but visé : un enregistrement de plusieurs heures rejoué à l'identique. Un combat qui diverge alors que tout est
  synchronisé (mêmes appuis, même hasard au départ) est un vrai bug du portage, à montrer, pas à masquer ; le banc se
  recale ensuite aux écrans suivants (écran, hasard, curseurs).

Dixième rejeu (13/12) : Siegfried de nouveau, mais adversaire et arène différents (Xianghua) : le hasard n'était bon au
neuvième rejeu que par chance. Le journal montre que PCSX2 change d'écran (vers le combat) 164 frames après la
confirmation du personnage, le portage 162 : les deux sont calés. Mais les deux appuis suivants (avant le combat)
attendaient l'image du portage et ne l'ont jamais trouvée, l'écran a changé pendant l'attente, ils sont partis trop tard
et le hasard recopié avec eux aussi ; l'adversaire est tiré entre-temps. Au combat, l'attente de l'écran VS a vu une
différence de 17 (sous le seuil) mais jamais « immobile » : l'écran VS bouge un peu. Corrections : 1) avant d'attendre,
PCSX2 est posé sur la frame de l'appui comptée depuis l'écran et son image y est regardée : si elle est déjà celle du
portage, l'appui part tout de suite (plus de retard inutile) ; 2) une image est acceptée quand elle est proche et ne se
rapproche plus (une petite remontée est permise), au lieu d'exiger qu'elle reste immobile.

Règle du banc (13/12), à ne pas confondre :
1. Images pour se synchroniser (savoir quand appuyer chez PCSX2 : écran chargé, même écran que le portage). Une
   tolérance est nécessaire : les deux images ne sont jamais identiques (défauts de rendu du portage comme le halo,
   animations qui suivent le temps et pas la logique : le défaut de rythme). Critère actuel : parties fixes et éclairées
   de l'image seulement, décalage de quelques pixels cherché sur chaque capture, différence sous 26 (même menu 10 à 22,
   autre menu ou chargement 34 et plus) et qui ne se rapproche plus (une petite remontée permise). Le risque (appuyer
   pendant un fondu) est rattrapé par les contrôles d'écran et de curseur, qui refont un appui raté.
2. Images pour comparer (le résultat du banc, la recherche de bugs) : aucune tolérance. Les planches montrent la frame
   exacte de chaque côté, toute différence est un défaut à montrer.
Phase prévue à la fin (amélioration du banc, après le gros œuvre) : rendre la synchronisation moins dépendante des
images (l'état du jeu : écrans, curseurs, hasard), resserrer les seuils, rapport automatique des différences (rendu,
« rythme différent » pour ce qui suit le temps), vitesse du rejeu, longues parties, sens PCSX2 → portage, généricité
(trouver seul le compteur de frames, les écrans, le hasard de type Mersenne Twister ou TT800), puis le manuel et le
dépôt à part.

Onzième rejeu (13/12) : le calage est bon partout. Au choix du personnage, chaque appui tombe à 25-29 frames près du
portage, et le combat commence au même moment (écran VS à +45 chez PCSX2, +44 dans le portage). Mais l'adversaire
change encore (Kilik ; Sophitia dans le portage), arène différente. PCSX2 met 72 frames entre le dernier appui et
l'écran du combat, le portage 36 (un chargement plus long) : l'adversaire est tiré pendant ou à la fin de ce chargement,
le hasard donné au dernier appui a eu 36 frames de plus pour avancer chez PCSX2. Correction : pour chaque écran qui
arrive peu après un appui (120 frames au plus), le portage écrit sa mémoire à la première frame de l'écran ; chez
PCSX2, depuis l'écran d'avant, le jeu est avancé image par image (600 au plus) jusqu'à la première frame de cet écran,
et l'état du hasard du portage y est écrit.

Douzième rejeu (13/12) : calage toujours bon (combat à +45/+44), hasard donné aussi à la première frame de chaque
écran qui suit un appui (0x1e, 0x7, 0xb, 0x8), mais l'adversaire diffère encore (Xianghua ; Sophitia dans le portage).
Donc le tirage ne se joue pas seulement sur l'état du générateur à ces moments-là. Lu dans le code : le hasard est semé
une seule fois au démarrage (0x12d5dc-0x12d604) à partir de compteurs matériels (compteurs de performance du
processeur et minuterie 3, 0x10001800), différents entre le portage et PCSX2 ; la bibliothèque de hasard a aussi une
fonction appelée une fois par frame de jeu (0x153ef0, elle compare 0x4b5c28 au compteur 0x473e10). Pistes : 1) le
tirage (adversaire, arène) se fait à un moment où PCSX2 n'est pas calé (pendant un chargement plus long chez lui) ;
2) il dépend d'une donnée calculée plus tôt (ordre des adversaires du mode préparé à l'entrée du mode). Prochaine
étape : trouver le mot mémoire de l'adversaire choisi en comparant la mémoire du portage et celle de PCSX2 (lue par
PINE) au début du combat, puis, dans le portage seul, à quelle frame ce mot est écrit : on saura quand le tirage a lieu.
Outil de diagnostic ajouté (13/12) : `replay.py NAME --state-dumps` garde la mémoire entière du jeu des deux côtés à la
première frame de chaque écran qui suit un appui (portage : ram/ram_<frame>.bin du 2e passage ; PCSX2 :
ram/pcsx2_<frame du portage>.bin, lue par PINE avant que le hasard ne soit donné). Comparer les deux au début du combat
montre où est rangé l'adversaire tiré ; la mémoire du portage à d'autres frames dira quand il est écrit.

Tirage de l'adversaire trouvé (13/12). Mémoire entière comparée au début du combat (portage / PCSX2, `--state-dumps`)
et mémoire du portage seul à 13 moments entre le choix du personnage et le combat (`port.py --ram`) : les personnages
des deux joueurs sont à 0x474b20 (J1) et 0x474b24 (J2, choisi par l'ordinateur en Combats d'arènes). Le portage y écrit
le choix final entre ses frames 1650 et 1660, avant l'écran du combat (1672) ; PCSX2 l'écrit après le début de son
écran de combat (à ce moment il a encore les anciennes valeurs) : son chargement est plus long, et le tirage se fait à
la fin du chargement. Le hasard n'était donc jamais le même au moment du tirage. Correction : games/sc3_pal/state.txt
déclare ces mots (« draw 0x474b20 8 ») ; le banc fait écrire au portage sa mémoire sur chaque frame autour de chaque
écran qui suit un appui, repère la frame où ces mots changent et garde l'état du hasard juste avant ; chez PCSX2, à
partir du début de l'écran, il avance image par image en réécrivant cet état avant chaque image, jusqu'à ce que
PCSX2 tire à son tour, et note si le tirage est le même. À rendre automatique plus tard (trouver seul les mots tirés).
Au passage : le jeu sème son hasard une seule fois au démarrage, avec un nombre de 0 à 4095 tiré de compteurs de la
machine (compteurs de performance du processeur + minuterie 3, 0x12d5dc-0x12d604) ; tout le hasard en découle.

Treizième rejeu (13/12) : MÊME ADVERSAIRE ET MÊME ARÈNE. Siegfried contre Sophitia des deux côtés. Le journal donne
chaque tirage du portage (écran titre frame 723, menu des modes 794, choix du personnage 1270, combat 1653) et chez
PCSX2 « the same draw » à chaque fois (le titre : 38 frames après le début de son écran ; le combat : 166 frames
après). Reste : l'écran de combat était calé sur son début chez PCSX2, alors que PCSX2 tire 166 frames plus tard que
le portage par rapport à ce début : ses images du combat sont en avance d'un écran (l'intro de l'arène au lieu du VS).
Correction : après un tirage, l'écran se cale sur le tirage (même écart en frames depuis le tirage des deux côtés).

Quatorzième rejeu (13/12) : le calage du combat sur le tirage marche (écran VS au même moment, « COMBAT 2 COMBATTRE!! »
à la même frame des deux côtés), mais l'adversaire redevient Xianghua : Harry avait raison de se méfier, le Sophitia du
13e rejeu pouvait être de la chance. Cette fois PCSX2 avait tiré AVANT le début de son écran de combat (au 13e, 166
frames après) : ses chargements varient d'un run à l'autre. Et ses mots tirés n'étaient même pas ceux du portage avant
le tirage : en Combats d'arènes, le curseur de l'ordinateur se promène au hasard sur les personnages pendant tout le
choix, et son choix part de là où il est ; ce curseur avait suivi un autre chemin chez PCSX2. Corrections : 1) les mots
tirés (0x474b20, 8 octets) sont recopiés avec le hasard à chaque appui synchronisé (les curseurs repartent du même
endroit), mais jamais au début de l'écran du tirage (un mauvais tirage doit rester visible) ; 2) le hasard est tenu à
la valeur du portage dès le dernier moment avant son tirage (le relâché du dernier appui), image par image, jusqu'au
tirage de PCSX2, avant ou après le changement d'écran.

Quinzième rejeu (13/12) : les trois premiers tirages (titre, menu des modes, choix du personnage) sont les mêmes que
dans le portage, hasard tenu. Le tirage de l'adversaire diffère encore (PCSX2 : 0x0f pour J2, le portage 0x14), alors
que le hasard et les mots tirés étaient ceux du portage juste avant : ce tirage dépend donc d'autre chose que de ce qu'on
recopie (piste : la fonction de hasard appelée une fois par frame, 0x153ef0, compare 0x4b5c28 au compteur de frames du
jeu 0x473e10, qui n'a pas la même valeur des deux côtés ; ou l'état de la sélection de l'ordinateur). À chercher.
En attendant : quand le tirage de PCSX2 diffère, le banc le note (« ANOTHER draw … to look into », et un total
« DRAWS: n the same, m different » dans replay.txt) puis écrit le tirage du portage par-dessus, pour que la suite (le
combat) se compare avec les mêmes personnages. Le tirage différent reste signalé, il n'est pas caché.

Seizième rejeu (13/12) : « DRAWS: 3 the same, 1 different ». Mais écrire le tirage du portage par-dessus chez PCSX2
n'a rien changé (toujours Xianghua) : 0x474b20/0x474b24 ne sont PAS les personnages chargés pour le combat (sans doute
un affichage ou un curseur de la sélection ; chez PCSX2 ils ont même bougé puis sont revenus). Les trois tirages « the
same » restent à revoir avec ce doute. Prochain diagnostic : `--state-dumps` garde aussi la mémoire des deux côtés juste
avant chaque appui synchronisé (portage ram_<appui - 1>.bin, PCSX2 pcsx2_press_<appui>.bin) ; au premier appui du
combat (1716), les personnages sont chargés : chercher les mots égaux au portage quand PCSX2 joue Sophitia et
différents quand il joue Xianghua, puis retrouver dans le portage quand ils sont écrits.

Dix-septième rejeu (13/12, diagnostic `--state-dumps`) : mémoire des deux côtés à chaque appui synchronisé (dossiers
runs/sc3_pal/20261213-024802-replay-partie1-2/ram et 20261213-024920-pcsx2-replay-partie1/ram, gardés pour la suite).
Au premier appui du combat (1716), PCSX2 charge encore (beaucoup de zéros chez lui) : comparer plutôt à 1817. Pistes
relevées (octets égaux des deux côtés à 1636, différents à 1817, écrits dans le portage entre 1650 et 1660, c.-à-d. au
tirage) : 0x475441 (portage 20, comme le J2 tiré à 0x474b24 ; PCSX2 0), 0x4753e6/0x4753ea/0x4753f6 (39, 17, 39),
0x475471 (45), 0x475482/0x475486 (46), 0x4b7812/0x4b7819 (34, 32). La zone 0x475400-0x475500 ressemble à la
préparation du combat (personnages, arène) : à étudier en premier. Méthode suivante : comparer deux runs PCSX2 qui ont
tiré deux adversaires différents (Sophitia au 13e rejeu, Xianghua aux autres), ou suivre dans le code du jeu qui écrit
0x475441.

Tirage de l'adversaire, suite (13/12) :
- La zone 0x474ad0-0x4763f0 (0x1920 octets, remise à zéro par 0x147e90, pointée par 0x4763f0/0x4763f4) est une
  réserve de mémoire allouée à la volée : 0x475441 et ses voisines n'y sont pas des variables fixes (aucun code ne
  les adresse directement). Piste abandonnée.
- Les identifiants des personnages suivent la table des noms du jeu (0x494058 : Mitsurugi 0, Seong Mi-na 1, Taki 2,
  Maxi 3, Voldo 4, Sophitia 5, Siegfried 6, Rock 7, Ivy 8, Kilik 9, Xianghua 10, Lizardman 11...). Partie1 : Siegfried
  contre Sophitia (portage) ou Xianghua (PCSX2), mode « Combats d'arènes ».
- Aucun octet de 0x46c900-0x660000 ne vaut 5 dans le portage et 10 dans PCSX2 : l'adversaire n'y est pas rangé sous
  cette forme. Le bloc 0x61f000-0x623400 qui diffère est une banque de sons (en-têtes « PHDp ») : une conséquence de
  l'adversaire chargé, pas la cause.
- Comparer les mémoires ne suffit pas : le portage journalise désormais chaque appel des fonctions de hasard du jeu
  (`PS2X_RANDOM_LOG`, `port.py --random-log`, lecture seule, rien sans la variable ; `bozo/port/sc3_loads.cpp`,
  `installRandomLog`) : « [bench] random <fonction> from <appelant> a0 <argument> -> <résultat> » pour 0x153138
  (l'enveloppe de rand), 0x4329f8 (rand), 0x153150 (Mersenne Twister), 0x153a60 (TT800), entre les lignes
  « [bench] frame N » de `--vblank-log`. But : l'appelant qui tire l'adversaire (argument = nombre de personnages),
  la frame du tirage, puis où le résultat est rangé (lu dans le code à cet appelant).
- Première compilation (13/12) refusée par `scripts/sc3_overrides_list.py` : un `registerFunction` doit nommer une
  adresse de `sc3_addresses.txt` (`addr::`) ou une adresse écrite en clair (`--literals`), pas une case de tableau.
  Les quatre adresses sont donc écrites en clair. Le message « la rustine ne s'applique pas …free_host.cpp:708 » du
  même journal est sans effet : c'est `bozoengine-ram-dump.patch`, déjà appliqué, que `--reverse --check` ne
  reconnaît plus depuis que `bozoengine-vblank-log.patch` a été ajouté juste après lui (son contexte de fin a
  changé) ; il retente alors de l'appliquer, ce qui échoue sans rien toucher. Même chose à prévoir pour vblank-log
  maintenant suivi de watch-poke.
- Premier essai de `--random-log` (13/12) : beaucoup trop lent (environ 1,5 frame par minute, arrêté à la frame 20).
  Le portage appelle les générateurs environ 11 000 fois par frame, presque tous depuis 0x153ef0 (appelants
  0x153f98, 0x153fb0, 0x153fc0) : cette fonction « remue » le hasard dans la boucle d'attente du jeu (rand, puis
  1 à 4 tirages de chaque générateur, à chaque tour). Conséquence importante : l'état du hasard avance selon le
  nombre de tours de cette boucle, donc selon la vitesse du processeur (PCSX2 : selon les cycles émulés) ; le
  copier à un appui ne suffit pas si le tirage a lieu plus tard. Le journal ne compte plus que ces appels internes
  (0x152dd0-0x154300) et les donne avec l'appel suivant venu d'ailleurs (« stirred N »).
- Deuxième essai de `--random-log` (13/12, `20261213-032648-diag-random`, 1720 frames en moins d'une minute) :
  seuls des appels à TT800 (0x153a60) venus d'ailleurs, depuis 0x1eb14c, 0x28ab30/0x28ab38/0x28ac40 (jusqu'à 1541)
  et 0x15ccf0-0x15cef8 (frame 1651, trois fois neuf appels : des particules, résultats flottants). Aucun tirage
  d'adversaire visible : la bibliothèque a d'autres entrées appelées depuis le reste du jeu (lu dans le code :
  0x153138 100 appelants, 0x153150 23, 0x153338 2, 0x1533d0 32, 0x1534d0 15, 0x153728 397 (rand ramené à un
  flottant), 0x153760 90, 0x153988 59, 0x153a60 139, 0x153ba0 122 (un générateur à décalages, état 0x4b5c30),
  0x153c70 60), et 0x153728 appelle rand depuis la bibliothèque (donc compté comme brassage). Le journal couvre
  désormais ces douze entrées, avec le résultat flottant (f0) en plus.
- Troisième essai de `--random-log` (13/12, `20261213-034153-diag-random`, les douze entrées) : entre 1300 et 1720,
  aucun tirage entier ; tous les appels venus d'ailleurs donnent des flottants pour des effets (particules,
  balancements : 0x1eb14c, 0x28ab30-0x28b800, 0x15c558-0x15cef8, 0x1434c4-0x143644, 0x1ef86c-0x1ef8b0, 0x1efa00,
  0x1efcd8, 0x1d2548-0x1d27c8...). Rien avant 1304 (le compteur de brassage arrive à 8,9 millions à ce moment).
  Conclusion provisoire : l'adversaire des « Combats d'arènes » n'est pas tiré par la bibliothèque de hasard.
- Les compteurs du jeu diffèrent beaucoup entre les deux côtés au même appui : à 1636, 0x473e08 vaut 1634 dans le
  portage et 3523 dans PCSX2 (0x473e10 : 1647 / 3507 ; 0x473e14 : 823 / 1753 ; 0x4b5c28 = 0x473e10). PCSX2 a compté
  deux fois plus de frames (chargements plus longs, début plus long). Hypothèse suivante : l'adversaire dépend d'un
  de ces compteurs. Test : dans le portage seul, ces compteurs décalés (+1000, +500 pour 0x473e14) à la fin de la
  frame 1635 (`--poke`), capture de l'écran de présentation du combat à 1792 : si l'adversaire change, c'est un
  compteur.
- Test des compteurs (13/12, `20261213-034608-diag-counters`) : les cinq valeurs bien écrites à la fin de la frame
  1635 (journal « poke … was … »), l'écran de présentation à 1792 montre toujours Siegfried contre Sophitia. Les
  compteurs à 1635 ne décident pas de l'adversaire. Suite : perturber plus tôt (compteurs à 800, avant le menu des
  modes ; états du hasard à 1300, à l'entrée des Combats d'arènes) pour encadrer le moment où il est fixé.
- Perturbations dans le portage (13/12, `20261213-034939-diag-early-counters` : compteurs à 800 ;
  `20261213-034958-diag-early-random` : TT800/générateur à décalages et début du twister à 1300) : toujours
  Sophitia. Le portage tire donc son adversaire de quelque chose que ces écritures ne touchent pas.
- CAUSE TROUVÉE : dans le portage, l'état de rand() dans la mémoire du jeu (*0x579de0+0xa8 = 0x579b98) vaut 1 à
  toutes les frames (1280-1670), alors que rand est appelé sans arrêt ; dans PCSX2 il vaut par exemple
  0xf36be6c8eb1978b5. Le moteur répond lui-même à rand/srand (`libs::Rand`, `runtime/libs/libc.cpp`, même
  générateur que newlib) et garde l'état chez lui, pas dans la mémoire du jeu. Le banc copiait donc « 1 » dans
  PCSX2 à chaque appui synchronisé : le hasard de PCSX2 repartait d'un état que le portage n'avait pas, et comme
  0x153ef0 ressème le twister depuis rand() à chaque frame, tout le reste divergeait.
- Correction (lecture seule) : `patches/bozoengine-native-rand.patch` (appliqué après watch-poke par
  `scripts/fork_build.sh`) écrit l'état natif de rand à la fin de chaque frame avec `PS2X_RAND_STATE=1`
  (« [bench] frame N rand 0x... ») ; `port.py --native-rand` ; replay.py le passe toujours au portage et, pour une
  ligne de `state.txt` marquée `native-rand`, prend l'état dans ce journal à la frame du relevé au lieu de la
  mémoire. La ligne « draw 0x474b20 » est retirée de `state.txt` (fausse).
- Dix-huitième rejeu (13/12, état natif de rand donné) : l'état natif est bien lu (« [bench] frame N rand 0x… » à
  chaque frame du run 2 du portage) et donné à PCSX2 à 16 appuis ; le portage reste déterministe (16/16 images
  identiques). Adversaire : Sophitia dans le portage, Kilik dans PCSX2 (Xianghua avant la correction) : le
  changement d'état a bien changé le tirage de PCSX2, mais pas encore le bon. Raison : l'état avance à chaque frame
  d'un nombre de tirages qui dépend de la vitesse de la machine (0x153ef0 remue rand et les générateurs dans la
  boucle d'attente : environ 11 000 fois par frame dans le portage), donc l'état donné à l'appui de 1636 n'est plus
  celui du portage au moment du tirage (vers 1652). Il faut donner l'état à chaque frame jusqu'au tirage, à la frame
  correspondante du portage (l'état natif de rand est déjà dans le journal à chaque frame ; pour les générateurs du
  twister, réensemencé depuis rand à chaque frame par 0x153ef0, rand suffit peut-être ; TT800 et le générateur à
  décalages : à vérifier).
- Même rejeu : « direction at the port's frame 1119: PCSX2's menu never stood still » (menu des modes), sans
  conséquence ici (le menu s'est posé à 2941), à surveiller.
- Piste suivante (13/12) : un mot qui erre au hasard pendant la sélection des personnages puis se fige après le
  choix du joueur : 0x5315a8/0x5315ac (portage : 13, 4, 12, 2, 5 entre 1330 et 1540, puis 9 dès 1580 ; PCSX2 :
  7 à l'appui de 1636, quand il a tiré Xianghua ; 0x53160c suit aussi). Ce serait le curseur de l'ordinateur, dont
  l'adversaire est pris (cf. la note « le curseur de l'ordinateur marche au hasard pendant toute la sélection »).
  Test décisif dans le portage seul : 7 écrit dans les deux mots à la fin de la frame 1635 ; si l'adversaire devient
  Xianghua, c'est lui.
- Test du curseur (13/12, `20261213-041151-diag-cpu-cursor`) : 7 écrit à 0x5315a8/0x5315ac à la fin de 1635
  (journal « was 0x9 ») : toujours Sophitia. Trop tard (le mot est figé dès 1580, après l'appui de 1574) ou mauvais
  mot. Suite : le même avant l'appui de 1574 (à 1560) et avant celui de 1510 (à 1500).
- Test du curseur avant l'appui de 1574 (13/12, `20261213-041402-diag-cpu-cursor2`, 7 écrit à 1570, journal « was
  0x8 / 0x9 ») : toujours Sophitia. 0x5315a8/0x5315ac ne décident pas de l'adversaire. Piste abandonnée.
- Bilan des perturbations dans le portage : rien de ce qui est dans la mémoire du jeu et qui a été touché (compteurs
  à 800 et 1635, générateurs à 1300, 0x5315a8 à 1570 et 1635) ne change l'adversaire. Ce qui reste : l'état natif de
  rand (hors de la mémoire du jeu), qu'aucun essai n'a pu toucher. Prochaine étape, à reprendre à tête reposée :
  pouvoir écrire l'état natif de rand dans le portage (une extension de PS2X_POKE, par exemple « rand=<valeur> »),
  puis le changer à différentes frames pour encadrer le moment où l'adversaire est fixé (une dichotomie : chaque
  essai d'une minute coupe l'intervalle en deux). Ensuite, à ce moment-là, comparer la mémoire des deux runs donne la
  case de l'adversaire sans hypothèse. La synchronisation frame par frame du hasard (validée par Harry) reste à
  faire ensuite.
- `patches/bozoengine-native-rand-poke.patch` (après native-rand) : `PS2X_RAND_POKE=<frame>:<état>[,...]` change
  l'état natif de rand à la fin de cette frame (« [bench] frame N rand poke … (was …) ») ; `port.py --rand-poke`.
  Premier encadrement : trois runs du portage, l'état changé à 1300, 1500 et 1600, capture à 1792.
- PREMIER RÉSULTAT NET (13/12, `dice-1300`, `dice-1500`, `dice-1600`) : l'état natif de rand changé à 1300 ou à
  1500 donne Kilik ; changé à 1600, Sophitia comme sans changement. L'adversaire dépend donc bien de rand et il est
  fixé entre les frames 1500 et 1600 (autour de l'appui de 1574, la validation du joueur). Encadrement plus fin lancé
  (1520 à 1590).
- `bench_queue.py` (13/12) : file d'attente du banc. Lancé une fois dans un terminal du host, il exécute l'une
  après l'autre les demandes déposées dans `queue/` (`<nom>.cmd`, une ligne : un outil du banc et ses arguments ;
  seulement port.py, replay.py, build.py, discover.py, probe.py, capture_test.py, exact_test.py, lancés sans shell,
  ou `kill-port`), sortie dans `<nom>.out`, fin dans `<nom>.done`. Permet d'enchaîner les essais sans intervention.
- Encadrement fin (13/12, file d'attente) : rand changé à 1520 donne Xianghua, à 1540 et après Sophitia ; le tirage
  est entre 1521 et 1540. Dans le code : 0x38fc04 appelle 0x153c70 (un générateur de la bibliothèque, flottant entre
  0 et 1), le multiplie par la longueur d'une liste de personnages (s6, terminée par -1), en prend l'élément et le
  range à s4+2 : c'est le tirage de l'adversaire des Combats d'arènes. Le journal de hasard du portage l'avait vu
  à la frame 1524 (« 0x153c70 from 0x38fc0c »), 14 frames après l'appui de 1510 (la validation du joueur).
- replay.py (13/12) : le hasard suivi image par image. Le run 2 du portage note à chaque fin de frame les 670 mots
  de l'état du hasard (`--watch`) et l'état natif de rand ; pendant FOLLOW_AFTER (60) frames après chaque appui
  synchronisé, PCSX2 avance d'une frame à la fois et reçoit avant chacune l'état du portage à la même frame. Ligne
  du rapport : « random state followed frame by frame: N frames ».
- Encadrement à la frame près (13/12) : rand changé jusqu'à la fin de 1522 change l'adversaire (sauf 1521, où le
  nouveau tirage retombe par hasard sur Sophitia), à partir de 1523 plus rien : le tirage a lieu pendant la frame
  1523 du portage (14 frames après l'appui de 1510).
- Le run 2 du portage avec `--watch` des 670 mots à chaque frame tombe à environ 2,4 frames par seconde (une ligne
  de 16 Ko par frame) : `patches/bozoengine-watch-frames.patch` (`PS2X_WATCH_FRAMES=a-b,...`, `port.py
  --watch-frames`) limite le relevé aux fenêtres utiles ; replay.py ne demande plus que [appui - 1, appui + 60].
- Rejeu avec le hasard suivi image par image (13/12, `20261213-045109-pcsx2-replay-partie1`, 868 frames suivies) :
  PCSX2 tire encore Kilik. Le jeu remue aussi le hasard pendant ses attentes au milieu d'une frame (0x153ef0 est
  appelé par trois boucles d'attente : 0x12e7f0, 0x12ec68, 0x219698), donc l'état donné au début d'une frame
  n'est pas forcément celui que voit un tirage plus loin dans la même frame.
- Cases de l'adversaire (13/12, `pick-base` contre `pick-other` : même run du portage, rand changé à 1500 dans le
  second, mémoire à 1522 et 1524) : sept demi-mots à 0x4d77e0 (Sophitia 6, Kilik 12, Xianghua 13 ; vérifié sur les
  mémoires des runs de PCSX2 qui avaient tiré Xianghua), 0x4f6bcc/0x4f6bd2 (même numéro), 0x4f2e48/0x4f2e4c (une
  autre numérotation : 3, 15, 22), 0xc48802. Lignes `decided` de `state.txt` : ces mots sont donnés avec l'état du
  hasard (à chaque appui synchronisé et image par image après), les valeurs du portage écrites sur celles de PCSX2.
- PREMIER SUCCÈS (13/12, `20261213-053038-pcsx2-replay-partie1`, lignes `decided`) : PCSX2 tire Sophitia comme le
  portage ; au début du combat (port 2092) les deux images montrent la même scène, la même pose au même moment. Plus
  loin (port 2692) elles divergent (pas le même endroit ni la même situation) : le combat lui-même diverge (l'IA de
  l'ordinateur tire au hasard pendant le combat, pas couvert par les lignes `decided`). Deux rejeux de plus en file
  (304, 305) pour vérifier que l'adversaire n'est pas un hasard (consigne : plusieurs runs avant de conclure).
- `patches/bozoengine-watch-ranges.patch` (13/12) : `PS2X_WATCH_RANGES=adresse:octets,...` écrit des blocs de mémoire
  en une suite hexadécimale par bloc et par frame (« [bench] frame N range 0xADRESSE <hex> »), bien moins coûteux
  que 670 mots ; `port.py --watch-ranges`. replay.py relève ainsi l'état du hasard et `replay.py --follow-all` le
  donne à PCSX2 à chaque frame jusqu'à la fin (pour le combat, où l'ordinateur tire au hasard en jouant).
- Trois rejeux avec les lignes `decided` (13/12, 303, 305, 306) : Sophitia dans PCSX2 les trois fois. L'adversaire
  est synchronisé.
- Calage dans le combat (13/12, remarque de Harry : l'image du début du combat n'est pas la même frame) : les appuis
  du combat calés sur l'image (« proche et ne se rapproche plus ») tombaient 1 à 2 frames à côté (rapport : appui 1716
  à l'écran + 45 contre + 44 dans le portage, 1817 à + 147 contre + 145). Correction (idée de Harry : des points de
  repère) : les compteurs du jeu. Le run 2 du portage garde sa mémoire 3, 2 et 1 frames avant chaque appui
  synchronisé ; les mots qui augmentent d'exactement 1 à chaque frame sont des compteurs du jeu (temps du round,
  frames d'un écran) ; dans PCSX2, au moment de l'appui, l'écart que donne la majorité de ces compteurs (à 120 frames
  près au plus) place l'appui sur la frame du portage (ligne « by the game's counters » du rapport). L'image reste la
  méthode quand aucun compteur ne s'accorde.
- `bench_queue.py` relisait la file seulement quand elle était vide (une demande ajoutée pendant une autre passait
  après celles déjà vues) : il la relit maintenant après chaque demande (effectif à son prochain lancement).
- Rejeu avec les compteurs (13/12, 308) : ÉCHEC. Dans les menus, des compteurs qui ne sont pas ceux de l'écran
  disaient PCSX2 de 3 à 12 frames en avance ; un appui est tombé trop tôt, PCSX2 est resté sur l'écran 0x7 et le
  rejeu s'est arrêté (moment 25/249, « screen 0xb never came »). Correction (14/12) : l'écart des compteurs n'est
  plus pris que s'il tombe à CLOCK_AGREE (3) frames au plus du compte fait sur l'écran ; sinon le rapport le note
  (« not taken ») et l'appui reste calé sur l'image.
- Divergence du combat (14/12, remarque de Harry : ce n'est pas un décalage de frames, le combat part dans une autre
  direction) : cause trouvée dans le code. 0x153ef0, appelé par les trois boucles d'attente du jeu (0x12e7f0,
  0x12ec68, 0x219698), ressème le twister avec rand() à chaque nouvelle frame (mot 0x473e10 comparé à 0x4b5c28) puis
  remue tous les générateurs tant que le jeu attend (selon l'octet 0x473e18) : environ 11 000 fois par frame dans le
  portage, un autre nombre dans PCSX2, aussi au milieu d'une frame. Aucun rejeu à la frame près ne peut reproduire
  cela. Son résultat n'est pas lu par ses appelants.
- Lignes `skip` (14/12) : une fonction du jeu rendue immédiatement, des deux côtés, pendant les tests du banc
  seulement. Ligne de `state.txt` : `skip 0x153ef0 random-stirring-while-waiting`. Portage : `PS2X_SKIP=<adresse>,...`
  (`port.py --skip`), lu par `sc3::loads::installSkip` (sc3_loads.cpp, enregistré en dernier ; seule 0x153ef0 est
  connue). PCSX2 : replay.py écrit un patch `.pnach` (`jr ra` puis `nop` sur les deux premiers mots de la fonction,
  `patch=1,EE,...`) dans un dossier `cheats` propre au run, nommé `SCES-53312_240E8377.pnach` et `240E8377.pnach`
  (240E8377 : le numéro de l'exécutable pour PCSX2, tous ses mots de 32 bits combinés par XOR, `ps2_disc.elf_crc`),
  active les cheats pour ce run (`EnableCheats`, `Folders/Cheats`) et remet les deux réglages d'avant à la fin. Au
  premier écran repère, replay.py relit la fonction par PINE : si le patch n'est pas en place, le rejeu s'arrête.
  Le jeu ne tire plus au hasard que dans sa logique, pareil des deux côtés ; le rendu n'est pas touché. Rejeu
  (309 : compilation, 310 : `replay.py partie1`) à vérifier sur les images du combat côte à côte.
- Rejeux 310-319 (14/12) avec les lignes `skip` : patch pris dans PCSX2 (relu par PINE au premier appui ; au premier
  écran repère, le code du jeu n'est pas encore chargé : zéros lus), adversaire et avant-combat identiques, combat
  encore divergent.
- `replay.py --match` (14/12) : la mémoire de PCSX2 comparée à celle du portage (frames attendue ± 2) sur les mots que
  le jeu change, seulement ceux que PCSX2 a comme l'une de ces frames ; données gardées dans `match/` du run. Au début
  du round (+420), PCSX2 ressemblait à 94 % au portage mais 2 frames en arrière.
- Calage des appuis d'un combat sur les compteurs du jeu (14/12, 3e run du portage qui relève les compteurs à chaque
  frame) : essayé puis réduit à une simple mention dans le rapport ; il décalait un appui d'une frame (voir ligne
  suivante).
- Ligne `pad 0x4733a0` de `state.txt` (14/12) : la copie des boutons du joueur 1 par le jeu (0x4733a2, 16 bits, bit à
  0 = bouton tenu ; dans le portage un appui prévu à la frame f y apparaît à la fin de f+1). Relue à chaque frame des
  deux côtés (`--follow-all`) ; `pad.txt` du résultat liste ses changements, le rapport les écarts entre changements
  qui ne sont pas les mêmes. `PAD_SETTLE` (0,25 s) entre un changement de la manette virtuelle et la frame suivante
  de PCSX2.
- Résultat (319, 14/12) : dans le combat, tous les appuis arrivent au jeu avec exactement les mêmes écarts que dans
  le portage (plus aucun écart après la frame 1829 du portage ; ceux d'avant sont dans les menus, où les appuis
  attendent l'écran). Pourtant le combat diverge dès +420 : entrées et hasard identiques, l'écart vient donc de
  l'état du jeu lui-même (calcul différent entre le portage et PCSX2, ou autre source de hasard). Suite : trouver la
  première frame où l'état des combattants diffère, puis le code qui le calcule.
- Horloge du combat (14/12, ligne `clock 0x4ba6d0 2` de `state.txt`) : le compteur de frames des combattants
  (demi-mot à 0x4ba6d0 dans le combattant 1, ShadowFighter1 0x4ba07c + 0x654, le même à 0x4d7e50 pour le 2 ; +1 à
  chaque frame de la logique du combat, remis à 0 à chaque phase). Dans PCSX2, il était 10 frames derrière le
  portage pendant l'intro et 2 au début du round, alors que les appuis gardaient l'espacement du portage. Chaque
  moment d'un écran de combat (écran à plus de MATCH_PRESSES appuis) attend maintenant que ce compteur soit celui du
  portage à la frame d'avant (3e run du portage qui le relève à chaque frame) ; PCSX2 en retard avance, en avance
  c'est noté. Résultat (321) : combat identique sur les images jusqu'à +1620 (29 s), divergent à +2220.
- `replay.py --dumps F,...` (14/12) : la mémoire entière de PCSX2 à ces frames du portage (`ram/pcsx2_at_F.bin`) et
  celle du portage à F - 1 (run 2).
- Captures du portage (14/12) : une fois sur quatre ou cinq, une capture d'un combat n'a pas la même image d'un
  lancement à l'autre (caméra et poses légèrement décalées), alors que la mémoire du jeu est identique à l'octet
  près (`ndet1` contre `ndet5`, frames 2100 et 2400) : le jeu est déterministe, l'image capturée ne l'est pas
  toujours. Deux variantes seulement (empreintes c3184f et fb8a78 à la frame 2992, la même variante revenue dans deux
  runs). Essai : retenir le jeu à la fin d'une frame capturée jusqu'à l'écriture de la capture (`onCaptured`,
  sc3_window.cpp) : aucun effet sur les images décalées, et des attentes de 10 s (la capture ne venait pas, sans
  doute une frame sans nouvelle image) : retiré. Piste : le rendu de l'image d'une frame dans le moteur (ce qui est
  publié pour la frame, peut-être une interpolation ou un état de la frame suivante). `replay.py` lance désormais
  le portage trois fois quand une horloge de combat est donnée, signale « THE PORT IS NOT DETERMINISTIC » et prend
  pour référence les images des deux runs d'accord.
- Pour le versus en ligne : le jeu est déterministe dans les relevés (mémoire identique) ; seule la capture d'image
  varie.
- Divergence vers +1620/+1920 (14/12, `--dumps 3300,3350,3400`) : horloge des combattants, appuis et hasard
  identiques ; les seules nouvelles différences entre PCSX2 et le portage sont des flottants des combattants
  (animation) décalés de 1 à 3 unités sur leurs derniers bits (8,55134 contre 8,55137). Le moteur calcule les
  flottants comme la console (ops_fpu.h, d'après des captures de référence : addition tronquée avec un bit de garde,
  multiplication arrondie au plus proche, VU0 au plus proche) ; PCSX2 les approche par ses modes d'arrondi SSE. Ces
  écarts existent dès le début du combat et finissent par changer un coup.
- `--pcsx2-set SECTION/KEY=VALUE` (14/12) : un réglage de PCSX2 pour un seul run. Essai `EmuCore/CPU/VU0.Roundmode=0`
  (au plus proche) : aucun effet, mêmes images. PCSX2 réécrit ses réglages en quittant (processus de l'AppImage encore
  là après le lanceur) : la remise en place attend maintenant qu'aucun processus PCSX2 ne reste (30 s au plus).
- `--resync N` (14/12) : toutes les N frames du dernier écran, les flottants de PCSX2 qui ne diffèrent de ceux du
  portage que par leurs derniers bits (même signe et exposant 0x60-0x9f, mantisses à 64 près) remplacés par ceux du
  portage. Premier essai : l'exposant n'était pas borné, des pointeurs du tas ont été écrasés, PCSX2 a pris de plus
  en plus de retard. Second essai (bornes 0x60-0x9f) : le combat diverge plus tôt qu'avant (+1620 différent). Les
  flottants recopiés ne sont pas tous de la même frame logique (caméra, effets) : l'option reste mais n'est pas à
  utiliser telle quelle.
- État (14/12) : un combat contre l'ordinateur est identique entre PCSX2 et le portage pendant environ 29 s ; au-delà,
  les écarts d'arrondi de PCSX2 font diverger le combat. La comparaison d'un combat long demande soit un PCSX2 plus
  fidèle sur les flottants, soit des comparaisons repartant d'états identiques.
- Recopie limitée aux combattants (14/12, ligne `resync 0x4ba000 0x3b000`, `--resync 30`) : aucun effet, divergence au
  même endroit avec la même image. Les écarts de derniers bits ne sont donc pas la cause de la divergence de
  `partie1`.
- Cause probable dans `partie1` : une pause en plein round (START aux frames 3478 et 3498 du portage). Relevés
  (`--dumps`, run `20261214-015138`) : l'horloge des combattants n'avance que de 9 frames entre 3470 et 3490 (jeu en
  pause), la première vraie différence apparaît là (0x4c29f4 : -0,969 dans PCSX2, -0,977 dans le portage). Avant,
  seulement des derniers bits et des signes de zéro (+0 dans PCSX2, -0 dans le portage, des matrices des combattants
  à 0x4bd11c, 0x4da844...).
- À FAIRE : gérer une pause pendant un combat. Pendant la pause, l'horloge des combattants est arrêtée : le banc ne
  peut pas caler sur elle la reprise (START de sortie), qui tombe alors sur une autre frame que dans le portage. Piste :
  une horloge qui avance aussi en pause (celle du menu de pause, ou le compteur de frames du jeu à l'écran de pause),
  ou caler la sortie de pause sur l'image du menu comme dans les menus.
- `partie2` (14/12) : un combat sans pause pendant les rounds (START seulement pour passer les intros et entre les
  rounds), pour vérifier le rejeu sans ce cas.

## Banc d'essai : l'arrêt au premier écart, les frames sautées, les étiquettes des captures (14/12)

- Les enregistrements faits avant le 14/12 (`partie1`, `partie2`) l'ont été sans la ligne `skip` : le rejeu tirait un
  autre adversaire (Xianghua au lieu de Sophitia). `port.py --record` applique maintenant les lignes `skip` du
  `state.txt` (« record: skipped as in the replays »). `partie3` (Kilik) est le premier enregistrement valable.
- Curseurs des menus : les mots trouvés dans la mémoire allouée sont relus à travers un pointeur statique (début de
  `.data` à la fin de l'ELF), sous la forme (pointeur, décalage) ; 8 essais au plus (`CURSOR_TRIES`).
- Alertes en direct : chaque ligne du rapport est affichée dès qu'elle est écrite (avant : seulement à la fin, une
  demi-heure plus tard).
- Captures de PCSX2 prises une frame trop tôt (relevé : toujours -1 par l'horloge des combattants) : prises
  maintenant quand PCSX2 joue la frame du portage elle-même.
- L'horloge des combattants revient à 0 à chaque nouvelle action : un retour à 0 une frame plus tôt d'un côté faisait
  croire à un écart de 50 à 100 frames, et le banc avançait PCSX2 d'autant (combat cassé, run 344 à la frame 3026).
  Seuls les écarts de 4 frames au plus sont rattrapés (`CLOCK_MOVE`).
- L'horloge ne suffit pas : run 344, image 10 (frame 2984), même horloge des deux côtés mais poses différentes. Le
  combat avait déjà divergé.
- Nouveau (14/12) : lignes `check ADRESSE OCTETS` dans `state.txt` (pour SC3 : 0x4b9f80 et 0x4d7700, 0x1000 octets
  chacune : le début des deux combattants, l'horloge, la file d'actions de l'ordinateur à 0x4d8050). La troisième
  passe du portage relève ces blocs à chaque frame du combat ; avec `--stop-on-divergence`, PCSX2 est comparé à
  chaque frame suivie et le rejeu s'arrête à la première différence (hors derniers bits des flottants et signes de
  zéro), avec les adresses en cause et la mémoire de PCSX2 dans `ram/pcsx2_diverged_F.bin`.
- Frames sautées : si la mémoire de PCSX2 est celle du portage une ou deux frames avant, PCSX2 n'a pas joué une frame
  de logique ; elle est rattrapée tout de suite, chaque frame avec son état aléatoire (avant : au moment suivant
  seulement, ce qui cassait le round 2 vers la frame 2930).
- Captures étiquetées par la mémoire des combattants (« the SAME as the port's », « the port's of frame N »,
  « DIFFERENT ») au lieu de l'horloge.
- À FAIRE : repartir d'une sauvegarde d'état PCSX2 prise avant le point de rupture, pour ne pas rejouer depuis le
  début à chaque essai (méthode : arrêt au premier écart, correction, relance, le point de rupture repoussé à chaque
  fois).

## Banc d'essai : protocole pour trouver le `state.txt` d'un autre jeu (idée du 14/12, après SC3)

L'outil est générique ; ce qui est propre à chaque jeu, c'est son `state.txt`. Pour SC3, le trouver a pris le plus de
temps. Presque tout a été trouvé par la même méthode (deux passes du portage avec une seule chose changée, mémoires
comparées) : elle peut devenir un outil (par exemple `discover.py --state`) qui propose un `state.txt` à vérifier.

1. Frames et écrans : `discover.py` le fait déjà.
2. Manette (`pad`) : le mot qui change exactement aux appuis d'un enregistrement.
3. Aléatoire (`random`) : deux passes avec une graine différente ; les zones qui diffèrent juste après sont l'état
   aléatoire.
4. Brassage pendant les attentes (`skip`) : le nombre d'appels de chaque fonction par frame sur deux passes ; celle
   dont le compte change d'une passe à l'autre brasse au rythme de la machine.
5. Horloge d'un combat ou d'une phase de jeu (`clock`) : un mot qui augmente de 1 à chaque frame de logique et revient
   à 0 au début d'une phase.
6. Blocs comparés (`check`) : les zones écrites à chaque frame pendant le jeu et qui changent avec les entrées du
   joueur.
7. Validation : deux rejeux du portage identiques, puis un rejeu PCSX2 sans écart.

Restent des cas particuliers à regarder à la main (pour SC3 : les numéros de l'adversaire tiré, à 0x4d77e0 et
ailleurs). À faire une fois SC3 fini, avant un deuxième jeu.

## Banc d'essai : suivi autonome du 14/12 (tests 349 à 367)

Enregistrement `partie3`, `replay.py partie3 --follow-all --stop-on-divergence 20`. La mémoire des combattants
(lignes `check`) est comparée à chaque frame du combat ; le rejeu s'arrête au premier mot différent.

Changements du banc (génériques, `replay.py`) :
- Écran du combat calé sur le démarrage de sa logique (l'horloge des combattants qui tourne), pas sur sa première
  frame : les chargements plus lents de PCSX2 (écran atteint 7 à 11 frames plus tard) sont absorbés. Rien n'est
  comparé pendant le chargement.
- Non comparés :
  - les pointeurs vers la mémoire du jeu des deux côtés (le tas de PCSX2 est rangé quelques Ko plus loin) ;
  - un pointeur encore nul d'un côté (moment d'un chargement).
- Lignes `timer` : compteurs avancés selon la durée d'une frame (pour SC3 : compteurs des combattants 0x4ba6d0 et
  0x4d7e50, 0xf8 octets). Recopiés du portage dans PCSX2 après chaque frame comparée, non comparés. Les timers hors
  des blocs comparés sont relevés à part.
- Frame perdue ou gagnée cherchée timers compris : timers masqués, les frames de combattants immobiles se
  ressemblaient et PCSX2 était décalé à tort de 3 frames. La frame perdue est cherchée en premier.
- Combat calé : les appuis suivent ce calage seul (plus d'attente d'image ni de calage par l'horloge).
- Sauvegardes d'état : SaveStateToSlot et LoadStateFromSlot sur la manette de contrôle (SDL-1/FaceNorth,
  SDL-1/FaceWest), dans le dossier `sstates` du run. Une frame avant chaque appui du combat, l'état de PCSX2 est
  sauvegardé. Si la mémoire diffère dans les 4 frames qui suivent l'appui, l'état est rechargé et l'appui
  réessayé une frame plus tôt, puis une frame plus tard. Fonctionne (sauvegarde et rechargement), sans régler la
  frame 1261.
- Lignes `vblank` : les tops d'écran que le portage compte en plus dans une frame sont ajoutés au compte de PCSX2
  (avant la frame, puis une frame en avance). Sans effet constaté (voir plus bas).

Constats SC3 :
- Facteurs de fondu : 18 flottants 0,9 ; 0,81 ; 0,73… à 0x4b9f80-0x4b9fc7 (avant le combattant 1) et
  0x4d7700-0x4d7747 (avant le combattant 2). Le portage les pose à ses frames 1165 et 1162 ; ils restent à 0 dans
  PCSX2. Exclus de la comparaison. À étudier : le portage écrit-il quelque chose que le jeu PS2 n'écrit pas, ou
  PCSX2 les écrit-il plus tard ?
- Le portage compte 2 tops d'écran entre ses frames 1073 et 1074 (0x473e10 : 1086 puis 1088), PCSX2 un seul. C'est
  la comptabilité du chargement du combat par le moteur en mode déterministe. Le pas de temps du jeu (flottants
  0x46f80c et 0x46f850 : 1/59,94, puis 2/59,94 à 1074) et tous les comptes de temps du jeu (0x473dbc, compteurs des
  combattants…) sont alors décalés d'un top.
- `EECycleRate=1` (EE de PCSX2 un peu plus rapide, donné pour le run avec `--pcsx2-set`) supprime les frames lentes
  de PCSX2 lui-même vers 1230 (les « 1 frame plus tard / plus tôt » vers 1229-1232).
- Point d'arrêt : frame 1261. Le second START de l'intro (appuyé à 1260) est pris par le portage (drapeaux 0x800000
  à 0x4ba018…) et pas par PCSX2, que l'appui soit fait une frame plus tôt ou plus tard. Les combattants sont
  identiques au mot près jusqu'à 1260 (190 frames de combat, image 1184 identique).
- Ajouter le top au compte de PCSX2 (0x473e10, 0x473dbc, avant la frame ou une frame en avance) ne change pas son
  pas de temps : les compteurs des combattants avancent toujours de 1. Le pas de temps du jeu ne se pilote pas de
  l'extérieur à la frame près.
- Suite, à décider : une option de banc dans le moteur (inactive sans variable d'environnement) pour que le mode
  déterministe ne compte jamais plus d'un top par frame. Ou l'accepter et rejouer une partie sans START pendant
  l'intro (un enregistrement qui ne saute pas l'intro).

## Banc d'essai : règles de l'outil (validées le 14/12)

1. **Référence.** PCSX2 fait foi par défaut. Exception : un écart connu de PCSX2 lui-même (ses propres frames lentes,
   par exemple), noté dans le `state.txt` du jeu avec sa justification.
2. **Aides données à PCSX2.** Le banc n'aide que pour ce qui dépend de l'environnement : l'aléatoire, et le minutage
   (chargements, compteurs de temps, tops d'écran). Jamais pour la logique du jeu. Chaque aide apparaît dans le
   rapport.
3. **Zone comparée.** À chaque frame : les blocs `check` (les combattants pour SC3). À l'arrêt : analyse automatique
   de toute la mémoire des deux côtés, l'état du jeu (valeurs de ses données) listé en premier.
4. **Méthode.** Comparaison mémoire frame par frame, arrêt au premier écart, recherche de la cause plutôt que masquage.
   Quand l'écart vient du portage, on corrige le portage (option de banc inactive sans variable d'environnement si
   c'est une question de banc, correction normale sinon). Les images servent à confirmer, pas à juger.

## Banc d'essai : feuille de route (validée le 14/12)

Une étape n'est validée que si le banc passe sans écart, images à l'appui.

### Corrections du moteur ou du portage trouvées par le banc : PR à faire (21/12)

Chaque écart dont la cause est dans le moteur ou le portage (pas dans le banc) donne une PR vers le projet d'origine,
après la mise à jour du fork avec ses derniers commits. Le banc fournit l'avant/après, images à l'appui.

**Ordre de travail (décidé le 21/12)** : quand les tests en cours (partie3, partie4) n'ont plus d'écart, faire d'abord
les PR nécessaires, puis seulement lancer d'autres tests ou faire de nouveaux enregistrements.

- **PR moteur : arrondis à la manière de la console** (à proposer une fois l'écart de 1898 remonté, pour l'inclure
  s'il est aussi un arrondi). Multiplications du FPU et du VU0 vers zéro, additions du VU0 vers zéro (celles du FPU
  le sont déjà). Par défaut : l'arrondi de la console. Une option garde l'ancien comportement (au plus proche), pour
  l'outillage de TMB pendant la transition : ses comparaisons à sa version de référence (qui n'est pas la console)
  changeront, à expliquer dans la PR. Coût attendu négligeable (option lue au démarrage, calcul entier aussi simple),
  à mesurer avant/après. Résultat du
  banc : avec `PS2X_FPU_MUL=chop` et `PS2X_VU0_MATH=chop`, le premier écart de partie3 passe de 1424 à 1898 (A085,
  A088, A089). Sources : ps2autotests (multiplication, F1), documentation de PCSX2 sur le VU, émulateur PS2 de Sony
  sur PS3 (arrondi vers zéro pour le FPU et le VU0). Test sur console : PR #370.

### Piste gardée en réserve : MTVU déterministe dans le PCSX2 du banc (21/12)

Les passes de remontée voient parfois des écarts que les passes normales n'ont pas (1530 avec l'arrondi corrigé, 1424
avant) : le résultat de PCSX2 dépend de sa vitesse. Suspect : MTVU (le VU1 dans un fil séparé), testé en A093.
Ordre décidé : confirmer la cause, puis mesurer le coût de MTVU coupé ; s'il est petit, MTVU coupé pour toutes les
passes du banc (gardé pour les passes rapides de survol). Seulement si le banc devient nettement plus lent : rendre
MTVU déterministe dans le PCSX2 du banc (synchronisation du VU1 à des moments fixes), en vérifiant que la fidélité
n'en souffre pas.

Résultat (A101, A102, A103, A104) : MTVU n'est pas en cause, l'écart de 1898 restait invisible avec ou sans lui. La
vraie cause était deux défauts du banc lui-même :

- la mémoire est copiée au début de chaque frame : un écart relevé « après la frame F » n'apparaît que dans la copie
  de F+1, or la fenêtre de remontée s'arrêtait à F (corrigé : la remontée part de F+1, la fenêtre va une frame plus
  loin) ;
- la valeur du portage est écrite dans PCSX2 avant la copie suivante : la remontée comparait deux valeurs
  identiques (corrigé : la valeur propre de PCSX2 est gardée et remise dans sa copie pour la remontée).

Avec les deux corrections (A104), la remontée de 1898 trouve la fonction 0x1b2160 et continue seule. Les anciens
verdicts « dépend du minutage de PCSX2 » (1424, 1530) sont douteux et seront refaits par la remontée automatique.

### Banc sans tolérance (21/12)

Par défaut, le banc ne laisse plus rien de côté : les nombres à virgule sont comparés exactement, aucun mot n'est
« noté » sans être un écart. Trois choses restent données à PCSX2 comme synchronisation, et sont écrites dans le
rapport : l'état du hasard, l'état de début de phase, les compteurs de temps (le temps des chargements diffère :
sans eux, les compteurs des combattants s'écartent dès 1382, après l'attente de phase de 1377). Les adresses de
deux tas différents ne sont pas comparées entre elles ; les mots de chargement (un pointeur d'un côté, 0 de
l'autre, ou les mots « loaded » de state.txt) sont listés mais pas remontés en premier, et une ligne CHECK sort
s'ils apparaissent loin de toute pression ou changement de phase. `--tolerant` redonne l'ancien comportement,
seulement pour comparer avec un ancien test.

Défauts du banc corrigés le 21/12 :

- remontée décalée d'une frame (mémoire copiée au début de la frame, écart relevé après elle) ;
- valeurs du portage écrites dans PCSX2 avant sa copie de mémoire (la remontée comparait deux valeurs égales) ;
- lectures de manette pendant les frames de rattrapage d'une phase comptées comme fausses ;
- points de reprise enregistrés après des valeurs données (passes de remontée) : reprises faussées à 1514 et
  1809 ; plus de point de reprise après un écart donné, et les passes qui donnent des valeurs ont les leurs ;
- un pointeur vers le même objet (même contenu) n'est plus suivi ;
- un écart de temps (valeurs du portage d'une frame voisine) n'arrête plus une passe de remontée ;
- une valeur copiée depuis le scratchpad est suivie jusqu'à sa case d'origine (PCSX2 du banc : source des copies
  fromSPR dans le journal) ;
- une valeur mise à jour au même rythme des deux côtés, avec un décalage constant, est reconnue comme un écart
  de temps ; les compteurs qui gardent ce décalage sont cherchés dans la mémoire et essayés.

Résultats : jusqu'à 1600 (partie3) et 2000 (partie4), le seul écart restant est un dernier chiffre de nombres à
virgule dans le bloc 0x4d98c0 (partie3 dès 1303, partie4 dès 1405). La fonction qui l'écrit (0x102fd0) calcule
comme PCSX2 (instructions tracées : multiplications, sommes et madd arrondies vers zéro, comme le moteur avec
l'arrondi console). L'écart vient d'une de ses entrées : 0x4c0b90, une valeur d'animation calculée chaque frame
dans le scratchpad (0x700021a0) et recopiée en mémoire toutes les 3 frames, une frame plus tôt dans PCSX2 ; le
compteur 0x46f1f0 garde ce décalage (trouvé et gardé par le banc dans auto_timers.txt). Avec lui, 0x4c0b90 est
identique ; l'écart de 1303 reste, la remontée continue sur l'entrée suivante.

Le PCSX2 du banc est maintenant dans son propre dépôt (RogerBytes/pcsx2-bench, branche bench-pine) : GitHub
coupait d'eux-mêmes les workflows du fork. Seule la compilation Linux du banc y reste, qui publie la release.

### Écarts de jeu sans tolérance (21/12, après-midi)

- partie3 jusqu'à 2600 (A128) : combattants identiques ; partie3 en entier (A130) : premier écart de jeu à 2278
  (0x4ba020, combattant 1), écrit à 2276 par 0x1d6bb8 à partir de la caméra (0x46eed0 : 3,2 contre 2,6 dans le
  portage). La caméra s'écarte peu à peu à partir des derniers chiffres de 1303 : ces petits écarts finissent par
  changer le jeu.
- partie4 (A129) : premier écart de jeu à 2006 (0x4ba0b4), décidé par 0x4bb844 : exactement 0 dans le portage,
  un résidu (-3e-8) dans PCSX2 ; à 2002, 0x1e2480 y écrit bbfad140 (PCSX2) contre bbfad100 (portage). Les anciens
  écarts 1583 et 1821 (C6) ont disparu.
- Calculs vérifiés instruction par instruction dans PCSX2 (0x102fd0, 0x1e2000-0x1e2880, 0x1d7e00-0x1d8400) :
  toutes les opérations suivent le modèle du moteur (additions avec un bit de garde puis coupe vers zéro,
  multiplications vers zéro, madd = somme coupée du produit coupé, 4041 sur 4041 ; division et racine au plus
  proche). Les valeurs qui diffèrent arrivent donc par des entrées passées en registres, que le banc ne voit pas
  côté portage.
- Compteurs de phase trouvés par le banc (auto_timers.txt) : 0x46f1f0 (copie d'animation toutes les 3 frames),
  0x4d6050 ; 0x4b88d0 gardé par une vérification sans valeur (corrigée depuis), à revérifier.

À faire, demande une compilation du portage : un relevé des registres flottants à l'entrée et à la sortie d'une
fonction dans le moteur (option du banc, comme PS2X_WRITE_WATCH), pour mettre le déroulé du portage à côté de celui
de PCSX2 et trouver l'entrée qui diffère.

Banc, corrections du 21/12 après-midi : PCSX2 du banc dans son propre dépôt ; écritures SQC2 relevées avec le
registre vectoriel ; copies depuis le scratchpad suivies ; écritures du scratchpad comparées par valeurs ;
compteurs trouvés redonnés sans tolérance ; vérification d'un compteur faite sur le mot de départ de la chaîne ;
écart plus ancien déjà remonté (même objet) non remonté de nouveau ; valeurs déjà données n'arrêtent plus une
passe stricte ; attente de phase arrêtée si le jeu ne bouge plus (4096 : PCSX2 attendu 900 frames, à étudier).

### Relevé des registres flottants aux écritures (21/12, soir)

- A134 (partie3, attente de 900 frames à 4096) : PCSX2 n'est déjà plus dans la même manche ; l'attente est une suite
  des écarts de flottants donnés avant (1878 écarts hors changements de phase), pas un défaut du banc.
- A135 (partie4 entière, sans tolérance) : 1623 écarts donnés (derniers bits des flottants de la caméra 0x4d98c0 à
  partir de 1405), puis divergence à 3704. Les lectures de manette sont toutes justes (2208 sur 2208) ; les espacements
  différents d'un appui à l'autre suivent le décalage des frames, ils ne sont pas la cause.
- Moteur (branche bench) : `PS2X_WRITE_WATCH_REGS=1` écrit, à chaque écriture surveillée, l'accumulateur et les 32
  registres flottants du portage.
- Banc : `replay.py --store-regs ADDR@FRAME:FN-FIN` relève les registres flottants à chaque écriture du mot, côté
  PCSX2 (trace d'instructions) et côté portage, aligne les écritures par leurs valeurs et nomme, à la première écriture
  qui diffère, les registres qui diffèrent. La remontée l'ajoute d'elle-même à son étape de trace quand la fonction
  tracée est celle qui écrit le mot.
- Le banc compile lui-même le portage du banc (`build.py`, par SSH dans la VM) : pas de compilation à la main.
- Premier essai : 0x4bb844 de partie4 à 2002 (écrit par 0x1e2480, `swc1` en 0x1e2484 : bbfad140 chez PCSX2,
  bbfad100 chez le portage).

### Enregistrer une partie pour le banc (demandé le 21/12)

- **Option du moteur, pour n'importe quel jeu** : un mode qui enregistre les entrées du joueur image par image (base :
  l'enregistreur `RecordInput` du moteur, `bozo/libs/pad.h`) pour pouvoir reproduire un problème sur le banc. Nom à
  choisir (par exemple « mode banc » / `PS2X_BENCH_RECORD`). Ce mode coupe tout ce qui écarte le jeu de son
  fonctionnement d'origine, comme dans PCSX2 : améliorations propres au portage (upscale, 60 images/s, 16:9,
  interface moderne, triches, raccourcis de chargement), pour que l'enregistrement se rejoue à l'identique des deux
  côtés.
- **Interface du banc** (point C7) : une option « Enregistrer une partie » qui lance le jeu dans ce mode et sauve
  l'enregistrement là où le banc le reprend (aujourd'hui : `port.py --record <nom>` en ligne de commande).
- Une PR vers le moteur pour l'option, une fois la façon de couper les améliorations définie par jeu.

### Critères de réussite (21/12)

Une étape n'est déclarée finie que lorsque son critère est atteint et vérifié.

- **Remontée automatique finie** : partie d'un écart de combat, elle arrive seule au calcul en cause, sans aucun
  lancement à la main hormis le point de départ et sans que la file se vide ; vrai sur partie3 et sur partie4.
- **Correction du moteur (arrondis) réussie** : les écarts de 1424 et 1468 (partie3) disparaissent sans aucune
  tolérance ; les images restent identiques à PCSX2 ; aucun nouvel écart n'apparaît plus tôt ; pas de ralentissement
  visible du jeu.
- **Points de sauvegarde après une attente de phase corrigés** : une reprise à 1420 retrouve le même écart à 1424,
  sans place perdue (A087) ; les étapes d'une remontée repartent de moins de 30 frames avant leur cible.
- **Banc 1.0** : définition à fixer ensemble.

### Avancement (mis à jour le 22/12/2026, 3h15)

Estimations revues à la baisse le 22/12 : les chiffres du 20/12 étaient trop optimistes (aucun combat ne passe sans
écart ; plusieurs défauts du banc trouvés le 21/12).

```
Partie A — Mode Arcade
A0   Menus frame par frame                              ██████████ 100 %
A1   Un combat entier sans écart                        ██████░░░░  60 %   (écart de caméra : calcul différent dans 0x1e3d18 à 1353, partie4 ; trace en cours)
A1b  Remontée automatique (--cause)                     ███████░░░  75 %   (sans limite d'étapes ni filtre depuis le 21/12 ; à prouver seule de bout en bout)
A1b2 Recalage au changement de phase (remontée)         ██░░░░░░░░  20 %   (défaut connu : perte de place à 1292, partie3 ; cause pas trouvée)
A1c  Remontée : registres dans la trace                 ████████░░  80 %   (FPU, VU0, écritures après un saut ; calcul vérifié par le banc)
A1d  Remontée : scratchpad comparé des deux côtés       ███████░░░  70 %   (appariement corrigé le 22/12, à valider)
A1e  Remontée : timing au-delà du 1er événement         ████████░░  80 %
A1f  Remontée : programmes propres de la VU0 / VU1      ░░░░░░░░░░   0 %
A2   Deux combats d'affilée                             █████░░░░░  50 %
A3   Parcours Arcade complet                            ░░░░░░░░░░   0 %
A4   Cas particuliers                                   ░░░░░░░░░░   0 %

Partie B — Autres modes
B1   Versus contre l'ordinateur                         ░░░░░░░░░░   0 %
B2   Tales of Souls                                     ░░░░░░░░░░   0 %
B3   Chronicles of the Sword                            ░░░░░░░░░░   0 %
B4   Autres modes                                       ░░░░░░░░░░   0 %

Partie C — Outil rapide et propre
C1   Sauvegardes d'état                                 ██████████ 100 %
C1b  Paliers, reprise auto                              █████████░  90 %   (vérification systématique après reprise à faire)
C2   Nettoyage                                          ███░░░░░░░  30 %
C3   Réglages automatiques                              ██░░░░░░░░  20 %
C4   Rapport HTML                                       █░░░░░░░░░  10 %
C5   Optimisation (vitesse)                             ██████████ 100 %
C5b  PCSX2 du banc (dépôt pcsx2-bench)                  ██████████ 100 %
C6   Mode rapide                                        █████████░  92 %
C7   Orchestrateur + conteneur + interface graphique    ░░░░░░░░░░   0 %
C8   Corrections proposées et testées seules            ░░░░░░░░░░   0 %

Partie D — Autres jeux
D1   state.txt trouvé seul                              █░░░░░░░░░   5 %
D2   Steambot Chronicles                                █░░░░░░░░░   5 %

Partie E — Idées pour après
E1–E12                                                  ░░░░░░░░░░   0 %
E13  Tout le périmètre                                  █████░░░░░  50 %
E14  Robot de jeu                                       ░░░░░░░░░░   0 %
E16  Captures du portage à la frame exacte              (inchangé)
E17  Enregistrer une partie pour le banc                ░░░░░░░░░░   0 %

Partie F — Moteur
F1   Programme de test d'arrondi sur PS2 (PR #370)      ██████████ 100 %   (fusionnée)
F2   Arrondi vers 0 par défaut (FPU, VU0)               █████████░  90 %   (fait, testé, vitesse mesurée (+2 %) ; reste la PR)

Partie N — Netplay
N1   Déterminisme sur un autre PC                       █████████░  90 %

Partie M — Support de mods (après A3)
M1   Étude de R-AE                                      ░░░░░░░░░░   0 %
```

Ordre (22/12, 3h20, validé par Harry) — à suivre dans cet ordre, sans en changer :
1. Trace de la fonction 0x1e3d18 à 1353 (partie4) : l'opération qui calcule la caméra autrement (en cours).
2. Test du changement de phase (A147, partie3, fenêtre courte) : la cause de la perte de place à 1292.
3. Correction du banc au changement de phase.
4. Vérification automatique de chaque point de reprise juste après la reprise (mémoire, menus, phase).
5. Relancer seulement le point de départ de partie4 (--cause 4d9940@1405) : la remontée doit aller seule jusqu'à
   l'origine.
6. Corriger dans le moteur l'erreur de calcul de la caméra trouvée en 1.
7. Relancer partie3 et partie4, puis traiter l'écart suivant, un à la fois.
Les PR (arrondi vers 0, corrections du moteur) viennent après, une fois partie3 et partie4 passées et la remontée
validée.

Suivi (22/12, 3h40) :
- Étape 1 : la trace de 0x1e3d18 n'a pas abouti : la passe stricte s'est arrêtée à 1351 sur 0x4f2eec, un mot que la
  remontée avait déjà reconnu comme un écart de timing. Corrigé : les mots reconnus comme timing sont gardés
  (`games/<jeu>/timing_words.txt`), donnés et listés dans les passes de remontée, sans arrêt. Trace relancée.
- Étape 2 : A147 (fenêtre de copies après 1292) se perd quand même à 1294 : les copies à chaque frame ne sont pas la
  cause. La cause : à 1292, la phase change d'un côté seulement, et la passe donne au même moment 78 mots du portage à
  PCSX2, qui se retrouve avec un état de phase à moitié celui du portage et attend ensuite 900 frames une phase qu'il
  n'atteint jamais. La passe normale (A141), elle, avait trouvé PCSX2 deux frames en avance et l'avait attendu.
- Étape 3 : correction : à la frame où une phase change d'un seul côté, rien n'est donné ; la comparaison reprend à la
  frame suivante (attente ou rattrapage, puis les écarts donnés comme avant). Test : A152.
- Étape 3 validée (A152) : partie3 passe 1292-1294 sans l'attente de 900 frames (« 91 mots non donnés à cette
  frame », puis PCSX2 attendu 2 frames comme dans la passe normale) ; la remontée continue jusqu'à 1303.
- Étape 1 : la trace de 0x1e3d18 ne contient aucune opération flottante : 0x4d9980 y est écrit par un `sq` (0x1e3dd8)
  de 16 octets tout juste lus par un `lq` (0x1e3dd0) : une copie, pas un calcul. La remontée concluait à tort « autre
  valeur à partir des mêmes entrées ». Corrigé : une valeur écrite telle qu'elle a été lue est suivie jusqu'à sa source.
  Même cas probable dans partie3 (0x102fd0 à 1303).
- Étape 4 : à la reprise, un point de reprise dont la mémoire n'est pas celle sauvée, ou dont un mot de phase n'est
  pas celui du portage, est jeté aussitôt et le test refait.
- Étape 5 : A153 (partie4, `--cause 4d9940@1405` seul) lancé.
- Étape 5, suite (6h05) : la remontée d'A153 s'est éparpillée en branches et en comparaisons du scratchpad inutiles.
  Défauts corrigés : (a) une entrée écrite par une copie DMA et non par une fonction arrêtait la remontée : elle a
  maintenant son étape à elle ; (b) un mot de timing n'est plus remonté en premier ; (c) surtout, la fenêtre
  cherchait la toute première frame où le mot différait, alors qu'un mot qui diffère puis redevient identique (0x4c0b90 :
  différent à 1348-1350, identique à 1351-1353, différent ensuite) doit être pris au début de la série d'écarts qui
  atteint la frame demandée. Les étapes périmées ont été retirées de la file et seul le point de départ est relancé
  (A154).
- Étape 5, A154 (7h00) : la remontée, seule, arrive à 0x102fd0 à 1405 (« autre valeur à partir des mêmes entrées »)
  et lance elle-même la trace de la fonction. Vérifié dans la trace : les 7983 opérations de la FPU suivent la console
  (produit coupé vers zéro, puis addition) — les 4 « ni l'un ni l'autre » étaient une erreur du banc pour un `madd`
  dont l'ACC vaut 0, corrigée ; les opérations du VU0 qui écrivent l'ACC (VMULA, VMSUBA) : 489 champs sur 489 comme la
  console ; le VMADD qui donne 0x4d9940 : PCSX2 = le calcul de la console sur ses propres entrées (bf748a89). La
  fonction calcule donc comme le moteur : l'écart vient de ses entrées dans cette passe (14 déjà différentes), et la
  conclusion « mêmes entrées » d'une autre passe venait de mots réécrits plus tard dans la frame. Corrigé : les lectures
  de PCSX2 sont mises en face de celles du portage à partir de la première écriture de la frame.
- Vitesse (profils 1300-1900 de partie4) : arrondi vers 0 11,2 s, arrondi au plus proche 10,0 s ; deux fonctions du
  jeu (0x101058, 0x101d78) deux fois plus longues : la multiplication calculait les deux arrondis à chaque fois.
  Corrigé (6091e09) ; nouvelle mesure, deux passes de chaque (A156, A157), puis la remontée relancée (A158).
- Vitesse, suite : A156/A157 toujours +20 % (8 830 échantillons de calcul contre 7 350) : les calculs du VU0 changeaient
  le mode d'arrondi du processeur (MXCSR) à chaque opération. Corrigé sans aucune écriture de MXCSR : le résultat arrondi
  au plus proche, puis reculé d'un cran vers zéro quand l'arrondi s'est éloigné de zéro (produit exact en double,
  erreur exacte de la somme par two-sum) ; identique au bit près sur 2 millions de cas VU0, 4 millions de sommes et
  20 millions de produits. Mesure A160 (deux passes de chaque, alternées) : arrondi vers zéro 7 408 et 7 328, au plus
  proche 7 199 et 7 275 : environ +2 %, dans le bruit des mesures.

Suivi (22/12, de 9h à 15h) :
- A165 (partie4, compteur 0x46ee90 donné) : l'écart d'un chiffre de la caméra à 1405 reste ; le décalage du cycle de
  3 frames expliquait l'écart de 0x4c0b90, pas celui-là.
- Vérification du calcul du portage, faite par le banc (`arith_check.py`, `arith_check.cpp`) : chaque opération de la
  FPU et du VU0 relevée dans la trace de PCSX2 est refaite avec le code du moteur (compilé dans la VM contre le moteur
  du portage) et comparée au résultat de PCSX2. 0x102fd0 (partie4 et partie3) : 8 788 et 8 009 résultats, aucun écart.
  Contrôle : avec l'arrondi au plus proche forcé, 3 220 écarts trouvés.
- Registres : la valeur passée par registre est comparée des deux côtés, y compris pour une écriture placée juste après
  un saut (que la trace de PCSX2 ne relève pas) ; seuls les registres que la fonction lit sont comparés (une première
  version a pris f16, inutilisé par 0x102fd0, pour une entrée : fausse piste retirée). Si les entrées en mémoire sont
  les mêmes et qu'un registre lu diffère, la remontée passe d'elle-même au code de l'appelant avant l'appel.
- Manettes (partie3) : PCSX2 lisait aux frames 1277-1287 les appuis de 1214-1224 (63 frames plus tôt) : la table de
  64 cases n'était réécrite que sur 3 cases de part et d'autre. Elle est maintenant réécrite en entier ; B-A167 :
  0 mauvaise lecture sur 152 (11 avant), partie3 passe de 26 à 11 écarts.
- Compteurs trouvés par le banc : un mot n'est gardé comme compteur que si le donner ne fait apparaître aucun autre
  écart (sinon c'est une valeur du jeu, suivie comme un écart). Option `--without-timer` pour un test.
- Passes non identiques : les passes avec surveillance de toute la mémoire de PCSX2 jouaient une autre partie (14
  entrées différentes au lieu de 0). Tests : deux passes identiques sans surveillance, identiques (A170, A171) ; avec la
  trace seule, identique (A172) ; avec la surveillance des lectures, écart dès la frame de sa mise en route (A173) ; sans
  MTVU, pareil (A178, A179) ; petite zone surveillée, identique (A181) ; toute la mémoire sans les minuteries, écart
  (A180). Cause : surveiller toute la mémoire rend PCSX2 lent (plusieurs secondes par frame) ; après une frame laissée
  passer, le banc n'attendait que 3 s, puis laissait PCSX2 tourner seul : des frames en trop, le mot 0x4f2eec (frame en
  retard) passé à -1. Corrigé : la frame est attendue jusqu'à ce que PCSX2 soit de nouveau tenu, si long soit-il.
  A182 (partie3) et A183 (partie4), avec toute la mémoire surveillée : identiques aux passes normales.
- Deux changements de PCSX2 du banc faits en cherchant (bench-pine d27bce9 : les surveillances vérifiées dans les
  blocs sans les couper ; 6854c13 : posées et retirées sans pause du jeu) : ce n'était pas la cause, ils sont gardés
  (aucun effet sur les passes normales).
- Conséquence : les conclusions tirées des étapes avec surveillance sont annulées ; la remontée est relancée depuis ses
  points de départ (A184 : partie4 `--cause 4d9940@1405` ; B-A185 : partie3 `--cause 4d9948@1303`).
- Reste connu : un registre différent n'est suivi que jusqu'à l'appelant direct ; le résultat d'une instruction placée
  juste après un saut n'est pas dans la trace de PCSX2.

Suivi (22/12, de 15h à 21h) :
- Surveillance de PCSX2 : n'est plus compilée que pour les fonctions surveillées (bench-pine ed85414) ; vérifié :
  relevés identiques ligne pour ligne avec l'ancienne version (1 840 lignes ; seuls diffèrent un pointeur du tas et le
  décalage des numéros de frame dû au point de reprise), écarts identiques.
- Surveillances et traces posées 3 frames avant la frame demandée (et non plus 50 frames avant, faute d'un arrêt du
  mode rapide) : relevés de quelques centaines de Ko au lieu de 6,6 Go.
- Trace de PCSX2 : l'instruction placée juste après un saut (l'emplacement de délai) est maintenant relevée
  (bench-pine 20302f5, ligne finie par « ds ») : l'écriture de la caméra (le `sqc2` après `jr ra` de 0x102fd0) est
  retrouvée exactement, au lieu d'un appel deviné par ses registres (la piste « f12 différent » de partie3 venait de
  cette devinette ; une devinette n'est plus suivie). Vérification du calcul étendue au VMADD.
- 0x102fd0 (partie4 à 1405, partie3 à 1303) : aucun registre d'entrée différent, calcul du portage identique à PCSX2
  sur les opérandes de PCSX2 (9 153 et 8 425 résultats). L'écart d'un chiffre vient d'une entrée réécrite plus tôt dans
  la même frame : partie4, 0x4d9950 lu bf74e2bf / bf74e2be ; partie3, l'ordre des lectures diffère juste avant
  (PCSX2 lit 0x4d782f, le portage 0x4f2ee8 : un autre chemin dans le code).
- Compteurs : la remontée avait gardé 5 « compteurs » pour le même mot (0x4c0b90 à 1398 : 0x46ee90, 0x5bc7b8,
  0x473380, 0x473dbc, 0x4d5a60), sans faire disparaître l'écart de caméra. Corrigé : plus de second compteur pour un
  mot qu'un compteur gardé rend déjà identique. A196 (partie4 sans ces 5 compteurs) : écarts identiques à la passe
  avec eux : ils ne changent rien à la comparaison normale. Proposition en attente de validation : ne garder que
  0x46ee90.
- Défauts corrigés au passage : plantage de la comparaison des registres (champ ajouté), écriture de 8 ou 16 octets
  non retrouvée dans le relevé de PCSX2 (partie3), racine carrée en emplacement de délai prise pour un calcul faux,
  étapes refaites quand les vérifications de la trace changent.

Suivi (22/12, soir) :
- A197 (partie4, 0x4d9950 à 1405, lectures surveillées) : la fonction 0x1e3f84 lit, au même endroit, une valeur
  différente : PCSX2 0x4c4b90 = bf748164, le portage 0x4c0b90 = bf7437c7. Les deux adresses sont le même objet placé
  ailleurs dans le tas de chaque côté (décalage 0x4000, déjà vu) : ce n'est pas un autre tampon ; la valeur lue diffère,
  et la remontée la suit déjà (0x4c0b90 ← scratchpad 0x700021a0 ← cycle de 3 frames, PCSX2 une frame après le
  portage). La cause de ce décalage de cycle reste à trouver.
- `timing_words.txt` vidé : ses 4 mots avaient été classés pendant que la surveillance faussait PCSX2 ; un mot qui
  n'est pas différent à sa frame n'est plus jamais classé comme écart de timing.

Suivi (nuit du 22 au 23/12) :
- A199 (partie4, 0x4c0b90 à 1398, sans les 5 compteurs du cycle) : 0x4c0b90 diffère dès 1389 ; il est recopié du
  scratchpad (0x700021a0), où 0x1c56ac écrit d'autres valeurs (PCSX2 3ab7d8c0, le portage 3abaa9c0) : un calcul à
  partir d'entrées différentes, pas seulement un décalage de rythme.
- Banc : un écart d'écriture dans le scratchpad est maintenant suivi jusqu'à sa fonction (étape `0-cause-writer`) :
  les mots qu'elle lit déjà différents (`--trace-fn`) et ses opérations (trace de PCSX2, vérification du calcul).
  Premier essai, 0x1c56ac à 1389 : 11 264 résultats VU0 identiques à PCSX2, aucune des 18 lectures en mémoire
  principale différente : ses entrées sont dans le scratchpad lui-même (chargées par `lqc2`).
- Limite trouvée : la surveillance des lectures du portage ne donne pas la valeur des lectures du scratchpad (et pas du
  tout celles de 128 bits) ; celle de PCSX2 ne couvre que la mémoire principale. À ajouter des deux côtés pour suivre
  les entrées de 0x1c56ac (les autres écrivains du scratchpad à cette frame : 0x10d588, 0x13b408, 0x141574, 0x1c16c8,
  0x1c5960).

Suivi (23/12, matin) :
- A205 (partie4) : la caméra 0x4bcad0 diffère dès 981, au changement d'écran ; juste avant, PCSX2 a 0 et le portage
  déjà une valeur. A206 (compteur 0x8966a0 à 1177) remonte au même endroit.
- Banc, trois défauts corrigés :
  1. le nettoyage effaçait les copies mémoire du portage demandées par `--dumps` (l'étape `0-cause-writer` ne pouvait
     pas lire les entrées de la fonction) ; ces copies sont maintenant gardées ;
  2. l'étape scratchpad prenait les écritures de PCSX2 au compteur de frames du jeu (1812) au lieu de la vsync de
     PCSX2 (1910), soit un autre moment du jeu. Les conclusions des étapes scratchpad précédentes (chaîne de 1389 :
     0x700021a0 vers 0x1c56ac, 0x700004e0 vers 0x102fa0) sont annulées et refaites (A211, A212) ;
  3. les écritures 128 bits de PCSX2 n'étaient lues que sur leur premier mot. L'étape suit maintenant l'écriture qui a
     laissé la valeur réellement lue (`--spr-value`), et non plus l'ordre des écritures.
- A210 (0x700000c4 à 981) : la valeur du portage (3f3781a2) est écrite par PCSX2, avec la même fonction 0x102fa0,
  33 vsyncs plus tard (1943). Au changement d'écran, le portage a donc une trentaine d'images d'avance.
- Les branches suivantes (0x4f8abc, 0x4f8ab0, 0x8a0c50, 0x8a0c54, vers 978-981) s'arrêtent toutes sur un mot
  posé d'un seul côté (PCSX2 encore à 0) : la même avance du portage au chargement.

Suivi (23/12, après-midi) :
- Moteur (branche `bench`) : `rsqrt.s` coupé vers zéro (racine puis division), comme PCSX2 ; `div.s` et `sqrt.s`
  restent au plus proche (PCSX2 : réglage FPUDivFPCR et racine forcée au plus proche). `PS2X_FPU_RSQRT=nearest` pour
  l'ancien arrondi. Vérifié par A218 : 0 opération différente à 1389 sur 89 785 résultats. Un essai avec `div.s` coupé
  aussi avait fait apparaître un écart à 1276 : annulé.
- Banc, plus aucune tolérance (choix de Harry) : `timing_words.txt` et `auto_timers.txt` vidés et plus jamais écrits ;
  les compteurs de temps de `state.txt` ne sont plus recopiés du portage dans PCSX2. Un compteur ou un mot décalé dans le
  temps est suivi par l'étape `--cause-when` : quand chaque côté a posé la valeur, où le décalage a commencé (sur tout
  l'historique du mot, et non plus une frame en arrière à chaque étape), puis la fonction du portage qui l'a écrit.
- Constat : à 1383, le portage écrit 0x4750f8 (fonction 0x1479b8) une vsync avant PCSX2 (même valeur, même fonction) :
  le décalage d'une frame.

Suivi (23/12, soir) :
- `--cause-when` corrigé deux fois : valeurs du portage lues d'après la taille de l'écriture (le journal les écrit sans
  zéros de tête) ; décalage compté sur les copies mémoire comparées (une écriture de PCSX2 à la vsync V n'est visible
  que dans la copie de V + 1). Les mots suivis (0x474c24 à 1381, 0x4750ec à 1338) : même valeur, même fonction, une
  frame plus tard dans PCSX2 ; 0x4750f8 à 1384 : deux frames.
- Banc : un seul mot suivi par bloc de mots voisins (les champs d'un même objet menaient tous à la même étape) ; la
  limite de 4 mots suivis par étape retirée.
- `phasestate` (state.txt : caméra 0x46e980, combattants 0x4b5000) est encore une recopie du portage dans PCSX2 au
  début du combat, sans les pointeurs : à retirer comme les autres tolérances. Partie4 rejouée sans elle (copies de
  940 à 1340).
- Constat sur ces copies : le compteur de vsyncs 0x473e10 avance de 289 dans PCSX2 pour 240 frames du portage
  (1100 à 1340, en plein combat), de 285 pour 156 (944 à 1100, chargement et intro). Le portage fait toujours une
  vsync par frame ; dans PCSX2, une frame du jeu sur cinq environ en dure deux. Le compteur de frames du jeu 0x473dbc
  diffère de 1 à 1100 et à 1340, et le pointeur de double tampon 0x46ee90 change de parité d'une copie à l'autre.
  Piste : les écarts d'une frame viennent des frames qui durent deux vsyncs dans PCSX2 et une seule dans le portage.
- Lecteurs du compteur de vsyncs 0x473e10 (PCSX2, combat, frames 2305 à 2350) : une boucle d'attente (0x12e800) et,
  une fois par frame, 0x12d030, 0x12e368, 0x12fbf8, 0x23d62c, 0x3770c4 / 0x377284 et 0x14515c, appelée depuis 0x147c64,
  c'est-à-dire depuis la fonction 0x1479b8 qui écrit les mots décalés (0x4750e0 à 0x4750f8). Le jeu lit donc le compteur
  de vsyncs là où naissent les écarts d'une frame.
- Banc : PCSX2 (bench-56aa609) n'écrit plus qu'une ligne pour une lecture répétée à l'identique par la même instruction
  dans une frame (le journal faisait 1,2 Go à cause de la boucle d'attente) ; le banc la redéveloppe à la lecture.
- `phasestate` n'est plus recopié par défaut (`--phasestate` pour un test).

Suivi (nuit du 23 au 24/12) :
- Banc : une remontée qui reprend le même mot quelques frames plus tôt (les mots lus par le gestionnaire de vsyncs
  0x12e1c0, à 1197, 1194, 1193…) passe à `--cause-history` : le mot dans les deux mémoires toutes les 30 frames depuis
  le début, la première copie où il diffère, puis sa cause dans les 30 frames d'avant.
- Origine trouvée (partie4, `0-cause-history-473e10`) : le compteur de vsyncs 0x473e10 diffère dès la première copie
  (frame 60 : PCSX2 0x29, portage 0x38). Pendant les menus il avance de 30 des deux côtés toutes les 30 frames ; à
  chaque chargement, PCSX2 compte des vsyncs en plus (frame 120 : +0xc1 au lieu de 30 ; de 780 à 870, chargement du
  stage : +0x172, +0x298, +0x150), le portage aucune. En combat, une frame du jeu sur cinq environ dure deux vsyncs
  dans PCSX2, une seule dans le portage. Le jeu lit ce compteur à chaque frame (dont 0x14515c, appelée par 0x1479b8,
  qui écrit les mots décalés d'une frame) : les écarts d'une frame en viennent.
- Décision à prendre (Harry) : faire compter au portage les vsyncs des chargements et des frames lentes comme la PS2
  (PCSX2), ou admettre ces écarts de temps. En attendant, les étapes de remontée qui en découlent sont suspendues ;
  A219 et A220 (partie4 et partie3 complètes) tournent.
- A219 (partie4, `rsqrt.s` corrigé, sans aucune recopie) : premiers écarts inchangés (1276 0x4ba418, 1393 0x4bc124,
  1405 0x4d9940 à une unité près) ; 3 272 écarts en tout (31 avant : les compteurs et `phasestate` ne sont plus
  recopiés). A220 (partie3) : premier écart à 1060, début du combat, 464 mots de l'état des combattants (ce que
  `phasestate` recopiait).
- A223 (test : compteur de vsyncs recopié du portage) : non concluant, le banc ne le recopie qu'à partir du premier
  écart (1276), longtemps après les chargements qui l'ont fait diverger. La seule vérification valable est dans le
  moteur : faire compter au portage les vsyncs des chargements. Décision de Harry attendue.

Suivi (24/12, nuit) :
- A224 (partie4 sans « une vsync par frame », `--field-per-frame`) : mêmes écarts avec les mêmes valeurs (0x4bc124,
  0x4d9940 à une unité près), environ 5 frames plus tôt dans la numérotation du portage, et un écart de plus à 1233
  (124 mots) : ce réglage n'est pas la cause. A225 (sans ce réglage, PCSX2 sans accélération, `EECycleRate=0`) :
  exactement les mêmes écarts. Compteur de vsyncs 0x473e10 de 1100 à 1340 : PCSX2 +287 vsyncs (+289 avec
  `EECycleRate=1`), le portage sans « une vsync par frame » +243 pour 240 frames. Le modèle de temps du moteur ne fait
  presque aucune frame lente là où PCSX2 en fait une sur cinq : les réglages du banc ne sont pas en cause, c'est le
  temps de calcul que le moteur prête à chaque frame qui diffère de celui de PCSX2.
- A226 : remontée de l'écart d'une unité de 0x4d9940 à 1405, pour chercher une autre opération qui calcule autrement
  que PCSX2. Si A225 et A226 ne trouvent rien côté banc : le moteur comptera les vsyncs des chargements et des frames
  lentes comme PCSX2 (accord de Harry), derrière une option qui garde le mode actuel.
- Moteur : branche `bench` mise à jour avec le projet d'origine (0.7.100, 29 commits ; un conflit d'`#include` réglé).
  A227 recompile, A228 vérifie partie4 jusqu'à 1410 (premiers écarts attendus identiques à A219).

Modèle de temps du moteur (préparation, 24/12) :
- BozoEngine compte le temps de calcul seulement aux sauts : 32 cycles par saut arrière (une boucle), 8 par appel ou
  sortie de fonction (`kBackwardCycles`, `kLeaveCycles`, recompiler/src/emitter.h). Le code entre deux sauts ne compte
  rien.
- PCSX2 compte chaque instruction : `opcode.cycles` de sa table des instructions, × (2 − le bit BPE de Config), en
  huitièmes, puis mis à l'échelle à la fin du bloc (`scaleblockcycles`, `EECycleRate`). Les blocs de PCSX2 sont plus
  lourds : d'où ses frames lentes (une sur cinq environ en combat) que le portage n'a pas.
- Piste : le recompilateur additionne pour chaque bloc le coût de ses instructions selon la même table que PCSX2, et le
  charge à la sortie du bloc, derrière une option. À vérifier ensuite : les autres attentes que PCSX2 compte (accès
  mémoire, transferts DMA, VU0).
- Fait (24/12, moteur `bench`, ddd3214) : `PS2X_CONSOLE_TIMING=1` ; chaque bloc charge le coût de PCSX2 de ses
  instructions (table reprise de PCSX2, en huitièmes, ×2 sauf `PS2X_CONSOLE_TIMING_DIE=1`), les charges forfaitaires
  (32, 8, et 8 au lancement par le dispatcher) passent à 0. A229 compile ; A230 (option désactivée) donne exactement
  les écarts d'A228 (avant le changement). A231 (option activée, PCSX2 `EECycleRate=0`, sans « une vsync par frame ») :
  mêmes écarts, 3 frames plus tôt ; compteur de vsyncs de 1100 à 1340 : portage +242, PCSX2 +285. Le coût des
  instructions seul n'explique pas les frames lentes de PCSX2 : son temps en plus vient d'ailleurs (attentes des
  transferts vers VU1 et le GS, que le moteur fait instantanément ; fonctions de bibliothèque exécutées en natif, sans
  coût). A232 (variante DIE=1, coût moitié moindre) arrêté : il ne pouvait pas en montrer plus.
- Suite : mesurer dans PCSX2 ce qui remplit ses frames (cycles de l'EE exécutés, attentes) avant d'aller plus loin.
- Liste des causes possibles du temps qui manque au portage (PCSX2 : +285 vsyncs de 1100 à 1340, le portage +242
  avec l'option) :
  - [x] le coût de chaque instruction de l'EE (table de PCSX2) : fait (A231), +2 vsyncs seulement ;
  - [x] les réglages du banc : « une vsync par frame » (A224) et l'accélération de PCSX2 (A225) : pas en cause ;
  - [ ] les attentes de l'EE pendant les envois au processeur graphique (DMA vers VIF1/GIF, VU1, GS), instantanés dans
    le moteur ;
  - [ ] les fonctions de bibliothèque exécutées en natif par le moteur, sans coût ;
  - [ ] le temps des accès mémoire (PCSX2 ne le compte que par sa table : à vérifier) ;
  - [ ] les lectures du disque (le moteur charge 114 400 cycles par secteur ; PCSX2 avec `fastCDVD`) ;
  - [ ] l'IOP (son, manettes) et ses échanges avec l'EE (SIF).
  A234 (temps de travail et d'attente de l'EE à chaque vsync, des deux côtés) dit lesquelles regarder d'abord.
- Suivi 24/12 matin :
  - A234 : inexploitable (l'attente n'était repérée d'aucun côté). PCSX2 repère maintenant la boucle d'attente du
    noyau par son adresse physique ; le portage écrit les cycles de chaque frame (`PS2X_CYCLE_LOG`).
  - A236 : en combat, l'EE de PCSX2 n'est jamais dans la boucle d'attente du noyau : il tourne toute la vsync. Le jeu
    attend donc dans ses propres boucles (le budget de frame sur les lignes et l'horloge de frame, l'attente du FINISH du
    GS), et le temps « occupé » de PCSX2 ne sépare pas le travail de l'attente.
  - A237 (option de banc `PS2X_SYNCV_WAIT` : `sceGsSyncV` attend la vblank) : aucun effet, +242 vsyncs comme sans elle
    (PCSX2 +286). Le jeu n'appelle `sceGsSyncV` que 3 fois, au démarrage : il se cale sur ses propres boucles, que le
    portage remplace par `sc3_clock.cpp` (lignes, horloge de frame) et dont il retire les attentes du GS
    (`sc3_patches.txt`, « Main loop: FINISH timeout, budget wait »). Piste écartée.
  - A238 (temps de PCSX2 par endroit du programme, combat) : l'EE de PCSX2 passe environ 80 % de chaque vsync dans la
    boucle de budget de frame du jeu (0x12e6c0-0x12e810, qui lit l'horloge de frame T0 et les lignes T3 par 0x148180) ;
    le travail du jeu tient en environ 1 M de cycles par vsync. Les frames à deux vsyncs ne viennent donc pas d'un
    travail trop long mais du réglage du jeu sur ses propres horloges : il attend que l'horloge de frame atteigne 94 %
    de son budget (0x473e06), puis un nombre de lignes depuis la vblank.
  - Écart trouvé dans les copies de mémoire (1100 et 1340, constants) : le budget de frame 0x473e06 vaut 9676 dans PCSX2
    et 9742 dans le portage ; la mesure de démarrage 0x473e30 (horloge de frame sur 256 lignes, 0x12d6c0-0x12d7c0)
    vaut 0x8d9a6 dans PCSX2 et 0x8e904 dans le portage. L'étalonnage de démarrage du jeu ne donne pas le même résultat :
    les lectures de T0 et T3 sont remplacées dans le portage par `sc3_clock.cpp` (port), le moteur n'y est pour rien.
    Liste : les attentes du processeur graphique et les autres points ne sont plus la première piste.
  - A239 : `--cause-history 473e30@120` : 0x473e30 diffère dès la première copie (frame 60 ; PCSX2 0x8d9a6, portage
    0x8e904), étape suivante mise en file seule (`0-cause-first-473e30-60`).
  - Lecture du code : le budget 0x473e06 vaut 0x473e30 × (1/59,94) (0x13c990, 0x12d7c0) ; 0x473e30 est la mesure de
    l'horloge T0 (BUSCLK/256, 576 000 Hz en théorie) sur 256 lignes, ramenée à la seconde. PCSX2 : 580 006, soit
    576 000 × 1,0070 (le rapport des lignes PAL et NTSC : mesure faite en PAL 50 Hz au démarrage, formule NTSC) ;
    portage : 584 964, soit 0,85 % de plus que PCSX2. La ligne ou l'horloge de frame du portage, au démarrage en PAL,
    n'a pas la durée de PCSX2 (`sc3_clock.cpp` : `lines()`, `frameClock()`, et leur charge à chaque lecture répétée).
  - A240/A241 : le mot haut de l'horloge 0x46ea48 n'est jamais incrémenté dans le portage (piste du compteur de tours
    écartée) ; 0x47684c (la mesure, avant 0x473e30) est écrit par 0x12d774 : 0x11d208 puis 0x8e904.
  - A243 (journal `SC3_CLOCK_LOG` dans `sc3_clock.cpp`, branche `bench` du jeu) : l'étalonnage du démarrage lit 9501
    ticks d'horloge de frame pour 256 lignes, quand 256 lignes PAL en font 9437 (PCSX2 en mesure environ autant).
    Cause : une lecture des lignes (ou de l'horloge) qui trouve le compte inchangé charge une ligne entière à partir
    du moment de la lecture, au lieu d'aller au début de la ligne suivante ; chaque ligne attendue coûte alors en plus
    les instructions de la boucle (environ 130 cycles), soit 0,7 % sur la mesure, d'où le budget 9742 au lieu de 9676.
  - Correction (branche `bench` du jeu, 971c9c5, `sc3_clock.cpp`) : la lecture inchangée va au début de la ligne (ou
    du tick) suivant. A244 compile ; A245 (portage normal) et A246 (avec le modèle de temps) vérifient : budget
    0x473e06 = 9676 attendu, compteur de vsyncs de 1100 à 1340 (PCSX2 +286), et le nombre d'écarts. À proposer au
    portage seulement après accord de Harry.
  - A245 (correction de l'horloge, portage normal) : l'étalonnage est corrigé (budget 9675, PCSX2 9676 ; mesure
    0x8d969, PCSX2 0x8d9a6), mais le compteur de vsyncs ne bouge pas : de 1100 à 1340, portage +244, PCSX2 +290 ;
    les écarts commencent toujours à 1276. Le budget n'était donc pas la cause des vsyncs en moins.
  - Nouvel indice (A236, relu) : sur ces 240 frames, le noyau du moteur a déclenché 311 vblanks, mais le gestionnaire
    de vblank du jeu (0x12fbf8, qui incrémente 0x473e10) n'a compté que +242. Le portage passe donc plus de temps que
    PCSX2 (311 trames contre 290) et en perd 69 en route. A247 compare, vblank par vblank, celles du noyau et les
    incréments du jeu.
  - Correction de l'horloge (lecture inchangée → début de la ligne suivante) : même défaut dans le moteur pour les
    timers T0 à T3 (`runtime/libs/io.cpp`, une période entière chargée), décrit ainsi dans la spec du moteur
    (`calllog.md` §2). PR possible plus tard, avec les trois mesures de performance et sans casser les journaux de
    référence.
  - A246 (correction de l'horloge et modèle de temps) : mêmes 17 écarts qu'A245, premier à 1276.
  - A247 (vblanks du noyau et incréments de 0x473e10, frame par frame) : en combat, 1 vblank donne 1 incrément, comme
    dans PCSX2. Les 64 vblanks perdues sont toutes dans le chargement de 1224 à 1231 : des frames de 59, 105 et
    118 M de cycles, 12 à 24 vblanks du noyau chacune, 1 ou 2 incréments seulement. Le décalage du compteur vient donc
    de ce chargement, pas du rythme du combat. A249 : l'interruption vblank (cause 2) est-elle masquée par le jeu
    pendant ce chargement (vblanks fusionnées dans `Kernel::irq`) ?
  - A249 (journal des interruptions) : aucune vblank masquée. Correction de lecture : 0x473e10 n'est pas un compteur
    de vblanks mais de tours de la boucle principale du jeu (incrémenté par 0x12fbd0, appelée par la boucle de combat
    0x12eaa0 et par la boucle de chargement 0x12ddac). Au chargement de 1224 à 1231, le portage avance d'un coup de 12 à
    24 trames (58 M de cycles à la même date : la lecture du disque est synchrone), donc le jeu fait peu de tours, alors
    que dans PCSX2 la lecture prend du temps pendant que la boucle de chargement continue de tourner. Les +44 « vsyncs »
    de PCSX2 sont ces tours. Ce point était déjà connu (`PS2X_CD_TIMED`, mis de côté le 15/12 à cause de
    l'enregistrement à recaler) : A250 le rejoue avec l'option.
  - A250 (`PS2X_CD_TIMED=1`, sans recalage) : plus aucune frame du portage au-delà de 6 M de cycles (le chargement ne
    saute plus de trames), mais l'enregistrement ne suit plus : appuis non pris, 231 écarts dès 1219 (comme le 15/12).
    A251 recale `partie4` en `partie4-cd` (`--retime`), A252 compare avec l'option jusqu'à 1400.
- A252 (`partie4-cd` recalée, `PS2X_CD_TIMED=1`) : les écrans et les appuis suivent (2 appuis du combat à l'heure) ;
  111 écarts dès 1314, 9 frames après le début du combat (1305) : les compteurs des deux combattants ont une unité de
  moins dans PCSX2 (7 contre 8), PCSX2 a une frame de jeu de retard. A254 (même chose sans donner le hasard) : les mêmes
  111 écarts ; le hasard diffère de 663 mots dès le premier appui (frame 466) et ne se rejoint jamais : sa graine vient
  du compteur de lignes lu au démarrage (0x12d5e4, `Lines` dans le portage), une valeur de temps ; le banc le donne donc
  à PCSX2 comme une condition de départ (comme les appuis), pas comme une tolérance.
- A256 : PCSX2 écrit, à chaque vsync, T0, T3 et le compteur de frames du jeu (0x473e08) : quelles frames du combat
  durent deux vsyncs dans PCSX2 et une dans le portage. A253 a échoué (`partie3-cd` existait déjà) : A255 recale
  `partie3` en `partie3-cd2`.
- A256 (frame du jeu 0x473e08 relevée à chaque vsync dans PCSX2) : en combat, PCSX2 avance d'une frame de jeu à
  chaque vsync, sans exception ; le portage aussi (une trame par frame). Il n'y a donc pas de « frames à deux vsyncs »
  en combat. Le retard d'une frame d'A252 est là dès le début du combat : à 1314, outre les compteurs des combattants
  (7/8) et un drapeau (0x4ba0c8 01000000/01010000), l'étape de l'intro du combat 0x4f2eec vaut -1 dans PCSX2 et 0 dans
  le portage, et les positions diffèrent : le combat ne commence pas à la même frame de l'intro des deux côtés.
- Défaut du banc trouvé (vérification) : PCSX2 tournait toujours avec `fastCDVD` (disque instantané, une aide du 12/12),
  donc même avec `PS2X_CD_TIMED=1` les deux côtés ne lisaient pas le disque au même rythme. Corrigé : avec
  `PS2X_CD_TIMED=1`, PCSX2 lit aussi le disque au rythme d'un lecteur. A259 (`partie4-cd`) et A260 (`partie3-cd2`,
  recalée par A255) comparent ainsi.
- A259 (`partie4-cd`, disque au rythme d'un lecteur des deux côtés) : le premier écart recule de 1314 à 1358 (53 frames
  après le début du combat, comme avant 1276 pour 1223) ; 67 écarts jusqu'à 1400. À 1358 : 0x4d7828 (personnage chargé)
  vaut 0001ffff dans PCSX2 et 00010001 dans le portage, et des pointeurs vers le tas diffèrent : un chargement finit
  plus tôt dans le portage. A262 compare les lectures du disque des deux côtés (`--events`).
- A257/A258 (surveillance de PCSX2 sans effet sur son temps ?) : non concluant, les copies « à 1100 » n'ont pas été
  prises à la même frame du jeu (0x473e08 7a6 et 7a9). A261 refait A257 à l'identique : deux runs de PCSX2 sans
  surveillance donnent-ils la même copie ?
- A260 (`partie3-cd2`, disque au rythme d'un lecteur des deux côtés) : premier écart à 1251, 41 frames après le début du
  combat (1210) ; même genre qu'A259 (pointeurs vers le tas du bloc 0x4b9fc8).
- A262 (`--events`, lectures du disque des deux côtés) : le portage lit 512 secteurs en 12 frames (le pas du moteur,
  114 400 cycles par secteur, environ 43 secteurs par trame) ; PCSX2 lit par blocs de 64 secteurs, environ 17 à 18
  secteurs par trame au milieu du disque (sa vitesse CAV, plus ses délais) : la lecture du portage est 2,4 fois trop
  rapide. L'ordre des requêtes diffère aussi (0x832722, 15 secteurs, lue plus tôt dans PCSX2).
- Moteur (branche `bench`) : `PS2X_CD_SECTOR_CYCLES` (le temps d'un secteur, réglé sur la mesure de PCSX2 : 280 000) et
  `PS2X_CD_PCSX2_SEEK` (les déplacements de tête de PCSX2 pour un DVD : 100 ms à partir de 14 764 secteurs, 30 ms à
  partir de 16). A263 compile, A264 recale `partie4` en `partie4-cd3`, A265 compare jusqu'à 1500 avec `--events`.
- A257/A261 non comparables (A261 avec le disque réel de PCSX2, après la correction de `fastCDVD`) : A266 refait A261
  (deux runs identiques de PCSX2 donnent-ils la même copie ?) et A267 la même avec surveillance.
- A264 (recalage avec le pas de lecture de PCSX2) : échec à la sélection des personnages (un appui arrivé avant que
  l'écran ne le prenne : écran 0x6 au lieu de 0xb). `retime.py` corrigé : les appuis d'un écran qui ne mène plus au bon
  écran sont retardés de 10 frames à chaque essai (80 essais au plus). A268 refait le recalage, A269 compare.
- Défaut du banc trouvé : deux runs identiques de PCSX2 ne donnent pas la même partie. A261 et A266 (même commande) :
  la copie « à la frame 1100 du portage » est prise à la frame 0x877 du jeu dans l'un, 0x86c dans l'autre (236 752 mots
  différents) ; A267 (avec surveillance) : 0x856. Tant que ce n'est pas corrigé, les comparaisons ont un bruit de
  quelques frames. A270 et A271 (même commande, jusqu'à 700, PCSX2 relève à chaque vsync le compteur de frames du jeu et
  l'écran) : la première vsync où les deux runs se séparent.
- Cause trouvée du PCSX2 non reproductible (lecture du code du banc) : à plusieurs endroits, le banc laissait PCSX2
  tourner seul (le verrou de vsync levé) puis le rattrapait : attente qu'un écran arrive, qu'une image soit assez claire
  ou ressemble à celle du portage, qu'un menu soit immobile, qu'un chargement fasse repartir le compteur de frames, et
  `run_to`. L'endroit où PCSX2 s'arrêtait dépendait alors de la vitesse du PC. Corrigé : sous le verrou, « tourner » veut
  dire avancer d'une vsync à la fois (`tick()`), le verrou n'est jamais levé (sauf `--freerun`, demandé exprès). A270 et
  A271 (deux fois la même commande) le vérifient.
- A270/A271 (deux fois la même commande, jusqu'à 700, après la correction `tick()`) : les journaux de PCSX2 (compteur de
  frames du jeu, écran, T0 et T3 à chacune des 1 399 vsyncs, cycles par endroit) sont identiques à l'octet ; les deux
  rapports aussi. PCSX2 rejoue maintenant à l'identique.
- A268 : recalage `partie4-cd3` réussi (disque au pas mesuré de PCSX2 ; appuis de la sélection des personnages retardés
  de 40 frames ; combat à 1652). A269 arrêté (son `--until 1500` finissait avant le combat), remplacé par A272
  (jusqu'à 1800, `--events`).
- A272 (`partie4-cd3`, 280 000 cycles par secteur et les déplacements de tête de PCSX2) : moins bon. Le premier écart
  arrive à 1648, avant même le combat, et dans la sélection des personnages la logique du menu de PCSX2 prend jusqu'à
  25 frames d'avance sur celle du portage (A259, au pas de 114 400 : 0 à 2 frames). Le débit moyen mesuré dans PCSX2
  (environ 1 050 secteurs par seconde, presque partout sur le disque) ne donne pas la fin de chaque lecture : réglage
  abandonné, retour au réglage d'A259. Le relevé de A272 montre aussi que PCSX2 commence à lire les données du combat
  bien plus tard que le portage (ses lectures 0x1038911 et suivantes ont lieu après le début du combat, celles du
  portage juste avant).
- PCSX2 du banc (9f10bf3) et moteur : la fin de chaque lecture est maintenant écrite des deux côtés (`cdreaddone`,
  `cdreadend`). A275 (`partie4-cd`, jusqu'à 1400, `--events`) les compare lecture par lecture, pour régler la durée des
  lectures du portage sur des fins mesurées, pas sur un débit moyen.
- A275 figé de 16:57 à 17:26 UTC (PCSX2 et le banc immobiles, sans message), arrêté par `queue/stop`. La surveillance
  des blocages de la file (25 min) ne joue qu'après un redémarrage de son icône par Harry. Ajouté au banc : un run qui
  n'écrit rien pendant 10 min écrit dans sa sortie les piles de tous ses fils et son dernier appel PINE, pour savoir
  où il attend. Soupçon : une attente du pas à pas (`tick()`) avec une capture d'écran ou une sauvegarde d'état. A277
  refait A275.
- Cause des blocages d'A275/A276/A277 (piles écrites par la surveillance d'A277) : `press_again` (l'appui répété quand
  un écran n'arrive pas) attendait que PCSX2 avance sans le faire avancer, PCSX2 étant tenu par le pas à pas : attente
  sans fin. Corrigé (il avance d'une vsync à la fois). Aussi : après une vsync tenue, le compteur du jeu est lu une
  fois (3 s perdues à chaque vsync de chargement sinon) ; une capture d'écran demandée sous le pas à pas fait passer
  sa vsync. A278 et A279 refont A275 et A276.
- A278/A279 (après la correction des blocages) : finis en 347 et 283 s (A259 : 1681 s), sans blocage. A278 redonne
  exactement A259 (premier écart à 1358, 67 écarts) : le banc est reproductible.
- Mesure du lecteur de PCSX2 (A278, 709 lectures par blocs de 64 secteurs) : un bloc de 64 secteurs à la suite du
  précédent prend 3,3 trames (environ 19 secteurs par trame) ; une petite lecture (16 secteurs ou moins) à la suite de
  la précédente vient de sa lecture d'avance, en 0,2 trame ; un déplacement de tête lointain (14 764 secteurs ou plus)
  coûte environ 6 trames (100 ms), un proche environ 1,7 trame (30 ms). Côté portage (114 400 cycles par secteur) : une
  lecture de 512 secteurs en 11,9 trames, contre 27 à 35 dans PCSX2 ; 70 secteurs en 1,6 contre 6. Le moteur
  (`PS2X_CD_PCSX2_MODEL`, branche `bench`) reprend ces mesures. A280 compile, A281 recale `partie4` en `partie4-cd4`,
  A282 compare jusqu'à 1900.
- A281/A282 (modèle de lecture de PCSX2) : les durées des lectures communes collent maintenant (512 secteurs : portage
  32,4 / 26,4 trames, PCSX2 34 / 27 ; 288 : 16,7 / 18 ; 411 : 21,2 / 22 ; une lecture lointaine de 8 secteurs : 6,4 / 6),
  et l'écran du démarrage arrive à la frame 240 du portage (PCSX2 : 235). Mais le recalage a dû retarder de 40 frames
  les appuis de la sélection (écran 0x7), où la logique de PCSX2 prend alors 29 frames d'avance, et le portage y lit
  d'autres secteurs que PCSX2 (847167… : sans doute d'autres personnages survolés). Le combat est aligné, mais la logique
  du combat démarre 33 frames après son écran dans PCSX2 et 91 dans le portage ; 173 écarts dès 1708. Limite : un
  enregistrement fait sans ces options ne se laisse pas recaler à la sélection par des retards fixes. Pistes : un
  recalage par « menu prêt » (chaque appui placé après que le curseur est immobile dans le portage), ou un nouvel
  enregistrement fait par Harry avec les options. A283/A284 essaient `partie3`.
- Correction de lecture (24/12, A249) à appliquer à toute la doc : 0x473e10 n'est pas un compteur de vsyncs mais le
  compteur de tours de la boucle principale du jeu (incrémenté par 0x12fbd0 ; déjà décrit ainsi le 16/12, tests 633-636
  et 733, puis mal nommé à partir du 21/12). Conclusions annulées ou à revoir :
  - « PCSX2 compte des vsyncs en plus pendant les chargements » (suivis du 23/12) : ce sont des tours de la boucle de
    chargement, que le portage ne fait pas parce que sa lecture du disque est instantanée (`PS2X_CD_TIMED`) ;
  - « un frame sur cinq dure deux vsyncs dans PCSX2 en combat » : non mesuré par vsync à ce moment-là ; A256 le mesure ;
  - le plan « modèle de temps du moteur » (coût par instruction, attentes du processeur graphique) : bâti sur cet
    écart, suspendu ; la liste à cocher des causes du temps manquant est sans objet sous cette forme ;
  - les chaînes de décalage d'une frame mises de côté « en attendant la correction du moteur » : à reprendre une fois
    le décalage du combat (A252) compris ;
  - A223 (le compteur donné à PCSX2) : sans conclusion valable.
- Vérification complète du code (demandée par Harry le 24/12, en cours) :
  - Confirmé : la date des écritures du scratchpad et `--cause-when` utilisent la vraie vsync de PCSX2
    (`pine.frame_count()`), pas 0x473e10 : pas touchés par l'erreur sur ce compteur.
  - Corrigé : `give_fields` donnait à PCSX2 les « vblanks » que le portage comptait en plus dans une frame (0x473e10,
    0x473dbc), même sans tolérance : retiré sous `--no-tolerance` (n'avait pas joué dans A219-A250).
  - Corrigé : sans tolérance, toute paire de valeurs alignées entre 1 et 32 Mo était laissée de côté comme « pointeurs
    de tas » (des compteurs et des tailles avec) : plus rien n'est laissé de côté.
  - À tester : le banc donne encore à PCSX2 l'état du hasard du portage à chaque appui et l'adversaire tiré au sort
    (state.txt « random », « decided ») ; la fonction 0x153ef0 (brassage du hasard pendant les attentes) est neutralisée
    des deux côtés. Un test sans ces dons dira si le hasard diverge de lui-même.
  - Ajouté : `--no-random-give` (le hasard du portage et l'adversaire tiré ne sont plus écrits dans PCSX2, seulement
    comptés). A254 rejoue `partie4-cd` avec. Le reste des écritures dans PCSX2 relu : les compteurs de temps (vides sans
    tolérance), `--resync`, `--give-floats`, `--fast-give` et `phasestate` ne jouent que si on les demande ; les écarts
    rangés « timing » ou « chargement » restent comptés et écrits au rapport (pas tus), mais ne sont pas remontés en
    premier.
  - A251 : recalage de `partie4` pour `PS2X_CD_TIMED=1` réussi (`partie4-cd`, 4 écrans déplacés, le combat à 1305 au
    lieu de 1223). A252 compare, A253 recale `partie3`.
  - Moteur : `PS2X_SYNCV_WAIT` retiré (A237 : SC3 n'appelle `sceGsSyncV` que 3 fois, au démarrage). `PS2X_CONSOLE_TIMING`
    (le coût des instructions de PCSX2) reste sur la branche `bench`, désactivé, mais n'est plus proposé en PR : il
    avait été fait pour l'écart de « vsyncs » de 0x473e10, qui venait en fait du disque (A249) ; aucun test ne montre
    encore qu'il corrige un écart. Les plans de PR du « modèle de temps » plus haut sont donc suspendus.
  - Moteur, branche `bench` relue (24 fichiers, 1 237 lignes) : tout ce qui a été ajouté ne joue qu'avec une variable
    `PS2X_*` du banc, sauf les arrondis vers zéro (FPU, VU0, rsqrt), actifs par défaut comme décidé, et le test constant
    du modèle de temps quand il est désactivé.
  - Banc : `step_done` (une étape faite avec un code du banc plus ancien est refaite) et la limite d'étapes (désactivée
    depuis le 21/12) confirmés ; la surveillance des blocages (`bench_queue.py`, 25 min sans écrire) confirmée.
  - PCSX2 du banc (14 commits relus) : journaux et surveillances sans effet sur le jeu quand ils sont éteints ;
    corrigé : le relevé des cycles (24/12) tournait dans toutes les parties, il ne compte plus qu'avec
    `BENCH_CYCLE_LOG`. À vérifier par un test : les surveillances d'écriture et de lecture (compilées dans les blocs
    depuis d27bce9/ed85414) ne changent pas le temps du jeu dans PCSX2 (même partie avec et sans surveillance, mêmes
    copies de mémoire).
  - Branche `bench` du jeu (8 commits du banc relus) : tout ne joue qu'avec une variable du banc (`PS2X_CD_TIMED`,
    `PS2X_CLOCK_DRIFT`, `PS2X_NUSOUND_DELAY`, `PS2X_RANDOM_LOG`, `PS2X_SKIP`, `SC3_CLOCK_LOG`), sauf 971c9c5 (la lecture
    d'horloge inchangée va au début de la ligne suivante) : une correction, prouvée par A245 (budget 9675, PCSX2 9676 ;
    9742 avant), à proposer au portage avec l'accord de Harry.
  - `compare.py`, `port.py`, `pine.py`, `retime.py`, `clean_disk.py` relus : rien n'y est laissé de côté ni donné (les
    écrans du portage absents de PCSX2 sont signalés comme un problème, la fonction 0x153ef0 est neutralisée des deux
    côtés aussi pendant l'enregistrement). `fetch_pcsx2.py` prend la dernière publication du PCSX2 du banc (« latest »
    de GitHub) : confirmé par les versions affichées en tête des tests.
  - Ancien point : les options du moteur `PS2X_SYNCV_WAIT` (inutile, A237) et `PS2X_CONSOLE_TIMING` (faite pour un écart
    de vsyncs qui venait en fait du disque).
- Banc, à faire une fois la cause confirmée (idée de Harry, 24/12 : que le banc retrouve seul ce genre de cause sur
  d'autres jeux) :
  - un rapport de rythme : vsyncs par frame des deux côtés, et part de chaque vsync passée dans les boucles d'attente
    du jeu (relevé par endroit de PCSX2, `BENCH_CYCLE_LOG`) : travail en trop ou attente réglée autrement ;
  - les « constantes de démarrage » : les mots qui diffèrent dès le début et ne bougent plus (comme 0x473e06 et
    0x473e30), listés, et la remontée lancée seule sur le premier ;
  - limite : la correction reste propre au jeu quand le portage remplace ses horloges par son propre code.
- Effet de l'option : le portage reproduit les ralentissements de la console (une frame trop chargée dure deux vsyncs,
  comme sur PS2), même sur un PC puissant ; le joueur voit des saccades aux moments chargés.
- Réglage décidé (Harry, 24/12) : désactivée par défaut (partie normale), activée pour le banc (comparaison avec
  PCSX2), désactivée par défaut aussi en netplay (les deux joueurs doivent avoir le même réglage).
- Menu en jeu : l'option va dans l'onglet Debug (F2), pas dans les réglages normaux (outil de test, et un joueur qui
  l'activerait sans comprendre croirait que le portage rame), avec un libellé en anglais comme le reste de l'onglet,
  par exemple « Console frame timing (PS2 slowdowns) ». En netplay, elle est forcée à désactivée quel que soit ce
  réglage.
- PR de cette option : la proposer désactivée par défaut, avec les preuves : les écarts avec PCSX2 avant et après sur
  le banc, le coût en performance mesuré, et l'effet sur les ralentissements expliqué.
- Écriture : le coût n'est chargé qu'aux points de comptage déjà existants (sauts, appels), aucun point ajouté ; à ces
  points, le nombre ajouté est choisi selon l'option (choix fixe pendant la partie, prédit par le processeur).
- Mesure de performance, trois passages sur une même partie (temps moyen par frame) : 1. le moteur avant le
  changement ; 2. après le changement, option désactivée (doit être égal au 1) ; 3. après le changement, option
  activée.

PR des arrondis (projet d'origine), à proposer quand A225, A226 et A228 seront faits :
- Contenu : produits de la FPU et calculs de VU0 coupés vers zéro par défaut (commits du 21 et 22/12) ; `rsqrt.s` coupé
  vers zéro (commits du 23/12, regroupés en un seul). Les outils du banc (`PS2X_*` de mesure) restent sur le fork.
- Réglage (Harry, 24/12) : arrondi vers zéro activé par défaut, partout (une correction de calcul, sans effet visible
  pour le joueur), désactivable seulement par les options d'environnement (`PS2X_FPU_MUL=nearest`, `PS2X_VU0_MATH=nearest`,
  `PS2X_FPU_RSQRT=nearest`), pas dans le menu en jeu, même pas l'onglet Debug. Si la mesure montre un coût notable :
  désactivé par défaut, activé pour le banc.
- Avant l'envoi : mesurer le coût en performance (temps moyen par frame sur une même partie, arrondi vers zéro contre
  `PS2X_FPU_MUL=nearest` / `PS2X_VU0_MATH=nearest` / `PS2X_FPU_RSQRT=nearest`). Si le coût est notable : le réduire, ou
  proposer l'arrondi en option plutôt que par défaut.
- Le texte de la PR, neutre : comment l'écart a été trouvé (le banc, la comparaison avec PCSX2 frame par frame, la
  remontée jusqu'à l'instruction) ; les chiffres avant et après (ex. `rsqrt.s` : 317 résultats à une unité de PCSX2,
  0 après) et l'option pour revenir à l'ancien arrondi ; un lien vers le banc (`tools/bench`) pour le relancer.
- Ne pas demander aux développeurs du moteur de ralentir leurs changements : le fork se met à jour aux moments choisis
  (avant une modification du moteur ou une PR), et un passage court du banc vérifie chaque mise à jour.

Avant de montrer le banc (aux développeurs du moteur et du portage), après le gros des écarts :
- Découper `tools/bench/replay.py` (plus de 8 000 lignes) en plusieurs fichiers par rôle : rejeu, comparaison,
  remontée, étapes de cause, journaux de PCSX2. Tout ce qui parle à PCSX2 (PINE : avancer d'une frame, lire la mémoire,
  les manettes) dans un fichier à part : un rangement, sans interface abstraite (aucune autre référence prévue).
- Référence : PCSX2 seul. Pas de PS2 de développement (petit projet de bénévoles, sans moyens pour ça), donc pas de
  banc contre une vraie console. Le portage est fidèle à la PS2 pour les calculs (l'arrondi vers zéro vient de tests sur
  de vraies consoles, ps2autotests ; PCSX2 est bâti sur de tels tests) et fidèle à PCSX2 pour le temps (sa table de
  coûts des instructions est une approximation, de l'aveu de ses développeurs).
- Retirer des commentaires les numéros de tests internes (« A219 », « 0-cause-… », dates) : garder la raison, en
  anglais, compréhensible sans l'historique.
- Mettre à jour `tools/bench/README.md` (le guide d'installation existe déjà ; le banc a beaucoup changé) et y ajouter
  un exemple de résultat (le cas `rsqrt.s` : 317 résultats à une unité de PCSX2, 0 après).
- Simplifier l'installation (VM Windows, PCSX2 modifié, Lutris) : voir le tableau du setup.

Netplay (pour plus tard) :
- Le moteur a déjà un mode déterministe (`PS2X_DETERMINISTIC=1`, venu du projet d'origine) : tout ce que le jeu voit
  suit l'horloge interne. En jeu normal (temps réel), les minuteries du jeu et l'horloge du son de l'IOP suivent celle
  du PC : pour le netplay, jouer en mode déterministe et vérifier que le son y joue bien. La VSync de l'écran n'y joue
  aucun rôle.
- Plus le portage est fidèle et déterministe, plus le netplay est simple : les deux vont dans le même sens. Si le
  moteur compte un jour les frames lentes, ce sera sur le temps de calcul simulé de la console (pareil sur toutes les
  machines), jamais sur l'horloge du PC.
- Idée : une option « chargements rapides » (un nombre fixe de vsyncs par chargement, ou aucun) qui reste
  déterministe ; les deux joueurs doivent avoir le même réglage.
- Netplay croisé avec la version de PCSX2 modifiée pour le netplay (dans un sens ou dans l'autre) : abandonné. Elle
  utilise le rollback, qui demande de charger les états de l'autre côté, et ceux de PCSX2 et du portage n'ont pas la
  même forme.

Ordre (19/12, 5h50, Harry) : la remontée automatique de la cause d'abord (urgent), puis C6, E16, A1, A2, puis A3.
Ordre précédent (18/12, 23h40) : C6, puis E16, puis A1 (avec la remontée automatique de la cause), puis A2, tous à
100 %, puis A3. Les corrections du portage se font au fil de l'eau, avec une pull request à chaque fois.

Ancien ordre (18/12, matin) : finir A1 (caméra, pose d'après combat), puis C5 (chronométrer un combat entier, corriger les
plus grosses pertes de temps), puis A2 (deux combats d'affilée : les écarts après un chargement reconnus), puis C6 (mode
rapide, une fois tous les écarts sans importance reconnus), puis A3 (parcours Arcade complet, en mode rapide).

A1 à 90 % : le premier combat (contre Sophitia) est identique à l'arrondi et aux décalages d'une frame près
(769, 774) ; le banc trie les flottants qui dérivent (`--float-drift`) et les écarts de décalage d'une frame ; la
caméra est observée (comparée, jamais donnée). Reste : la pose d'après combat (3773-3795), qui suit la caméra (778,
779 en cours) ; le marquage des écarts qui suivent un chargement (le second combat, 3925) ; A2 commence là.

**Partie A — Mode Arcade (partie rapide) : enchaîner les combats sans écart**
- A0 (100 %). Vérification mémoire frame par frame dans les menus aussi (validé le 14/12) : chaque écran calé sur le début de
  sa logique, puis comparé à chaque frame, comme le combat. Un écart né dans les menus (ex. 0x4d7828 du combattant 2,
  différent dès le début du combat) est vu là où il naît.
- A1 (70 %). Un combat entier, les 3 rounds, sans écart (`partie3`). En cours (15/12, après-midi) : passé 1161, arrêt à 1425
  dans l'intro en reprise, puis 1298 passé : arrêt à 1770, 1er round (voir « Banc d'essai : A1, 15/12 » plus bas).
- A2 (0 %). Deux combats d'affilée (nouvel enregistrement).
- A3 (0 %). Un parcours Arcade complet, jusqu'à la fin.
- A4 (0 %). Les cas particuliers : pause pendant un round, round perdu, combat perdu suivi de « continuer ».

**Partie B — Les autres modes, un par un**
- B1 (0 %). Versus contre l'ordinateur.
- B2 (0 %). Tales of Souls.
- B3 (0 %). Chronicles of the Sword.
- B4 (0 %). Les autres modes (entraînement, Soul Arena, World Competition…).

**Partie C — Outil rapide et propre (en parallèle, quand c'est utile)**
- C1 (100 %). Sauvegardes d'état des deux côtés, pour repartir juste avant le problème. Fait côté portage
  (`port.py --save-state-at` / `--load-state`), mais la reprise n'est pas encore identique à une partie complète
  (l'état du son et quelques compteurs de temps diffèrent, les combattants sont identiques). Reste : côté PCSX2, et la
  reprise de `replay.py` depuis les deux sauvegardes.
- C1 validé le 15/12 sur le build bench (0.5.0 + nos PR, moteur 0.7.64) : une partie complète (test 497) et une
  reprise depuis le point de la sélection des personnages (498) s'arrêtent au même endroit, frame 1161 au début du
  combat, sur les mêmes 7 mots des combattants (0x4ba018…, 0x4ba948) ; la mémoire de PCSX2 est identique après chaque
  chargement. Seuls 3 pointeurs de tampons diffèrent entre les deux (tampons qui tournent selon la frame de PCSX2).
- Corrigé en chemin (15/12) : une seule règle pour les menus : chaque appui de menu attend que PCSX2 montre l'image du
  portage juste avant lui (le livre Solo et la sélection des personnages s'affichent plus tôt dans le portage 0.5.0 :
  jusqu'à 207 frames d'écart) ; une image encore en fondu attend la même clarté ; une direction qui a attendu son
  image n'est plus ré-appuyée (8 RIGHT de trop menaient PCSX2 à Voldo au lieu de Siegfried). Les points de reprise :
  un dossier par jeu d'options, les options sans effet sur PCSX2 (relevés, cache) ne changent plus la clé.
- C1 bis (100 %). Paliers (« crans ») : une sauvegarde d'état des deux côtés à chaque palier validé (à chaque changement
  d'écran, et dans le combat environ toutes les 300 frames, soit 5 secondes de jeu). Les tests suivants repartent du
  dernier palier validé ; le parcours entier depuis le début n'est refait qu'à un nouveau build, à un nouvel
  enregistrement, ou une fois sur 10.
  Fait le 15/12 : `replay.py --auto-resume` repart du dernier point de reprise avant le premier écart de la partie
  précédente (`checkpoints/<enregistrement>/<clé>/auto.json`), une partie complète une fois sur 10 ; points de
  reprise à chaque écran et toutes les 300 frames de combat. Validé le 15/12 (test 499 : reparti seul du point de la
  sélection des personnages, même écart au début du combat). L'écart du début du combat bouge selon le minutage
  (1160, 1161, 1425 avec des relevés en plus) : il cite 0x4d7828 (combattant 2), né dans les menus : c'est A0.
- A0, où on en est (15/12) : les menus passent tous, de l'écran titre au combat, avec les mêmes choix des deux côtés
  (Siegfried, images à l'appui). Corrigé en chemin : l'attente de l'image plafonnée à 300 frames de PCSX2 (le titre
  attendait 648 frames et lançait sa démo), une image en fondu attend seulement d'être assez claire. 0x4d7828 (deux
  demi-mots, un par joueur) diffère entre le CROSS de 929 (choix de Siegfried) et celui de 1041 : 1 dans le portage,
  -1 (0xffff) pour le joueur 1 dans PCSX2, qui affiche le modèle de Siegfried ~35 frames plus tard (chargement plus
  lent que le portage). Probablement un état de chargement, à confirmer (qui lit ce mot). Reste à faire pour finir A0 :
  la comparaison frame par frame de chaque écran calé sur le début de sa logique (aujourd'hui : seulement aux appuis).
  Premier écart suivant : 1425, dans l'intro du combat (A1), plus loin qu'avant (1261).
- A0, 0x4d7828 expliqué (15/12, après-midi) : nouvelle option de banc du moteur PS2X_WRITE_WATCH=<adresse>:<octets>
  (inactive sans elle) : chaque écriture dans la zone (code traduit et bibliothèques natives) notée avec sa fonction.
  Dans la sélection des personnages, 0x4d7816/0x4d7818 (joueur 1) passent à -1 pendant le chargement du personnage
  puis reviennent à 1 ; le jeu les recopie à chaque frame en 0x4d7828 tant que la sélection n'est pas confirmée. Le
  portage finit de charger à la frame 1019, avant l'appui de confirmation (1041) : 0x4d7828 = 1. PCSX2 finit après
  l'appui : la recopie s'arrête avant, 0x4d7828 garde -1 jusqu'au combat. PS2X_CD_TIMED n'y change rien (le temps en
  plus de la PS2 n'est pas la lecture du disque). Essayé : faire attendre PCSX2 que ses données rejoignent le portage
  avant chaque appui de menu : retiré, l'attente décale tout et la sélection part ailleurs (le jeu enchaîne seul après
  la confirmation). Décidé le 15/12 : écart connu (le portage charge plus vite, sans effet visible). Ligne
  « loaded 0x4d7828 0x4 » dans `state.txt` : la valeur du portage donnée à PCSX2 à chaque frame comparée du combat,
  comme les compteurs. A0 terminé sur ce point ; suite en A1 (le combat divergeait à 1425, ce mot noté avant).
- Ordre décidé le 15/12 : C1, puis C1 bis, puis A0. C1 bis est déjà en partie là (un point de reprise à chaque écran
  des menus) ; restent les points toutes les 300 frames du combat et la reprise automatique depuis le dernier point
  validé. A0 demande beaucoup de passages dans les menus : sans points de reprise, chaque essai referait tout le
  démarrage.
- C2 (0 %). Refactorisation : retirer les anciennes méthodes de calage (après A2).
- C3 (0 %). Réglages automatiques au lieu des réglages à la main (calage du combat, zones exclues, compteurs de temps).
- C4 (10 %). Le rapport en fin de passage, remis en place (demandé le 15/12) : comme `bench.py` le faisait (11/12), le
  rapport HTML s'ouvre seul dans le navigateur à la fin de chaque passage (`replay.py` compris), avec le lien
  `file://` affiché dans le terminal.
- C5 (0 %). Optimisation finale de l'outil (demandée le 15/12, après A, B, C1 à C4) : le rapport propose d'ouvrir
  directement chaque rapport de bug (pour chaque écart : images PCSX2 et portage côte à côte, mémoire, journal),
  et l'ensemble est rendu plus rapide et plus simple à utiliser.

L'outil est considéré fini quand A, B et C sont faits.

**Partie D — Prochaine version de l'outil : autres jeux**
- D1 (5 %). Outil qui trouve seul le `state.txt` d'un nouveau jeu (protocole plus haut).
  - Classer seul les écarts nés d'un chargement : valeur écrite pendant un chargement, portage qui finit avant PCSX2, rien de changé à l'écran. Premier cas : 0x4d7828 (A0). Chaque nouvel écart de ce genre rencontré en A et B est noté ici pour caler la règle sur plusieurs cas avant de l'écrire.
- D2 (5 %). Un premier autre jeu. Choix du 16/12 (Harry a tous les disques) : **Steambot Chronicles** (portage récent,
  versions déjà publiées, jeu varié : exploration, combats en véhicule, mini-jeux musicaux, dialogues ; Harry le
  connaît, utile pour les enregistrements et la lecture des images ; sa longue introduction ne coûte qu'une fois grâce
  aux points de reprise). En réserve : Champions of Norrath (récent, ses auteurs enregistrent déjà des parcours,
  action vite atteinte). Plus tard : Twisted Metal: Black, premier jeu du moteur et seul avec des programmes VU0
  (micro-programmes écrits à la main dans le moteur), pour ce cas particulier. À l'arrivée, vérifier l'état de chaque
  dépôt. Premier relevé sur le nouveau jeu : les lectures de la manette contre les frames (règle des TAS, voir le
  16/12) pour choisir le rangement des boutons.

## Outils envisageables après le banc (idées du 15/12, rien d'urgent)

But : rendre un portage BozoEngine plus rapide et plus complet, le travail humain devenant surtout de la relecture.
Le banc reste le socle : la plupart de ces outils s'appuient sur lui.

- [ ] E1. **Diagnostic avant portage** (léger) : à partir de l'ISO d'un nouveau jeu, la liste des bibliothèques de
  Sony et des moteurs tiers (RenderWare…) qu'il utilise, ce que BozoEngine couvre déjà et ce qui manque. S'appuie sur
  `symbolmap` et `discovery` du moteur.
- [ ] E2. **Catalogue des programmes VU** (léger pour le catalogue) : chaque programme VU identifié par une empreinte,
  rangé avec sa version native ; un autre jeu du même studio ou du même moteur le récupère tout seul. Les versions
  natives se font de toute façon en portant les jeux (TMB en a huit pour VU0).
- [ ] E3. **Explorateur automatique** (lourd) : un robot qui parcourt seul menus et modes. Avec lui, une mesure de
  couverture (facile) : les fonctions du jeu exécutées pendant les tests, et celles jamais atteintes.
- [ ] E4. **Comparer ce qui est dessiné et joué** (le plus lourd) : les listes de dessin envoyées à l'affichage et le
  son, des deux côtés, en plus de la mémoire. C'est ce qui attraperait les erreurs VU1 (résultats envoyés à
  l'affichage, peu visibles en mémoire). Sans reprendre de code de PCSX2 (licence).
- [ ] E5. **Non-régression de tous les jeux portés** (léger une fois le banc fini) : à chaque version du moteur, le
  banc rejoue chaque jeu déjà porté ; une correction pour un jeu ne doit pas en casser un autre.
- [ ] E6. **Boucle de correction assistée** (moyen) : le banc trouve un écart, une correction est proposée, le banc la
  valide seul, un humain relit à la fin. Garde-fou : refuser toute correction qui masque un écart au lieu de le
  corriger.
- [ ] E7. **Jeu automatique** (idée du 16/12) : des appuis inventés plutôt qu'enregistrés, rejouables à l'identique
  (graine fixe) : un robot qui joue au hasard en combat, un robot qui parcourt menus et options, des scénarios écrits
  (personnage, arène, mode) lancés en série. Plus besoin de jouer pour créer des tests (voisin de E3).
- [ ] E8. **Un troisième avis** (16/12) : quand le portage et PCSX2 ne sont pas d'accord et qu'on ne sait pas qui a
  raison (l'arrondi de VU0), trancher avec un autre émulateur (Play!) ou une vraie PS2.
- [ ] E9. **Commit fautif retrouvé seul** (16/12, `git bisect` des intégrations continues) : quand une version du
  moteur casse un enregistrement, le banc essaie les versions intermédiaires et désigne le commit responsable.
- [ ] E10. **Réduction de cas** (16/12, « delta debugging ») : à partir d'un long enregistrement qui diverge, retirer
  des appuis tant que l'écart reste, jusqu'au plus petit enregistrement qui le reproduit (un cas simple à donner aux
  mainteneurs).
- [ ] E11. **Comparaison d'images tolérante** (16/12, tests de rendu) : pour B, signaler une vraie différence
  visuelle sans s'arrêter sur un pixel près.
- [ ] E12. **Comparer la suite des fonctions appelées** (16/12, co-simulation des processeurs) : la première fonction
  qui diffère plutôt qu'un mot de mémoire. Bloqué : PCSX2 ne trace pas les fonctions du jeu par son interface. Côté
  portage, le banc donne déjà la fonction qui a écrit le mot (voir le 16/12 plus bas).
  Décision (16/12, validée) : les versions des outils restent fixées (PCSX2, Proton). Le jour où un vrai bug du
  portage résiste à « qui a écrit ce mot », on fera notre propre version de PCSX2, elle aussi figée, avec un petit
  ajout qui trace les fonctions du jeu. Pas avant.

**Ce que prévoit déjà le plan du moteur** (`docs/PLAN.md` de BozoEngine, lu le 15/12) : sa section 5 compare frame par
frame contre un enregistrement de référence d'un build qui marche (empreinte de la RAM, appels au noyau et aux
bibliothèques, liste de dessin du rendu natif, sortie du mixeur) ; chaque port de la phase 5 a « sa propre
recording de référence ». C'est la comparaison portage contre portage, pas contre PCSX2 : E4 en serait le pendant
côté PCSX2. Le plan ne parle ni de diagnostic avant portage, ni de catalogue VU, ni de non-régression entre jeux, ni
d'explorateur, ni de boucle assistée.

**Ordre de proposition au moteur** : rien avant la fusion du banc. Ensuite des issues, une à la fois : E5 d'abord
(prolongement direct du banc), puis E1. E2 quand il y aura de vrais programmes VU à ranger. E3, E4 et E6 :
prototypes de notre côté d'abord. Avant chaque issue, relire `docs/PLAN.md` (il change).

## Banc d'essai : piste du START de 1261 (14/12, soir)

- Le réessai d'appui (sauvegarde d'état PCSX2) n'est pas en cause : sans lui (`--no-press-retry`), même arrêt.
- Appuis décalés d'une frame dans PCSX2 (`PAD_LATER`) : faux, l'appui de 1105 arrive alors en retard (arrêt à 1107).
  La copie de manette de PCSX2 paraît une frame plus tôt à cause du moment de la pause, sans effet sur la logique.
- Les mots d'étape de l'intro (0x4f2ee8 = 7 portage / 6 PCSX2, 0x4f2eec, 0x4f30b4, 0x50e93c) ne diffèrent qu'à 1261 :
  conséquence du START accepté par le portage, pas cause.
- Mémoire complète des deux côtés à 1200, 1230, 1245, 1255 et 1259 (test 391) : les combattants restent identiques (2
  ou 3 mots connus). Ce qui se sépare dans les données du jeu entre 1200 et 1259 relève surtout du son : des
  structures de voix (0x563330-0x5633e8, 0x565548-0x56559c, 0x575790-0x5757bc : 513, 512, 256, 9966, 10240, 60…)
  remplies dans PCSX2 et à 0 dans le portage, 0x51a4f4 (910 / 0), 0x46f204/0x46f20c (+256 dans PCSX2),
  0x46f23c/0x46f2dc (523 / 8, 10).
- Hypothèse principale : l'intro n'accepte START que selon l'état du son (la voix de l'annonceur). Le portage ne
  remplit pas ces structures de voix côté EE (son traité nativement), le jeu le croit libre plus tôt et accepte
  START ; PCSX2 joue la voix et ne l'accepte pas. Ce serait un écart du portage (son), à corriger dans le moteur ou le
  jeu, pas dans le banc. À vérifier : quelle fonction écrit 0x563390 dans PCSX2, et ce que le portage fait à sa place.
- Essai `PS2X_NUSOUND_DELAY` (14/12, tests 392-393) : la fonction de délai de NUSOUND.IRX (0x21510) laissée telle que
  compilée bloque le portage (116 frames seulement, aucun écran au-delà) : piste abandonnée sous cette forme. L'état
  du son reste la piste principale ; il faudra un délai modelé sur le temps de l'IOP plutôt que le retour immédiat.
- A0, premier relevé par appui (test 394) : beaucoup d'écarts dans les menus, surtout des compteurs et des animations
  qui avancent pendant les chargements (PCSX2 arrive au combat à sa frame 1727, le portage à 984). Ce relevé doit être
  filtré (mots « temps ») et calé écran par écran. Écart utile repéré : 0x563330-0x5633e8 et 0x575790-0x5757f8 sont
  des requêtes de flux disque (son) encore en cours dans PCSX2 et vides dans le portage, où la lecture du disque est
  instantanée. Piste pour le START de 1261 : l'intro attend la fin de ces flux. Essai 395 : `fastCDVD` dans PCSX2
  (aide d'environnement, visible au rapport).
- Option de banc `PS2X_CD_TIMED` (portage, inactive sans la variable) : les lectures du disque se terminent après le
  temps d'un lecteur, le jeu continue de tourner pendant ce temps. Premier effet (test 401) : écran 0x1 à la frame 131
  au lieu de 95 (PCSX2 : 235), écart 0x1→0x23 de 32 frames au lieu de 21 (PCSX2 : 40). Un enregistrement fait sans
  l'option ne convient plus (ses appuis tombent trop tôt) : `replay.py NOM --retime NOUVEAU` (outil `retime.py`) recale
  les appuis écran par écran. Le cache des passages du portage se fonde désormais sur le contenu du programme (un build
  de même taille avait réutilisé d'anciens passages, test 400).
- Cause du START de 1261 (lecture du code du jeu, l'exécutable sorti du disque par `replay.py elf --save-elf`) :
  0x575790 est une réserve de 16 requêtes de lecture disque asynchrones (0x44 octets chacune, premier octet = occupée,
  allocation en 0x3f27c8). À la frame 1259, PCSX2 a encore des lectures en cours (vers 0x17ab000 et 0x1293000) ; dans
  le portage, la lecture est synchrone et déjà finie, et l'intro accepte START plus tôt. Ce n'est pas une erreur de
  logique du portage mais une différence de durée de lecture.
- `PS2X_CD_TIMED` mis de côté : le portage tourne normalement avec (compteur de jeu à une unité par frame), mais avec
  l'enregistrement recalé, PCSX2 ne prend plus certains appuis dans la sélection des personnages (0x7) et s'y perd
  (tests 403-404, aussi avec `fastCDVD=false`).
- Aide `--press-until-taken` (test 407) : un appui du combat pris par le portage et pas par PCSX2 est répété dans
  PCSX2 jusqu'à ce que son jeu le prenne ; le retard ainsi pris est rattrapé par le contrôle et écrit au rapport.
- Test 410 : avec `--press-until-taken` (comparaison recalée sur l'horloge du combat après chaque nouvel appui), le
  START de 1260 passe ; le combat est suivi jusqu'à la frame 1405 du portage. Arrêt suivant à 1406, sur le combattant 2
  (0x4d7858 et voisins) : les appuis d'après (1313, 1322, 1352) arrivaient en retard dans PCSX2. Leur calage est
  recalculé après la reprise (test 411).
- Tests 411 à 420 (réglage de `--press-until-taken`) : meilleur résultat avec le recalage sur l'horloge du combat
  + 1 frame après le START répété (tests 413, 415, 416) ; le START de 1260 passe. Arrêt suivant à 1314 : le START de
  1313 atteint le jeu de PCSX2 une frame avant celui du portage (drapeaux d'appui 0x473310 et voisins), signe d'un
  recalage décalé d'une frame. Le recalage se lit sur l'horloge 0x4ba6d0, qui est dans les compteurs donnés depuis le
  portage : elle ne suffit pas à trouver la frame exacte tant que les combattants sont immobiles. Essais écartés :
  recalage + 0 et + 2, appuis suivants décalés d'une frame (arrêt plus tôt). Piste suivante : trouver la frame du
  portage par l'état complet du jeu (pas seulement les combattants).
- A0 : le relevé par appui des menus sépare désormais les mots « temps » (qui bougent des deux côtés depuis l'appui
  précédent) des autres, et écrit tout dans `menus.txt` du passage PCSX2 (test 421).
- Tests 420 à 424 : faire une frame plus tard le premier appui qui suit un START répété n'apporte rien. À 1313, PCSX2
  diffère déjà du portage avant l'appui lui-même (48 mots du combattant 1, drapeau 0x8000 à 0x473310 dans PCSX2
  seulement). Option laissée inactive (`PAD_LATE_AFTER_RETRY`). Piste : l'appui START maintenu par les répétitions,
  relâché tard (le relâché du portage à 1273 passe 16 frames après) ; à vérifier en relâchant après chaque répétition.
- Image de contrôle (test 424) : écran d'intro du combat, frame 1184 du portage contre la frame 1958 de PCSX2,
  identiques (un seul mot noté du combattant 2).
- Tests 426 à 431 : à 1290-1313, PCSX2 avait START encore enfoncé (copie du pad 0x4733a0 fff77300, portage ffff7300) ;
  les START répétés défaisaient le relâché du script. Le pad est désormais remis comme le script l'a après chaque
  répétition. L'horloge du combat ne sert plus au recalage (elle est donnée depuis le portage et sautait d'une frame à
  l'autre) : après chaque START répété, la frame du portage est cherchée par l'état complet des blocs contrôlés
  (test 429 : START pris après 10 appuis, état = frame 1317 du portage, frame unique ; combat suivi jusqu'à 1361).
  Arrêt à 1362 : le START de 1313, dépassé, n'avait pas été fait ; il l'est de nouveau (test 431).
- Suites de la PR #110 (interface Modern, fusionnée avec des corrections du mainteneur) : (1) les polices Modern ne
  changent rien sur les menus capturés (images identiques avec ou sans `SC3_TTF_FONTS=1`, aucune lettre remplacée au
  journal) : cause à trouver ; (2) en 4:3, Modern avec ses polices diffère de Standard de quelques centaines de pixels
  sur les images de combat ; (3) avertissement `-Wparentheses` à `sc3_wide.cpp:1906` (`&&` dans un `||`).
- PR #319 du moteur (cartes mémoire) : fusionnée avec des durcissements du mainteneur. Reste ouvert : un export fait
  pendant une sauvegarde du jeu peut prendre une sauvegarde à moitié écrite (le texte de l'onglet pourrait le dire).
- À faire après les tests de reprise : remettre les deux forks sur les versions officielles (moteur 0.7.64, portage
  0.5.0), retirer de `patches/` ce qui y est intégré, garder les patchs du banc et vérifier qu'ils s'appliquent.
- Banc : le cache des passages du portage se fondait sur le lanceur de Lutris (toujours le même fichier) au lieu de
  `sc3.exe` : des passages d'un ancien programme étaient réutilisés. Corrigé (15/12).
- C1 : la reprise d'un état du portage est identique au passage complet (tests 443-445, avec field-per-frame dont
  l'état est désormais sauvegardé) ; points de reprise PCSX2 + banc écrits par `replay.py` (`--resume-at F`), à valider.
- C1, côté PCSX2 (tests 448 et 450, 15/12) : six points de reprise écrits (écrans et combat). La reprise au point de
  758 du portage dure 3 min 16 au lieu de 9 min 30, mais n'est pas encore identique : à la pression 821, 35 mots
  diffèrent du portage au lieu de 36 dans tous les passages complets, puis le choix du personnage part autrement (écran
  du combat à 2047 au lieu de 1831). Chaque point garde maintenant la mémoire de PCSX2 (`.ram`) et la reprise la compare
  juste après le chargement (tests 456 et 457). `--dumps` n'entre plus dans la clé des points de reprise.
- PR préparées depuis `master` d'origine (branches poussées sur le fork, compilation de vérification dans la VM) :
  jeu `pr/chronicle-cheats`, `pr/hd-recolour`, `pr/upscale-off-with-pack` (partie jeu de #311),
  `pr/preview-movies` (films d'aperçu du menu des modes), `pr/determinism-test` (`scripts/sc3_determinism.py` : Windows
  et Linux, remplace `DeterminismFight.bat` et `Record.bat` ; `SC3_PAD_RECORD` par le `RecordInput` du moteur,
  `SC3_PACED`) ; moteur `app/debug-tab` (onglet Debug du moteur : mesures des images et du son, latence de l'appui à
  l'image, nom du processeur, `BOZO_WATCH`, `registerDebugOptions` pour les options d'un portage ; la PR de latence y
  est jointe). Reportés de l'onglet Debug du moteur : la liste des textures sans HD (le moteur ne compte pas encore les
  remplacements manquants) et le niveau du mélangeur.
- Liste des PR restantes (15/12) :
  - moteur : `app/debug-tab` (mesures, latence de l'appui à l'image, processeur, `BOZO_WATCH`, textures sans HD listées
    dans `textures_without_hd.txt`, niveau du mélangeur) ; suite facultative de #319 (prévenir qu'un export pendant une
    sauvegarde du jeu peut prendre une sauvegarde à moitié écrite) ;
  - jeu : `pr/chronicle-cheats`, `pr/hd-recolour`, `pr/upscale-off-with-pack`, `pr/preview-movies`,
    `pr/determinism-test`, `pr/modern-followups` (parenthèses de `sc3_wide.cpp`) ; à voir en jeu sur une version
    officielle : les polices Modern sur les menus (actives seulement avec l'interface Moderne) et Moderne contre
    Standard en 4:3 sur les combats ; plus tard, l'onglet Debug propre à SC3, branché sur celui du moteur.
  - Essai en jeu d'une PR : `build.py --branch <branche> --try` (sa version installée dans le dossier du jeu de
    Lutris ; `build.py --install` remet la version du fork).
- Règles pour la suite (15/12, validées) : (1) toute nouvelle fonction part tout de suite en PR, sur une branche tirée
  de la version officielle ; ce qui ne va pas chez les mainteneurs (le banc, les outils de test) reste en petits patchs
  séparés ; (2) à chaque nouvelle version officielle, le fork est remis dessus aussitôt (quelques conflits à la fois,
  jamais des centaines). Ordre décidé : finir toutes les PR, remettre les deux forks sur les versions officielles une
  fois les PR fusionnées, ne garder que les patchs du banc, refaire les points de reprise, revalider C1, puis A0.
- Règles des PR, tirées des retouches des mainteneurs (15/12, validées) :
  1. un test automatique avec chaque PR (moteur : `tests/…_tests.cpp` dans `tests/CMakeLists.txt` ; jeu :
     `tests/*_test.cpp` qui n'incluent qu'un en-tête, ou `tests/test_*.py`) ; pour tester une règle du jeu, la sortir
     dans un petit en-tête sans dépendances (`sc3_chronicle.h`, `sc3_glow.h`, `sc3_recolour_texels.h`) ;
  2. pas de `static` caché dans une fonction pour garder un état : un membre (de l'hôte, de la fenêtre, du panneau)
     ou une variable de module nommée `g_…` ;
  3. tout fichier lu est vu comme non fiable (tailles, boucles, noms, échec à mi-chemin) ;
  4. une nouvelle fonction coupée par défaut, l'ancien comportement gardé ; le travail de débogage seulement quand on
     l'active ; un réglage du joueur jamais écrasé au lancement (le moteur applique ses propres restrictions) ;
  5. la doc avec la PR (README : la fonction, la variable d'environnement, la clé de `sc3.ini`) et le crédit de tout
     code tiers ; le CHANGELOG reste aux mainteneurs (ils l'écrivent à la sortie) ;
  6. des commits par sujet au format `type(portée): …` (`fix`, `feat`, `refactor`, `test`, `docs`).
  Appliquées le 15/12 aux 9 PR ouvertes (tests, `static` retirés, crédit de bcdec, doc) ; la PR du suréchantillonnage
  ne modifie plus le réglage au lancement (le moteur le fait déjà en gardant le réglage enregistré).
- Banc sur la version officielle (15/12) : branche `bench` du portage = `master` d'origine (0.5.0) + nos 7 PR du jeu +
  les options du banc (`--lockstep`, `--hidden`, `PS2X_CD_TIMED`, `PS2X_NUSOUND_DELAY`, `PS2X_RANDOM_LOG` et
  `PS2X_SKIP` dans `sc3_bench.cpp`, trace des scènes avec les images du moteur) ; branche `bench` du moteur = 0.7.64
  + nos 2 PR du moteur + ses options du banc (vblanks, surveillance, écritures, hasard natif, field-per-frame v4 adapté
  au calendrier des vblanks de la 0.7.64, son état sauvegardé). Compilée dans la VM par `scripts/bench_build.sh`
  (`C:/sc3/bench-engine`, `C:/sc3/build-bench`) et installée dans un dossier à part, `SC3 bench`, du même préfixe
  (`[port] folder` du banc ; disque et ELF liés depuis le dossier du jeu) : le jeu du joueur (`rae-support`) n'est pas
  touché. Réglages du banc ajoutés pour la 0.5.0 : `SC3_THX_FILM=1`, `SC3_WIDE_START=0` (départ en 4:3 comme le disque).
- Fidélité de PCSX2 en cas de doute (15/12, rappelé) : le banc reste rapide (rendu matériel de PCSX2) ; en cas de doute
  sur une différence, il propose de vérifier avec le rendu logiciel de PCSX2, le plus fidèle (le rejeu de la capture en
  rendu logiciel décidé le 12/12, son bouton dans le rapport, jamais imposé).
- En réserve (15/12, validé) : les interpréteurs de PCSX2 (EE, IOP, VU au lieu des recompilateurs) ne sont pas une
  option du banc : très lents (10 à 50 fois), surtout faits pour le débogage et moins entretenus. Ils ne serviront que
  si un écart de calcul semble venir de PCSX2 (un arrondi de nombre à virgule, par exemple) : un passage essayé sur ce
  cas précis avec `--pcsx2-set`, sans plus.

## Banc d'essai : A1, 15/12 (après-midi, tests 515 à 522)

- 0x4d7828 classé écart connu (ligne `loaded` de `state.txt`) : la divergence de 1161 n'en venait pas (516, 517).
- Points de reprise : gardés d'une version du banc à l'autre, ceux écrits au-delà d'une divergence supprimés, et une
  reprise qui diverge plus tôt que la dernière partie complète fait de la suivante une partie complète (515 était
  reparti d'un point écrit par l'essai raté du 514). `CP_VERSION` dans `replay.py` pour tout jeter à la main.
- File de tests : un fichier `queue/stop` arrête la requête en cours (actif au prochain lancement de la file).
- 1161 (erreur du banc) : le premier appui du combat était placé depuis le début de l'écran, alors que la logique du
  combat démarre 12 frames après dans PCSX2 contre 1 dans le portage : appui 10 frames trop tôt. Corrigé : avant le
  premier appui, PCSX2 avance image par image jusqu'au démarrage de l'horloge du match (518).
- 1425 (erreur du banc) : le script de manette du portage pousse le stick gauche avec la croix
  (`libs/pad.cpp`, `applyButtons`), la manette virtuelle de PCSX2 non. Corrigé : le stick suit la croix dans PCSX2
  aussi ; les mots de manette du jeu (0x473378...) redeviennent identiques (521). L'arrêt à 1425 reste : seul écart
  restant avant lui, 0x4751ec (PCSX2 0x3f7fffff, le portage 1.0). Piste : l'arrondi du FPU de l'EE (la PS2 et PCSX2
  arrondissent vers zéro, le portage au plus proche dans ses multiplications). Test 522 : PCSX2 réglé au plus proche.
- Règle 1 (deux repères de temps d'accord avant un appui) : sans effet pour l'instant, l'horloge du match 0x4ba6d0
  est dans les compteurs recopiés du portage à chaque frame. Un autre repère reste à trouver.
- Règle 2 : une divergence précédée d'un appui reçu par le jeu de PCSX2 à un autre espacement que dans le portage est
  signalée « THE BENCH, likely » dans le rapport.
- Options habituelles de `replay.py` appliquées par défaut (`--no-defaults` pour s'en passer) : une commande se
  réduit à `replay.py partie3-b050`.
- 0x4751ec n'est pas le stick : 0x4751e0 est un vecteur écrit par 0x102fa0 (VU0 en mode macro : VMULAw, VMSUBAx,
  VMADDx, soit a + (b - a) × s), composante w 1.0 dans le portage, 0x3f7fffff dans PCSX2. Le moteur arrondit
  l'additionneur du VU0 au plus proche (`ops_vu0.h`, d'après sa référence), PCSX2 vers zéro par défaut. Question
  pour les mainteneurs du moteur, pas un bug du portage. Les essais d'arrondi au plus proche dans PCSX2 (FPU : 522,
  VU0 : 524) n'ont pas fait passer l'arrêt.
- Le 1425 n'était atteint qu'en reprise : une partie complète s'arrête à 1298 (525, et 526 avec `fastCDVD`, sans
  effet). Mémoire des deux côtés (527) : à 1290 PCSX2 a encore une lecture de disque en cours (0x575790), à 1294
  0x46f2dc passe à 0x20b et 0x47665c à 0x528 (le portage ne l'écrit jamais : 0x46f2dc reste 0xa, test 528), et à
  1296 PCSX2 entre dans l'étape 6 de l'intro (0x4f2ee8, posée par 0x1a5f98 appelée de 0x1a5944) ; le portage y entre
  vers 1300 (test 529). L'intro suit des lectures et des sons, pas seulement la logique : même famille que les
  chargements. L'endroit de l'arrêt varie avec la durée réelle du passage (1296 avec relevés de mémoire, 1298 sans) :
  PCSX2 n'est pas tout à fait reproductible ici. Essai 530-531 : son de PCSX2 sans sortie (`Backend=Null`,
  `SyncMode=Disabled`), deux passages pour voir si l'arrêt devient stable.
- `replay.py --full` : une partie complète depuis le démarrage même avec `--auto-resume`.
- Mot de phase (`state.txt`, ligne `phase 0x4f2ee8 0x4`, l'étape de l'intro) : tant qu'il diffère entre les deux
  côtés, les compteurs sont laissés de côté pour retrouver la frame du portage où en est PCSX2 (vers l'avant
  seulement : vers l'arrière, l'intro immobile semblait identique à chaque frame et PCSX2 avançait sans fin, test 532).
  Lecture du mot par `read32` (une lecture de 4 octets par `read_block` bloquait PINE, tests 532-534, arrêtés par
  `queue/stop`).
- Aide après un changement de phase (test 536) : dans les 20 frames qui suivent, si 8 mots au plus diffèrent, ils sont
  donnés une fois du portage à PCSX2, avec la liste au rapport. 1298 passé, START de l'intro passé, combat comparé
  jusqu'à la frame 1770 (1er round, chrono à 49 : images identiques à 1547, mémoire des combattants identique).
- Arrêt à 1770 : les mêmes 6 mots du combattant 1 (0x4ba0d8...), qui semblent liés aux commandes. Un appui relâché
  une frame plus tôt dans PCSX2 (port 1747/1750/1757, PCSX2 2759/2761/2769 : écarts 3-7 contre 2-8). Piste : un
  compteur de frames de logique non recopié (0x51b1f0 ? 0x536c78 ?) pour placer aussi les relâchements. La règle 2
  comparait les écarts de manette depuis les menus (première paire déjà différente) : désormais depuis le calage du
  combat. Test 537 : partie complète pour le confirmer.
- Disque : `replay.py` supprime seul les dossiers de passages et de points de reprise inutilisés depuis 2 h quand il
  reste moins de 30 Go.
- À faire ensuite : le banc testé seul (une partie enregistrée et rejouée dans PCSX2), les captures du portage pas
  toujours de la bonne frame, un second enregistrement court pour contrôle.

## Banc d'essai : captures, A0 frame par frame, 15/12 (soir, tests 537 à 550)

- Captures du portage : l'affichage n'attendait pas la fin de la frame, une capture pouvait montrer la frame
  suivante sous le numéro de la précédente. Option du moteur `PS2X_LOCKSTEP=1` (`runtime/app/window.cpp`, active
  seulement si la variable est posée ; `port.py` la pose) : l'affichage attend la fin de chaque frame. Deux passages
  du portage donnent désormais 17 images sur 17 identiques au bit près (avant : 5 différentes). L'étiquette du portage
  sur les planches donne la frame réelle de l'image, en rouge si ce n'est pas celle demandée.
- Captures de PCSX2 : sa capture d'écran montrait l'image de la frame d'avant (mesuré : dans le combat, toujours la
  frame d'avant). `--pcsx2-shot-later 1`, désormais par défaut : la frame jouée et sa mémoire lue d'abord, la capture
  prise à la frame suivante. Planche de la frame 1547 : poses identiques. Contrôle sur chaque planche : la frame du
  portage la plus proche de l'image de PCSX2 (f-1, f, f+1) est indiquée quand ce n'est pas f. Reste : la capture de
  l'intro (1247) et celles des menus (235, 685, 930) encore à une frame près.
- Cache des passages du portage : il prenait l'empreinte du programme du joueur, pas celui de la version banc
  (`[port] folder`) ; des passages d'un ancien programme étaient réutilisés (test 543). Corrigé (`game_folder`).
- `port.py` du dépôt `bench` avait perdu `game_folder` (présent sur `tools/bench`) : `build.py` échouait. Rétabli.
- Ménage automatique : avant chaque passage, les dossiers de passages et de points de reprise inutilisés depuis 2 h
  sont supprimés (sauf les passages encore utilisés par le cache).
- A0, menus frame par frame (tests 547 à 549) : un passage du portage de plus surveille à chaque frame des menus
  les compteurs des menus et les mots des curseurs ; PCSX2 comparé à chaque frame qu'il joue, calé sur l'écran
  (différence des compteurs prise à la première frame comparée de l'écran). Résultat : logique des menus de PCSX2 à
  0 à 2 frames de celle du portage selon l'écran ; seuls écarts : 0x5bc468 et 0x614e70, un compte des appuis reçus,
  décalé d'une frame autour de chaque appui (PCSX2 le prend une frame avant ou après le portage), puis de nouveau
  égal. Mêmes choix des deux côtés. Les appuis des menus attendent l'image de PCSX2 : leur réception reste à une frame
  près. À affiner plus tard (placer l'appui sur la frame de logique), sans effet sur la suite.
- A1, 1770 : un appui d'une seule frame perdu dans PCSX2 (le portage : DROITE à 1609, bouton relâché à 1610 ; PCSX2 :
  les deux dans la même frame, après une frame rattrapée). Règle ajoutée : deux changements de manette jamais en moins
  de frames de PCSX2 que de frames du portage. Test 550.
- Tests 551 à 560 (soir) :
  - Lecture de la manette par le jeu : `scePadRead` (0x427700), appelée en 0x130934, remplit 0x4733a0 (8 octets).
    Essai `padread` (`state.txt`, désormais en commentaire, `--padread` pour l'utiliser) : l'appel neutralisé dans
    PCSX2 une fois le combat calé, et les 8 octets du portage écrits par le banc avant chaque frame. Arrêts à 1516,
    1551 ou 1552 selon le décalage (552 à 554), et en partie complète la course partait ailleurs dès l'intro (556).
    Laissé de côté pour l'instant ; essai 561 avec le décalage +1 (voir plus bas).
  - `--pcsx2-shot-later` : la version « capture demandée au moment suivant » faisait diverger à 1326 ; la version
    d'origine (une frame jouée en plus, suivie normalement) est remise.
  - `PAD_LATER` (chaque changement de manette une frame plus tard) : le premier appui du combat n'est plus pris
    (558). Laissé désactivé.
  - Règle d'espacement des changements de manette : après une attente de 2 frames (PCSX2 en avance, 1294), elle
    faisait avancer PCSX2 de 2 frames avant le START de l'intro (1326, tests 557 et 559). Désactivée (`SPACING_RULE`).
  - Nouveau contrôle : la copie de la manette du jeu (0x4733a0) comparée à chaque frame du combat. Dans PCSX2 elle
    change une frame avant celle du portage (relation normale : PCSX2 à f égal au portage à f + 1) ; écarts signalés
    au rapport. Constat (560) : la relation tient jusqu'aux START de l'intro, puis après les START répétés elle se
    décale par moments d'une frame (PCSX2 en retard), d'où l'appui d'une frame perdu et l'arrêt à 1770. C'est le
    délai variable de la manette virtuelle de PCSX2 ; piste : `padread` avec le décalage +1 (test 561).
  - Test 561 (`--padread --padread-shift 1`) : arrêt dès la première frame injectée (1515). Bilan de `padread` :
    décalage -1 → 1516, 0 → 1552, +1 → 1515 ; aucun ne fait mieux que la manette virtuelle (1770). Le jeu de PCSX2
    ne lit sans doute pas ce tampon au même moment de sa frame que le portage (ordre des tâches différent) : à
    étudier dans le code du jeu avant de reprendre cette piste (où la logique des combattants lit 0x4733a0, et à quel
    moment de la frame `scePadRead` est appelée).
- État au soir du 15/12 : A1 s'arrête à 1770 (1er round), cause connue (délai de la manette virtuelle de PCSX2 qui
  varie d'une frame après les START répétés de l'intro), outils en place pour la voir frame par frame (contrôle de
  la copie de la manette). Prochaines pistes, dans l'ordre :
  1. Lire dans le code du jeu où et quand la logique des combattants lit la manette (0x4733a0 et ses copies
     0x473378...), pour savoir à quel moment injecter.
  2. Sinon : quand la copie de la manette de PCSX2 se décale (contrôle), recharger l'état sauvé avant l'appui et le
     refaire une frame plus tôt ou plus tard (le mécanisme `press_state` existe pour les appuis ; l'étendre aux
     relâchements).
  3. Rendre les START de l'intro sans répétition (cause du décalage) : ils sont répétés parce que la lecture du
     disque de PCSX2 est plus lente ; le mot de phase et l'aide après un changement de phase pourraient suffire.

## Banc d'essai : A1, 16/12 (tests 563 à 587)

- **Manette par la table (`padtable`)** : l'appel du jeu à `scePadRead` (0x130934) est détourné dans PCSX2 vers un
  petit code écrit par le banc (0x1d7fe00), qui recopie dans le tampon du jeu les octets de la manette du portage
  rangés dans une table (0x1d80000) selon l'horloge du combat (0x4ba6d0). C'est le principe des TAS : l'appui donné au
  moment où le jeu lit la manette, réglé sur le jeu et non sur l'émulateur. Décalage d'une frame (la case d'une
  valeur d'horloge reçoit les octets de la frame suivante du portage) : le CERCLE de 1168, jamais pris jusque-là,
  passe (563 à 565). Avec la table, le banc ne réappuie plus sur la manette virtuelle (le jeu ne la lit plus).
- La table est tenue à jour 30 frames autour de la frame jouée (et non plus phase par phase, en retard au saut
  d'horloge de 1325, test 572).
- **Changements d'étape** : si PCSX2 est encore dans l'étape que le portage vient de quitter, il est joué seul jusqu'à
  30 frames pour la rattraper (575 : 7 frames au « FIGHT » de 1324). Un redémarrage de l'horloge du combat compte
  aussi comme un changement d'étape (1378). Après un changement d'étape, jusqu'à 16 mots donnés du portage, 3 fois au
  plus (les six drapeaux d'intro 0x4ba0d8… allumés 3 frames après chaque étape, plus tard dans PCSX2).
- **État de l'étape donné (`phasestate`)** : l'intro du combat dure 6 à 7 frames de plus dans PCSX2 (ses chargements)
  et ses combattants y jouent des frames d'animation de plus ; au « FIGHT », leur état diffère. Un passage du
  portage de plus (passage 5) garde sa mémoire à chaque changement d'étape du combat (20 dans l'enregistrement) ; quand
  PCSX2 atteint l'étape en retard, il reçoit l'état des combattants du portage (`phasestate 0x4b5000 0x3d000`,
  12 830 mots au « FIGHT »), puis 0 mot d'écart (578). Aide née des chargements, à classer en D1 ; le rapport dit
  combien de mots sont donnés.
- **Horloge bloquée** : au début du round, l'horloge reste à 0 de 1509 à 1514 (six frames sur une case de la table,
  arrêt à 1515). Essais : la table selon le compteur de frames du jeu (0x473e08, `padtick`, 581 à 583 : 1337 au mieux,
  ce compteur compte les rafraîchissements de l'écran et saute de 2 quand la logique de PCSX2 est en retard) ; puis
  l'horloge avec le compteur pour départager (`padhold`, 584 : 1320 ; 585 : 1515, CARRÉ lu une frame trop tôt). Dernier
  essai (586) : le petit code compte lui-même ses lectures de la manette (idée des TAS : par lecture et non par frame).
- Ordre des arrêts : 1213 (563), 1325 (565 à 574), 1333 (575, 576), 1327 (578), 1380 (579), 1515 (580, 585).
- **Idées reprises d'ailleurs (16/12)** :
  - TAS : boutons au moment de la lecture (fait) ; par lecture plutôt que par frame (mesure en cours : le banc note
    le nombre de lectures contre le compteur de frames tous les 25 frames, pour savoir si SC3 lit la manette pendant
    ses chargements) ; drapeau « le jeu accepte les commandes » (à chercher : les six drapeaux d'intro ?).
  - Netplay (« sync test » de GGPO) : le combat joué deux fois par le portage, les blocs comparés frame par frame,
    avant d'accuser PCSX2 (`--no-sync-test` pour s'en passer).
  - Débogage par rejeu : à chaque arrêt, les valeurs des mots en cause des deux côtés, et un passage du portage avec
    surveillance d'écriture sur le premier d'entre eux : ses dernières écritures, la fonction et son appelant
    (`--no-why` pour s'en passer).
- Corrigé en route : le nettoyage du disque effaçait les points de reprise de plus de 2 h (gardé : le dossier le plus
  récent de chaque enregistrement) ; `build.py --try` installait la version d'essai dans le dossier du banc (désormais
  dans le jeu Lutris) ; l'estimation « min left » compte tout l'enregistrement, pas le temps jusqu'à l'arrêt.
- Branches remises sur les versions officielles (16/12) : `master` des deux forks = version officielle ; `bench` des
  deux = version officielle + le banc ; branches des PR fusionnées supprimées.
- PR envoyées le 16/12 : jeu, `pr/debug-options` (onglet Debug : « 2D draw notes » et « Texture dump ») ; moteur,
  `render/texture-pack-memory` (« Texture pack memory » dans l'onglet Video, `texture_memory`, `PS2X_TEXTURE_MEMORY`).
  À faire plus tard : une PR « mesures de SC3 » (écrans et chargements, images lentes des combats) dans l'onglet Debug.
- Suite du 16/12 (tests 586 à 590) :
  - Bug du banc trouvé par le compteur de lectures (idée TAS) : l'appel détourné lit les 8 manettes possibles à chaque
    frame (deux prises, quatre sous-prises) ; le petit code de PCSX2 répondait aux 8 avec les octets du joueur 1 et
    « manette branchée ». Corrigé : seule la lecture du joueur 1 (tampon 0x4733a0) passe par la table, les autres
    vont au `scePadRead` du jeu. Arrêt reculé de 1515 à 1669 (588).
  - Mesure TAS (588) : une lecture de la manette du joueur 1 par frame, chargements compris. Ranger les boutons par
    lecture n'apporte donc rien à SC3. Règle pour D2 : au premier autre jeu, mesurer d'abord les lectures contre les
    frames (le compteur existe), et ranger par lecture si le jeu ne lit pas pendant ses chargements ou lit plusieurs
    fois par frame ; le tester sur ce jeu-là.
  - Sync test (587, 588) : le portage identique à lui-même sur les 4306 frames du combat.
  - « Qui a écrit » (587) : 0x4ba018 écrit par 0x1d6bb8 (appelé de 0x1d6358) ; (588) 0x4ba0d4 par 0x1b2160.
  - 1669 : juste avant, deux frames où la logique de PCSX2 n'a pas tourné (ses propres « lag frames », processeur
    émulé trop lent). Essai 590 : `EECycleRate=3`. Essai 589 : le drapeau « le jeu accepte les commandes ».
  - Tour des idées empruntées fait (TAS, netplay, débogage par rejeu, vérification des processeurs) ; le reste est en
    E7 à E12.
  - Essai 590 (`EECycleRate=3`, processeur émulé de PCSX2 accéléré) : arrêt plus tôt (1263, 83 mots en pleine
    intro, allure d'un écart de chargement). Le portage n'a pas de notion de vitesse de processeur ; accélérer PCSX2
    l'éloigne d'une vraie PS2. Écarté, `EECycleRate=1` gardé.
  - Essai 589 (drapeau « le jeu accepte les commandes », idée TAS) : relevé du portage de 1280 à 1530. Les six mots
    0x4ba0d8… suivent les animations (allumés 4 frames après chaque étape, éteints ensuite) ; les commandes des
    combattants (0x4ba018) changent à d'autres moments (1324, 1337, 1498). Pas un verrou des commandes : écarté pour
    SC3, idée gardée pour d'autres jeux.
  - Le banc continue désormais sur chaque écart (par défaut) : ligne `DIFFERENCE n` (frame, mots), valeurs du portage
    recopiées dans PCSX2, résumé `DIFFERENCES` à la fin ; arrêt seulement si PCSX2 quitte l'enregistrement ou après 200
    écarts (`--no-keep-going` : arrêt au premier). Toujours la même frame comparée des deux côtés. Ce que la
    comparaison laisse de côté (derniers bits des nombres à virgule, pointeurs rangés ailleurs, pointeur présent d'un
    seul côté, +0 et -0) est compté et montré à la fin du rapport, plus rien en silence.
- Tests 591 à 604 (16/12, Harry absent, le banc continué seul) :
  - Méthode « par lecture » (`--pad-key read`, ou `padkey read` dans `state.txt`) : le petit code compte les lectures
    du joueur 1, chaque lecture prend la manette suivante du portage. Sur SC3 (une lecture par frame), elle doit
    donner la même chose que l'horloge : 592, arrêt à 1669 comme l'horloge (588) ; décalage 0 : 1170 (593). Validée.
  - Sécurité : si le compteur de frames du jeu dans PCSX2 ne bouge plus, PCSX2 est laissé tourner seul jusqu'à 60 s
    (attente d'un chargement ou de la carte mémoire), puis le banc s'arrête en le disant (`Stuck`), avec la mémoire
    de PCSX2 (`ram/pcsx2_stuck.bin`). 591 était resté bloqué 30 min sans rien écrire.
  - Points de reprise : ceux écrits avant une correction du petit code ou du recalage gardaient l'ancien état
    (8 manettes, 595 ; reprise qui réécrivait le petit code en pleine horloge bloquée, 597). `CP_VERSION` monté à
    chaque fois ; à la reprise, un petit code déjà en place est gardé tel quel.
  - Le recalage d'étape (`phasestate`) ne recopie plus de pointeur du portage (les tas sont rangés autrement).
  - Blocage de PCSX2 au premier coup du combat (port ~1664, 591 à 601) : sans la table des boutons, plus de blocage
    (602, jusqu'à 3997 avec 200 écarts notés, les appuis de la manette virtuelle décalés). La mémoire de PCSX2 au
    blocage (601) montre le petit code et la table (0x1d7fe00, 0x1d80000) écrasés par le jeu : la zone, vide à 1550,
    sert au premier coup. Déplacés dans le corps mort de 0x153ef0 (rendu inactif par la ligne `skip`, 784 octets) :
    petit code à 0x153ef8, table de 64 cases à 0x153fe0, réécrite 3 frames autour de la frame jouée. Le petit code
    fait aussi la vraie lecture du joueur 1 et ne remplace que boutons et sticks (octets 2 à 7), l'état et le mode de
    la manette restant ceux de la vraie lecture. Test 604 : plus de blocage, arrêt à 3627 seulement sur la limite de 200 écarts ; combattants identiques aux images 2147 à 3347, 194 appuis du combat à l'heure.
  - Test 605 (limite d'écarts retirée, tous toujours comptés et listés) : **le banc va au bout de l'enregistrement
    (5428) sans s'arrêter**, repris du point de 3347. 535 écarts notés, presque tous dans le bloc 0x4b9fc8
    (0x4ba018 à 0x4ba354). Combattants identiques à 3347 et 3647, différents de 3947 à 5147 (3 à 5 mots) :
    à 4247 (présentation de la manche suivante) PCSX2 n'est pas au même point de la caméra que le portage, et à 5147
    (même chrono, 48) les postures diffèrent légèrement. Le relevé de manette signale aussi un appui différent
    (PCSX2 4335 / portage 1837). Reste à trouver la cause de ces écarts (aide de chargement entre manches,
    bloc 0x4b9fc8).
  - Cause du retard de la fin (605) : à 4096 (chargement du combat suivant), PCSX2 ne rejoignait pas l'étape du
    portage en 30 frames (attente plafonnée), puis restait quelques frames derrière jusqu'à la fin (même animation à
    un autre moment, image 17). L'attente va maintenant jusqu'à 900 frames (`PHASE_WAIT_MAX`), le regard en arrière
    sur la valeur d'étape restant de 30. Le relevé de manette, après une reprise, part du point de reprise (sinon
    fausse alerte « not the same buttons »). Points de reprise effacés (`CP_VERSION` 8). Test 606 : attente de 74 frames à 4096, la présentation du combat suivant au même moment des deux côtés ; 666 écarts.
  - Encore à voir : écarts juste après la fin de manche (3613 à 3703, 0x4ba0b4/0x4ba10c/0x4ba160/0x4ba1b8, deux
    entrées de 0xac octets, PCSX2 à 1 et le portage à 0, écrits par 0x1b2160) et étape décalée vers 3892 à 3925.
  - 607 : chaque ligne d'écart donne les valeurs des deux côtés. Les mots qui diffèrent sont des octets à 0/1/ff
    rangés en petits tableaux par combattant (historique de touches, semble-t-il), pas des compteurs.
  - 608 (arrêt au premier écart) : la manette vue par le jeu de PCSX2 avec la clé par horloge décalée d'une frame
    de temps en temps (écarts 5/6, 20/21, 52/53 frames entre deux changements) et un appui de trois boutons manqué à
    3505 : la cause des écarts de fin de manche (3563). C'est le banc.
  - 609 et 611 (clé par lecture, `padkey read` maintenant par défaut pour SC3) : 385 écarts au lieu de 666,
    combattants identiques jusqu'à 3647 (2447 compris). Décalage PCSX2/portage des changements de manette fixe
    (956 frames) hormis un appui d'une frame manqué à 3504. Deux passes identiques (le banc est reproductible).
  - 610 : une reprise par lecture se recalait de 3 frames (arrêt à 3352). Le recalage est maintenant gardé dans le
    point de reprise (`CP_VERSION` 9). La clé de manette fait partie de la clé des points de reprise.
  - Premier écart restant : 3487, manette inchangée depuis 3447 des deux côtés (0x4d7798 : PCSX2 0, portage
    0x2000). Tests 612 à 618 :
    - 612 : la reprise par lecture arrive au même premier écart (3487) que la passe complète. L'analyse d'arrêt ne
      se faisait pas dans une passe reprise (mémoire du recalage absente) : corrigé.
    - 613 : 0x4d7798 est le masque « bouton nouvellement appuyé » du combattant 2 (fonction 0x2439fc,
      (courant ^ précédent) & courant), Maxi joué par l'ordinateur. Manette du joueur (octets 0 à 7, sticks compris)
      inchangée de 3447 à 3500 des deux côtés.
    - 614 (`--give-floats`, les flottants des blocs comparés recopiés du portage) : même arrêt. 615 et 616 (compteurs
      de frames du jeu donnés du portage) : le banc perd sa place (0x473e08 est son repère de frame), abandonné.
    - 617 et 618 (`--why-word`, surveillance d'écriture sur un mot quelconque) : l'entrée de l'ordinateur vient de
      l'objet 0x525104 (+0x15e8 : 1 dans le portage, 0 dans PCSX2). Dans cet objet, des flottants de l'IA diffèrent
      déjà au-delà des derniers bits (+0x18, +0x20, +0x16cc à +0x16e0), et la fin de l'état aléatoire 0x4b5c3c
      diffère (tirages en nombre différent pendant la frame). Piste : les arrondis du FPU (positions 0x4d7ae0 à
      quelques bits près depuis 3370) font prendre une autre décision à l'IA. Ce serait un écart du portage
      (précision des calculs flottants), pas du banc.
  - Tests 619 à 632 (16/12, après-midi) :
    - 619 (`--follow-all`, hasard du portage donné à chaque frame) : même premier écart à 3487 ; le hasard n'en est
      pas la cause. 620 : l'objet d'entrée de l'ordinateur (0x525104, ajouté aux blocs comparés) diffère dès 3349,
      flottants écrits par 0x1fb5cc après des calculs VU0 (soustractions, produits vectoriels).
    - 621 (`VU0.Roundmode=0` dans PCSX2) et 622 (réglage normal) : résultats identiques, le réglage de PCSX2 sans effet.
      Leurs 799 écarts viennent de l'objet ajouté aux comparaisons (premier à 1624), pas de l'arrondi.
    - Option du moteur `PS2X_VU0_ADD=truncate` (additions du VU0 tronquées comme celles du FPU, désactivée par défaut),
      branche `vu0-add-option` du fork du moteur, retirée de la branche `bench` en attendant un test propre.
    - 622, 625, 627 (même code ou presque) : résultats différents. Cause mesurée : le recalage de la manette par
      lecture (après l'attente d'étape à 1324) tombait sur la lecture …097 ou …096 selon l'instant de la pause
      (lecture de la frame faite ou pas encore) ; avec …096 un écart sur les entrées du combattant 1 à 1336.
      Correction : le petit code note à chaque lecture le compteur de frames du jeu (table−20), le recalage en
      tient compte (`CP_VERSION` 10). 628 : l'écart de 1336 disparaît.
    - 628 et 629 (même code) : identiques sur les 655 premiers écarts, séparés à 4014. Les rattrapages de frames
      (logique du jeu sautée par PCSX2) varient d'une passe à l'autre ; le recalage de la manette est refait après
      chaque rattrapage (630). 631 : même code que 630, contrôle de reproductibilité.
    - 632 : test témoin. `PS2X_POKE=1400:4ba2f8=00abcdef` (un mot nul du bloc du combattant 1 écrit dans le portage à
      la fin de sa frame 1400) ; attendu : premier écart à 1400 (±1) sur 0x4ba2f8 seul, rien de nouveau avant.
  - Tests 633 à 648 (16/12, soir) :
    - 633 à 636 : clé « logic » (compteur de frames de logique 0x473e10) : la clé bouge à 1294, 1340, 1355, 1522,
      1025 écarts : gardée en option (`--pad-key logic`), pas par défaut. 633 recalé avant la première lecture du
      petit code : corrigé.
    - 637 à 641 : **reproductibilité prouvée** depuis un même point de reprise (frame 1168) : 639, 640 et 641
      identiques (799 écarts, même résumé). Depuis le démarrage, les menus se jouent en temps réel (attente des
      chargements) et varient d'une passe à l'autre : la comparaison de deux passes se fait depuis un point de reprise,
      comme pour les TAS.
    - Le fichier `queue/stop` arrête aussi la demande suivante si elle démarre avant qu'il soit retiré (637 perdu).
    - 642 à 645 : option `PS2X_VU0_ADD=truncate` (branche `bench` du moteur, désactivée par défaut) testée depuis un
      même point de reprise : 847 écarts avec et sans, premier écart à 1624 dans les deux cas (0x5267d8 : PCSX2
      3d95e91f, portage 3d95e66a sans, 3d95e68a avec). L'arrondi des additions du VU0 n'est pas la cause.
    - Option `--cp-any-port-env` : les points de reprise partagés par des passes qui ne changent que les réglages du
      portage.
    - Remontée d'un écart : option du moteur `PS2X_READ_WATCH_FN=<fonction>:<frames>` (lectures d'une fonction sur des
      frames données, désactivée par défaut), la frame dans les lignes de `PS2X_WRITE_WATCH`, et `replay.py --trace
      ADDR@FRAME` (qui écrit le mot pendant la frame, ce que la fonction a lu, lesquelles de ces valeurs différaient
      déjà avant la frame ; avec `--dumps FRAME`). Premier essai : 648 sur 0x5267d8 à 1624.
    - File du banc : un seul `bench_queue.py` à la fois (verrou), une demande coupée par un arrêt de l'ordinateur
      relancée une fois au redémarrage ; la file se lance à la main (icône), pas au démarrage de la session.
  - Tests 649 à 667 (16-17/12, nuit) :
    - 649 : captures de PCSX2 prises en pause (`--shot-paused`) : le décalage image/mémoire n'est pas constant pour
      autant (0 à 1547 et 5147, −1 ou plus à 3647).
    - 650 à 653 : option du moteur `PS2X_NO_NATIVE=<bibliothèques>` (branche `bench`, désactivée par défaut), qui laisse
      les fonctions de ces bibliothèques au code du jeu et note dans le journal du portage celles répondues en natif.
      651 : pour SC3, `sqrt`, `__ieee754_rem_pio2f`, `__kernel_sinf` et `__kernel_cosf` sont répondues en natif
      (bibliothèque libm). 652 (natives) et 653 (`PS2X_NO_NATIVE=libm`, vérifié dans le journal) : premier écart à 1624
      dans les deux cas, mêmes valeurs au bit près (0x5267d8 : PCSX2 3d95e91f, portage 3d95e66a), mêmes écarts à 1688
      et 1745, 1804 écarts chacun. Les fonctions mathématiques natives ne sont pas la cause.
    - Option `replay.py --until FRAME` : PCSX2 arrêté après la frame donnée, pour un test sur une seule question
      (656 : environ 4 minutes au lieu de 25). Hors de la clé des points de reprise.
    - 654 et 655 : mémoires entières à 3641, 3643, 3645 et 3647. Sur les 4131 nombres flottants qui bougent et dont la
      frame la plus proche se décide nettement, 3499 sont ceux du portage à 3647 : la mémoire de PCSX2 est à la bonne
      frame. Fenêtre de recherche de l'image élargie à f−4..f+1 (655) : l'image la plus « proche » au bord de la
      fenêtre (3643), la mesure par différence de pixels n'étant pas fiable ici ; fenêtre remise à f−1..f+1.
    - Hors des blocs vérifiés, des zones diffèrent : 0x46ea50 et 0x46ec10 (matrices, deux copies, par exemple
      0x46ea50 −505,41 dans PCSX2 contre −579,95 dans le portage), 0x4bb830 à 0x4bd2b8 (matrices des combattants), etc.
      659 : la zone 0x46ea40-0x46f830 diffère déjà à 1623 (113 mots). Les images de 3647 diffèrent par l'état du jeu,
      pas par l'instant de la capture.
    - 660 : cette zone ajoutée aux blocs vérifiés : 0x46ea40/0x46ea44 sont des compteurs que seul PCSX2 fait avancer (0
      dans le portage), et au chargement du combat (1279-1294) un côté y a des pointeurs où l'autre a des flottants ;
      les valeurs du portage données à PCSX2 cassent son combat (combattant 1 à 151 mots d'écart à 1292, arrêt à 17
      écarts). Retirée : à comparer sans donner les valeurs, pas comme un bloc vérifié.
    - Non-régression après ces changements : 656, 657 et 662 identiques (16 écarts jusqu'à 1777, même empreinte) ;
      témoins 658 et 663 : `PS2X_POKE` à 1400 trouvé à 1400 sur 0x4ba2f8 seul.
    - Le sinus-cosinus 0x100ac0 qu'appelle l'IA (0x242b28) lance le microprogramme VU0 0x38 (`vcallms`), traduit dans
      `bozo/port/sc3_vu0.cpp` avec l'arithmétique VU0 du moteur : sommes et produits arrondis au plus proche (l'option
      `PS2X_VU0_ADD=truncate` des tests 642-645 ne touchait que les sommes). 665 à 667 : option du moteur
      `PS2X_VU0_MATH=chop` (sommes et produits de nombres normaux arrondis vers zéro, comme PCSX2 avec son arrondi VU
      « Chop / Zero » ; désactivée par défaut), puis test depuis 1247 avec et sans.
    - 666 et 667 : `PS2X_VU0_MATH=chop` ne change que les derniers bits de 0x5267dc et 0x5267e0 ; 0x5267d8 reste
      3d95e66a (PCSX2 3d95e91f), comme sans l'option (667). L'arrondi du VU0 n'est pas la cause.
  - Tests 668 à 688 (17/12, nuit) :
    - Option `replay.py --trace-fn FN@FRAME` : les mots lus par une fonction pendant une frame qui différaient déjà
      avant (mémoires de `--dumps FRAME`), classés par fonction, pile exclue (au-dessus de 0x1f00000). L'adresse lue
      est rattachée à `ctx->pc`, qui vaut l'entrée de la fonction puis l'adresse de retour après chaque appel : une
      fonction qui appelle une autre avant toute lecture (0x1fb540) ne montre rien sous son entrée (668 à 670). Option
      du moteur `PS2X_READ_WATCH_FN=<début>-<fin>:<frames>` (674) : toutes les lectures faites sous une étiquette
      comprise entre deux adresses, et `--trace-fn DÉBUT-FIN@FRAME`.
    - Le test 648 (trace de 0x5267d8) n'avait vu que les lectures de 0x242b28 avant son premier appel : ses
      conclusions (« entrées toutes égales ») ne valaient que pour ces lectures-là.
    - Une valeur d'option (`--trace-fn 1fb380-1fbb5c@1624`) entrait dans la clé des points de reprise : chaque trace
      repartait du démarrage, où l'écart tombe à 1626 au lieu de 1624 (675, 676, 680 à 682 tracés à la mauvaise
      frame). Corrigé : les valeurs des options exclues de la clé le sont avec elles.
    - 680 (0x1fb380-0x1fbb5c, la requête de terrain appelée 8 fois par l'IA) : 32 mots lus, aucun déjà différent.
    - 683 : mémoires entières de 1250 à 1623 (reprise à 1247). L'IA lit la position des combattants à +0x4190..+0x421c
      de leurs objets (0x4b7f40 et 0x4d5730). Ces mots, hors des blocs vérifiés, diffèrent de quelques derniers bits
      dès 1300 et l'écart grandit : 0x4bc150 à 4 pas à 1350, 20 à 1500, 91 à 1600 (PCSX2 3e84ebe9, portage 3e84ec44) ;
      0x4d9940 de même. Les blocs vérifiés des combattants restent égaux jusque-là. L'écart de l'IA à 1624 vient de
      cette dérive des positions, déjà là bien avant.
    - Positions ajoutées aux blocs vérifiés (`fighter-1-position` 0x4bc0d0, `fighter-2-position` 0x4d98c0, 0x90
      octets chacun).
    - 685 : rien de changé (mêmes 530 flottants tolérés que 656) : la passe du portage gardée en cache datait d'avant
      l'ajout des blocs, leur mémoire n'y était pas, et un bloc sans mémoire du portage était sauté sans rien dire.
      Corrigé : les lignes de `state.txt` entrent dans la clé du cache des passes du portage, et un bloc vérifié sans
      mémoire du portage est signalé.
    - 688 (positions vraiment comparées) : premiers derniers bits d'écart à 1296 (0x4bc120 : PCSX2 bfd95810, portage
      bfd9580f), premier écart au-delà de 64 pas à 1514 (0x4d9934, 0x4d9948), puis 1526-1532 ; l'IA toujours à 1624
      avec les mêmes valeurs. 689 identique à 688 ; témoin 690 : `PS2X_POKE` trouvé à 1400 sur 0x4ba2f8.
    - 691 (`--give-floats`, 2501 flottants remis à la valeur du portage) : 0x5267d8 à 1624 passe de 3d95e91f à
      3d95e8df dans PCSX2, toujours loin du portage (3d95e66a). La dérive des positions n'explique pas l'écart de l'IA.
    - Les mémoires entières (`--dumps`) changent la frame du premier écart d'une même reprise : 1624 sans (677, 678,
      685, 686), 1625 avec les 9 mémoires de 683, 1626 avec celle de 684. À comprendre : les traces se font avec
      `--dumps`, donc à une frame qui peut ne pas être celle de l'écart.
    - Écartés à ce jour pour l'écart de l'IA à 1624 : fonctions mathématiques natives (653), arrondi des sommes du
      VU0 (642-645), arrondi des sommes et produits du VU0 (666), dérive des positions des combattants (691).
    - 692 à 694 : une mémoire entière prise à 1500 (692) ou à 1700 (693) ne change rien (identiques à 688). Prise à
      1623 (694), elle décale l'écart de l'IA à 1625 avec exactement les mêmes valeurs (3d95e91f / 3d95e66a) : la
      pause de la copie juste avant décale d'une frame l'alignement de PCSX2, pas le calcul. Une trace à la frame
      de l'écart se lit donc à la frame où l'écart apparaît dans la même passe.
    - 695 à 699 : option du moteur `PS2X_FPU_MATH=chop` (sommes, produits et quotients du FPU de nombres normaux
      arrondis vers zéro, comme PCSX2 avec son arrondi EE « Chop / Zero » ; désactivée par défaut), testée seule et
      avec `PS2X_VU0_MATH=chop`, depuis la reprise de 1247.
      Résultats : 696 (nouvelle compilation, sans l'option) comme 688. 697 (`PS2X_FPU_MATH=chop`) : plus d'écarts (187
      contre 165, derniers bits d'écart dès 1168), 0x5267d8 à 1624 : PCSX2 3d95e94a, portage 3d95e61f. 698 (FPU et VU0
      vers zéro) : 245 écarts, premier à 1328, 0x5267d8 : 3d95e8f5 / 3d95e5b4. L'écart de l'IA reste d'environ 800 pas
      quel que soit l'arrondi : ce n'est pas une question d'arrondi (ni FPU, ni VU0), mais une entrée ou un ordre de
      calcul différent. Les deux options restent désactivées.
  - Tests 700 à 706 (17/12, matin) :
    - 700 : passe entière depuis la reprise de 1247 avec la vérification des positions : 2635 écarts (les positions
      à quelques dizaines de derniers bits en font une grande partie).
    - 701 : avec une mémoire prise à 1624, l'écart de l'IA tombe à 1626. Cause : la mémoire était prise avec une
      capture d'écran de PCSX2, et la capture joue une frame. Corrigé : `--dumps` sans capture, `--dump-shots` pour
      l'avoir. 702 (mémoire à 1623) : identique à 688, écart de l'IA à 1624.
    - 703 (trace de l'IA à la bonne frame) : 61 mots lus, un seul différait déjà avant la frame, 0x4d9854 (PCSX2
      be5a8094, portage be5a808e). Les mots écrits pendant la frame avant d'être lus (positions) n'y figurent pas :
      `--trace-fn` donne aussi, avec `--dumps FRAME,FRAME+1`, les mots dont la valeur lue n'est pas celle de PCSX2
      à la fin de la frame (706).
    - 704 identique à 688 ; témoin 705 : `PS2X_POKE` trouvé à 1400 sur 0x4ba2f8.
    - 706 (trace de l'IA à 1624, mots différents au moment de leur lecture) : 9 mots, tous des positions des
      combattants, à quelques derniers bits d'écart : 0x4bc150 (PCSX2 3f90fce4, portage 3f90fcde, 6 pas), 0x4bc158
      (52 pas), 0x4d98a0 et 0x4d98d0 (27 pas), 0x4d98a8 et 0x4d98d8 (54 pas), 0x4d9854 (6 pas). Rien d'autre : l'IA
      reçoit les mêmes entrées à quelques dizaines de derniers bits près (écart relatif d'environ 1e-5) et rend un
      écart d'environ 800 pas (environ 5e-4) : un facteur d'environ 35, dans ses calculs (direction vers l'adversaire,
      requête de terrain sur 8 directions). Les positions sont recalculées à chaque frame des deux côtés : les
      remettre à la valeur du portage en fin de frame (691) ne supprime pas l'écart dans la frame suivante.
    - 707 (trace du premier dernier bit d'écart des positions, 0x4bc120 à 1296) : écrit par 0x1dd920
      (`add.s` : position + déplacement rendu par 0x1dd628), position égale des deux côtés avant la frame (bfd978d4),
      résultat PCSX2 bfd95810, portage bfd9580f. Aucune entrée hors pile différente avant la frame : le premier écart
      naît d'un calcul fait autrement dans la frame (le déplacement de 0x1dd628, ou l'addition elle-même). 708 et 709
      identiques à 688.
    - Le banc garde maintenant le journal de PCSX2 (`pcsx2.log` dans le dossier de la passe), pour lire les réglages
      de la base de jeux qu'il applique à SC3 (arrondi et bornage du FPU et des VU, d'après le wiki de PCSX2).
    - 711 : la sortie de PCSX2 ne contient pas ses réglages. Le banc écrit maintenant le journal de PCSX2
      (`emulog.txt`) dans le dossier de la passe (réglage remis après). 712 : PCSX2 2.8.2 signale « Le EE FPU
      Rounding Mode n'est pas défini sur sa valeur par défaut » et de même pour le VU0 ; sa base de jeux applique à
      SC3 : bornage VU0 et VU1 en mode 2, correctif `EETiming`, `alignSprite`, `nativeScaling`.
    - 714 (`probe.py --cpu-settings`) : `FPU.Roundmode = 0` et `VU0.Roundmode = 0` (au plus proche ; défaut 3, vers
      zéro). Cause : des `--pcsx2-set` de tests précédents (arrondi au plus proche pour une passe) n'étaient pas
      remis quand une adresse était ignorée des deux côtés, ce qui est toujours le cas pour SC3 (0x153ef0) :
      `restore` était remplacé au lieu d'être complété. Corrigé. Toutes les comparaisons depuis ces tests ont été
      faites avec un PCSX2 arrondissant au plus proche.
    - 715 : `probe.py --cpu-settings --default` (copie de PCSX2.ini gardée, clés retirées : défauts de PCSX2).
      `CP_VERSION` 12 : points de reprise faits avec l'ancien arrondi abandonnés. 716 : passe depuis le démarrage,
      717 et 718 : reproductibilité, 719 : témoin, 720 : portage avec `PS2X_FPU_MATH=chop` et `PS2X_VU0_MATH=chop`
      face au PCSX2 par défaut.
    - Résultats avec le PCSX2 par défaut (arrondi vers zéro) :
      - 716 (depuis le démarrage), 717 et 718 (depuis la reprise de 1247) : identiques (142 écarts jusqu'à 1760,
        même empreinte). Plus d'écart de l'IA à 1624 ; premier écart à 1329 (position du combattant 2, 0x4d9924), dans
        le bloc de l'IA à 1765 seulement (0x52511c, quelques dizaines de pas) ; 8523 flottants à quelques derniers
        bits d'écart, dès 1168 ; des valeurs minuscules d'un côté et 0 de l'autre (0x4bc128 : 30000000 / 00000000).
      - 719 : témoin trouvé à 1400 sur 0x4ba2f8.
      - 720 (portage avec `PS2X_FPU_MATH=chop` et `PS2X_VU0_MATH=chop`) : 102 écarts, 6475 flottants à quelques
        derniers bits, premier écart à 1467 ; mais un écart de l'IA revient à 1624 (0x5267d8 : PCSX2 3d95e634,
        portage 3d95e5b4, 128 pas). Ni l'un ni l'autre réglage ne suit PCSX2 au bit près.
  - Tests 721 à 726 (17/12, après-midi, PCSX2 par défaut) :
    - 721 (trace de 0x4d9924 à 1329) : écrit par 0x1e4ef0 (appelé de 0x1dbd28) ; 14 de ses 26 mots lus différaient
      déjà avant la frame, hors des blocs vérifiés, dont 0x4bc1a4 (PCSX2 b9c4c400, portage 3b9db220 : signe opposé)
      et des matrices 0x4c0a90, 0x4c4a90, 0x4da210, 0x4de210 à quelques derniers bits.
    - 722 (trace de 0x4bc128 à 1422) : écrit 6 fois par 0x1e4e48 (appelé de 0x1dbcf4), dernière valeur 0 dans le
      portage, PCSX2 30000000 ; avant la frame PCSX2 ba83126f, portage ba83126e.
    - Les deux passes signalent aussi des écarts d'intervalle entre changements de manette vus par le jeu (pad.txt) :
      9 sur 31 jusqu'à 1760 (717), par exemple le changement 7 : 16 frames après le précédent dans PCSX2, 13 dans le
      portage (frame 1337) ; le changement 6 : 71 / 70. À examiner : le jeu ne reçoit pas toutes les entrées aux mêmes
      frames des deux côtés.
    - Conservation : les 40 derniers dossiers de passes gardés quel que soit leur âge, et les 3 derniers résultats
      (`replay_<enregistrement>.<date>`) au lieu d'un seul. Les points de reprise toutes les 300 frames existent déjà
      pendant le combat ; il manquait une passe complète avec PCSX2 par défaut pour les créer (724).
    - Écarté (17/12) : l'enregistrement d'entrées de PCSX2 (Input Recording, fichiers `.p2m2`) à la place du code de
      manette du banc. Le format est simple (en-tête, puis 18 octets par manette et par image), mais d'après le code
      de PCSX2 sa lecture ne se lance que depuis son menu : aucune option de la ligne de commande ni commande PINE ;
      il compte aussi les images de l'émulateur, pas les frames du jeu. Gardé pour mémoire, non utilisé.
    - Planches de 724 vérifiées à l'œil (17/12) : bonnes sauf la 12 (3647 : même cadrage de caméra, mais l'effet
      à l'écran diffère) et la 13 (3947 : portage déjà noir, l'image choisie est sa frame 3957, PCSX2 encore sur
      l'image du fondu). Mémoire des combattants à 2 mots d'écart dans les deux cas.
    - 727 (relevé `padreads.txt` : par image de PCSX2, manette vue, compteur de lectures du code de manette, frame du
      jeu à la dernière lecture) : à partir de la frame 1572 du portage (2525 de PCSX2), deux lectures dans une image
      puis aucune, en alternance, la frame du jeu +2 puis +0. Le portage : une lecture par image.
    - 728/729 (`--freerun 120` : PCSX2 laissé tourner seul depuis le point de reprise de 1514) : 120 images, 120 pas
      de 1, aucune paire. 730 (MTVU désactivé pour la passe, `EmuCore/Speedhacks vuThread`, remis après ; le journal
      n'a plus la ligne MTVU) : toujours 28 paires dès 2525. 731 (`--freerun-advance` : les mêmes images par la seule
      commande d'avance image par image de PCSX2, rien d'autre entre) : 32 lectures doubles, 33 nulles. C'est
      l'avance image par image de PCSX2 qui fait tourner le jeu par paires, pas le jeu ni le reste du banc. Les
      « intervalles » de manette différents (pad.txt) et l'appui « perdu » à 1609 viennent de là : le banc compte en
      images de PCSX2, le jeu en pas.
    - 732 : contrôle de chaque lecture de manette (l'entrée de la table lue à la lecture n, comparée aux octets de la
      frame du portage qu'elle représente selon le calage du banc) : 144 lectures sur 144 justes de 1514 à 1625.
      MTVU remis comme réglé dans PCSX2 (`--no-mtvu` pour le couper).
    - 733 (compteur de pas logiques du jeu, 0x473e10, relevé à chaque image) : dans PCSX2 il avance d'un pas par image
      même quand la manette est lue deux fois puis zéro ; mémoires entières : écart constant de 937 avec le portage à
      1600, 1601, 1602 et 1603. Les comparaisons tombent donc au même pas des deux côtés ; les entrées arrivent au bon
      pas (732) ; les intervalles « différents » et l'appui « perdu » de pad.txt viennent de la manette relevée une fois
      par image (la seconde lecture), pas du jeu. Ligne du rapport renommée en conséquence. Les écarts restants (2370 sur
      tout le combat en 724) ne s'expliquent donc pas par un décalage d'entrées ou de comparaison.
    - 734 et 735 : la « valeur de signe opposé » (0x4bc1a4 à 1328) est la différence de deux valeurs presque égales,
      chacune à quelques derniers bits près ; ces derniers bits diffèrent dès 1170 (une centaine de flottants par
      combattant), certains constants : 0x4bb840 (combattant 1 + 0x3900 ; PCSX2 3f59a903, portage 3f59a904),
      0x4bb844 (+0x3904 ; 3e4664df / 3e4664dd).
    - 737 (écritures de 0x4bb844 dans le portage) : écrit à chaque frame depuis 1127, toujours 3e4664dd. Lecture du
      code (0x1d8010-0x1d804c) : +0x3900 est `sqrt.s` de dx² + dz² (FPU), +0x3904 l'angle rendu par 0x100c08 (atan2, qui
      appelle un microprogramme VU0) puis 0x1a15a0.
    - Référence matérielle (ps2autotests, `tests/cpu/ee_fpu/sqrt.expected`, relevé sur PS2) : sqrt de 0x3fffffff donne
      0x3fb504f3, valeur arrondie au plus proche (vers zéro donnerait 0x3fb504f2). Le moteur arrondit `sqrt.s` au plus
      proche (r5900.md Q3) ; PCSX2 avec son arrondi FPU par défaut (vers zéro) donnerait 0x3fb504f2. Pour 0x4bb840 le
      portage a la valeur supérieure d'un pas : compatible avec « le portage comme la PS2, PCSX2 en dessous », à
      confirmer avec les entrées réelles (738 : trace de 0x4bb840 à 1170).
    - Les règles d'arrondi du moteur viennent des captures d'un portage de référence (TMB_Recomp), pas de la console
      (r5900.md, introduction) ; l'arrondi des additions du VU0 (au plus proche) n'a pas de relevé matériel publié
      (ps2autotests n'a, pour les VU, que clip, EFU, divisions et entiers). Projet ps2autotests inactif (dernier
      changement le 16/11/2019).
    - 738 (trace de 0x4bb840 à 1170) : écrit par 0x1d7e78 (appelée depuis 0x1d8040) ; aucun des 25 mots lus n'était
      différent avant la frame : l'écart naît dans la fonction. Calcul refait hors du jeu à partir de la mémoire de
      PCSX2 (`pcsx2_at_1170.bin`) : dx = 0x3f599999, dx² exact 0,72249994 ; arrondi vers zéro 0x3f38f5c1, au plus
      proche 0x3f38f5c2. Avec les produits vers zéro, la somme vaut 0x3f390ff7 et sa racine 0x3f59a903 (PCSX2) ; avec les
      produits au plus proche, 0x3f390ff8 et 0x3f59a904 (portage). La racine carrée donne le même résultat dans les deux
      règles : le premier écart est l'arrondi de `mul.s`, pas celui de `sqrt.s` (correction de la note précédente).
    - Référence matérielle (ps2autotests, `ee_fpu/muldiv.expected`) : `mul 1.0, 0x3fffffff` donne 0x3ffffffe alors que
      le produit exact 0x3fffffff est représentable ; la multiplication de la console n'arrondit donc pas au plus proche
      (elle peut même tomber un cran sous le résultat exact). La règle du moteur (r5900.md Q10, au plus proche) est en
      contradiction avec ce relevé ; PCSX2 (vers zéro) en est plus proche.
    - Réglage de comparaison ajouté au moteur (branche `bench`) : `PS2X_FPU_MUL=chop`, les seuls produits du FPU vers
      zéro. 739 : construction ; 740 : référence avec ce build (attendu : 142 écarts jusqu'à 1760) ; 741 : même passage
      avec `PS2X_FPU_MUL=chop`.

    - 739 : construction. 740 (référence avec ce build, reprise à 1247, jusqu'à 1760) : 142 écarts, premier à 1329,
      8523 flottants à quelques derniers bits près ; identique à 716-718. 741 (même passage, `PS2X_FPU_MUL=chop`) :
      138 écarts, premier toujours à 1329 (mêmes valeurs), 8133 flottants à quelques derniers bits près (−390). Les
      produits vers zéro ne suppriment pas la dérive : le premier flottant différent (0x4d9944, combattant 2 + 0x4214,
      dès 1168) reste. 742 : trace de 0x4bb840 à 1170 avec ce réglage ; 743 : écritures de 0x4d9944 dans le portage.
    - 742 : trace sans mémoire de PCSX2 (`--dumps` oublié), refait en 745. Sur 1168-1175, les blocs vérifiés n'ont que
      deux flottants différents par frame (0x4d9944 et 0x4d9948), avec ou sans `PS2X_FPU_MUL=chop`.
    - 743 (écritures de 0x4d9940-0x4d994f dans le portage) : écrit à chaque frame en 128 bits (`sqc2`) par 0x102fd0,
      appelée depuis 0x1e418c ; 0x102fd0 est une interpolation par le VU0 en mode macro, avec l'accumulateur
      (`vmulabc.w` ACC = a, `vmsubabc.x` ACC -= a·t, `vmaddbc.x` r = ACC + b·t), en place (a = destination
      0x4d9940). Le premier flottant différent des blocs vérifiés vient donc d'un calcul du VU0, pas du FPU. 744 : trace
      de 0x4d9944 à 1170, avec les mémoires des deux côtés, pour refaire le calcul selon chaque règle.
    - 745 (`PS2X_FPU_MUL=chop`, trace de 0x4bb840 à 1170) : le portage donne 3f59a903, comme PCSX2. La distance entre
      les combattants ne diffère plus : l'écart de 738 venait bien de l'arrondi de `mul.s`.
    - 744 (trace de 0x4d9944 à 1170) : 0x102fd0 (interpolation générique, appelée de nombreuses fois par frame) lit 120
      mots, dont 39 déjà différents avant la frame (tableaux 0x4755xx, à quelques derniers bits) : l'écart de 0x4d9944
      vient d'en amont, pas de cette interpolation seule.
    - Décision (17/12) : ne plus remonter les écarts d'arrondi un par un. Le banc les neutralise (`--give-floats`, 746 :
      combat entier, reprise à 1514, à comparer aux 2370 écarts de 724) ; la question des règles d'arrondi de la console
      part dans une PR (programme `tests/hw/vu0_round`, branche `bench` du moteur, cas FPU et VU0, dont la suite de
      l'accumulateur du VU0). Retour ensuite à la feuille de route (A1 : combat entier, caméra ; puis A2).
    - 746 (combat entier, reprise à 1514, `--give-floats`) : 2373 écarts (724 : 2370) ; la recopie des flottants des
      blocs vérifiés (34952 mots) ne change rien : la dérive vient de valeurs hors de ces blocs. Classement des 16170
      mots des écarts : 9432 flottants à moins de 0,1 % l'un de l'autre, 6005 à moins de 10 %, 392 plus éloignés,
      341 qui ne sont pas des flottants (108 frames ; premier à 1898 : drapeaux du combattant 1, 0x4ba0d8 00010000 /
      00000000 et voisins).
    - `--float-drift REL` (banc) : deux flottants de même signe à au plus REL l'un de l'autre (relatif) sortis de la
      comparaison comme dérive, comptés dans le rapport. 748 et 749 lancés avant la copie des fichiers du banc sur le
      poste (option inconnue) ; refaits en 751 (combat entier, 0,01) et 752 (témoin, poke à 1400).
    - `probe.py --elf` (banc, `elf_run.py`) : un ELF lancé dans PCSX2 sans disque, ses résultats lus en mémoire par
      PINE. 747 : même échec (fichiers pas copiés) ; 750 : `vu0_round.elf` tourne dans PCSX2. PCSX2 : additions du FPU
      comme la règle du moteur (un bit de garde puis vers zéro), produits du FPU vers zéro, VU0 vers zéro partout (cas
      5 : 3f7ffffe, sans bit de garde). Cas 11 (1,0 × 0x3fffffff) : PCSX2 3fffffff, la console 0x3ffffffe d'après
      ps2autotests : PCSX2 n'a pas non plus la multiplication de la console.
    - 751 (combat entier, reprise à 1514, `--float-drift 0.01`) : 1041 écarts (746 : 2373) ; 29822 mots sortis comme
      dérive. Parmi les mots des écarts restants : 586 qui ne sont pas des flottants (130 frames, premier à 1896),
      beaucoup de flottants proches de zéro de signes opposés (0x4d9930 à 1536 : 34800000 / b4000000). 752 (témoin,
      `--float-drift 0.01`) : le poke à 1400 sur 0x4ba2f8 est toujours relevé.
    - `--float-drift` étendu : deux flottants tous deux à moins de 1e-4 de zéro sont aussi de la dérive ; seuls les
      mots d'exposant 0x40 à 254 (ou nuls) sont pris pour des flottants (un entier comme 00abcdef, le poke du témoin,
      jamais). 753 : combat entier ; 754 : témoin.
    - 753 (combat entier, reprise à 1514, `--float-drift 0.01` avec la règle près de zéro) : 1048 écarts, mais un seul
      avant 3472 : à 1896, des drapeaux du combattant 1 (bloc 0x4b9fc8 : 0x4ba0d8 00000000 / 00010000, 0x4ba10c,
      0x4ba130, 0x4ba184, 0x4ba1b8, 0x4ba1dc). Ensuite, de 3472 à 3500, 0x4d98f4 (PCSX2 ba83126e, portage 0) et voisins ;
      de 4400 à 5300, des écarts presque à chaque frame. Planches 14 (port 4248, entre deux manches) et 17 (port 5147,
      en combat) : images identiques des deux côtés (même minuteur 48, mêmes postures). 31733 mots sortis comme dérive.
    - 754 (témoin, `--float-drift 0.01` avec la règle près de zéro) : le poke à 1400 sur 0x4ba2f8 est toujours relevé.
    - Planche 17 de 753 (port 5147, en combat) : le brouillard de distance manque côté portage (décor du fond plus
      sombre et contrasté que dans PCSX2). Défaut de rendu du portage, hors de la mémoire comparée par le banc ; à
      traiter côté rendu.
    - À ajouter à la feuille de route après A1 : comparaison automatique des images aux frames où la mémoire des deux
      côtés est la même (zones en écart surlignées, seuil pour ignorer le lissage), pour relever les effets manquants
      ou différents comme ce brouillard.
    - 755 : trace des drapeaux du combattant 1 (0x4ba0d8) à 1896, reprise à 1814.
    - 755 (reprise effective à 1514, le point de 1814 n'existant pas ; jusqu'à 1900, `--float-drift 0.01`) : un seul
      écart, à 1896, celui de 753 (reproduit). Les drapeaux 0x4ba0d8 et voisins sont écrits par 0x1b2160 (appelée
      depuis 0x1e26d0, trois écritures dans la frame, la dernière 0) ; avant la frame, les deux côtés valent 00010000.
      PCSX2 les remet à 0 une frame plus tôt que le portage ; à la frame suivante les deux côtés sont identiques. Les
      74 mots lus déjà différents sont tous sur la pile (0x1ff…), sans valeur de comparaison. Lecture : un événement
      du jeu atteint une frame plus tôt dans PCSX2 (seuil franchi plus tôt après la dérive des flottants, probable,
      non prouvé). 756 : trace de 0x4d98f4 (combattant 2) à 3472.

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

## Banc : suites prévues après A1 (17/12, validées)

- **Mode rapide** (en plus du mode frame par frame, qui reste) : PCSX2 à pleine vitesse, la mémoire comparée à
  intervalle réglable (une seconde, deux, trois… de jeu), un point de reprise à chaque contrôle ; à un écart, retour au
  dernier point et passage frame par frame sur ce seul tronçon. Prérequis : les écarts sans importance (dérive,
  décalage d'une frame, après un chargement) reconnus par le banc, sinon chaque contrôle renverrait en arrière.
- **Longues sessions** (une heure ou plus) : ce mode rapide ; seules les captures et mémoires autour des écarts gardées.
- **Robot de jeu** : menus par une route, combats aux touches tirées au hasard depuis une graine (rejouable), en variant
  personnages et arènes, pour tourner des jours.
- **Comparaison d'images** aux frames où la mémoire est la même (effets manquants comme le brouillard de distance).
- **Chronométrage d'un combat entier** (`--profile`) pour trouver les pertes de temps hors de l'avance d'une frame.
- Correction (18/12) : l'enregistrement `partie3-b050` contient deux combats, contre Sophitia (planche 11, port 3347)
  puis contre Maxi (planche 17, port 5147). La frame 3925 est le début du second combat, après le chargement du nouvel
  adversaire (les 34 frames de PCSX2), pas une nouvelle manche du même combat. Sur le premier combat (1514 à ~3900),
  753 n'a relevé qu'un écart (1896, décalage d'une frame). Les écarts restants commencent au changement d'adversaire ;
  la planche 13 (port 3947, écran noir côté portage) tombe aussi dans ce chargement.
    - 769 (combat entier, `--float-drift 0.01` avec l'écart absolu de 1e-3) : 976 écarts (757 : 1048), dont 23 de
      décalage. Le groupe 3472-3700 a disparu : le premier combat (contre Sophitia, jusqu'à ~3704) n'a plus que l'écart
      de 1896 (décalage). Les écarts commencent à 3736, après la fin du premier combat : 0x4ba018 et voisins
      (combattant 1 + 0x20d8…, PCSX2 04040400 / portage 0), puis le second combat. Lectures de manette fausses : 76,
      toutes après le chargement de l'adversaire (PCSX2 4890 = portage 3928 et suivantes). 770 (témoin) : poke relevé.
      771 : trace de 0x4ba018 à 3736.
- Captures du portage (18/12, demande) : le banc ne doit pas chercher la capture la plus proche (frames voisines) ; la
  capture d'une frame doit être l'image de cette frame. À faire : dans le portage en mode banc, enregistrer l'image au
  moment où la frame demandée vient d'être dessinée (aujourd'hui, l'image prise est parfois celle d'une frame voisine :
  le dessin d'une frame pendant que le jeu calcule la suivante, probable) ; puis retirer la recherche du banc et ne
  garder qu'une vérification signalée en rouge. Corrige aussi la planche 13.
    - 771 (trace de 0x4ba018 à 3736, reprise à 3647) : 6 écarts de 3735 à 3742, dont 3 de décalage. 0x4ba018 est écrit
      par 0x1d6bb8 (appelée depuis 0x1aa1d4), qui lit 0x473310, 0x473314 et 0x47331c, déjà différents avant la frame
      (PCSX2 04040400, portage 0) : l'état de manette du jeu, à côté de son tampon de manette 0x4733a0. 772 : mémoires de
      3700 à 3734 pour trouver où cet état commence à différer.
    - 772 (mémoires 3700 à 3734) : 0x473310 (structure de manette du jeu, base de nombreuses fonctions de lecture)
      identique jusqu'à 3734 ; 0x47339c (7 / 4) et 0x4733bc (5a000000 / 0) différents dès 3700 (tenue de la manette par
      le banc, probable). pad.txt : l'appui d'après le premier combat arrive dans PCSX2 à sa frame 4696 (= portage
      3735), dans le portage à 3737 ; le suivant à 4700 (= 3739) contre 3740. L'appui atteint PCSX2 deux frames trop
      tôt : l'ancrage de la table de manette par lecture, refait au changement de phase (3706), décalé, probable. 773 :
      même passage avec `--pad-key logic` ; 774 : avec la clé par défaut, pour comparer.
    - 773 (`--pad-key logic`, reprise demandée à 3647) : nouvelle clé de points de reprise, donc passage depuis le
      démarrage ; 2095 écarts dès 1169, lectures de manette toutes « inconnues » : la clé « logic » n'est pas utilisable.
      774 (clé par défaut) a dû repartir du démarrage aussi : le dossier de points de reprise par défaut, plus vieux que
      PRUNE_HOURS, avait été effacé par `prune_runs`, qui ne gardait que le dossier le plus récent par enregistrement
      (celui de 773). Corrigé : les 4 dossiers les plus récemment utilisés sont gardés, un dossier dont on reprend est
      remis à neuf.
    - 774 (clé par lecture, depuis le démarrage, jusqu'à 3800) : 26 écarts (1424, 1468, 1896, puis 3773 à 3795), 3 de
      décalage ; plus aucun écart à 3735-3742. Lectures de manette : 2636 vérifiées, toutes justes. Ancrage au
      changement de phase : la frame 3706 du portage sur la lecture 201676476 de PCSX2 ; dans 772 (reprise à 3647), sur
      201676475, une lecture plus tôt. L'écart d'après-combat vient donc de l'ancrage refait après une reprise (une
      lecture d'avance), pas du jeu. 3773-3795 : combattant 1 0x4ba044, 0x4ba04c, 0x4ba050, 0x4ba054 (PCSX2 2 / 4004,
      portage 8 / 4008) et 0x4ba0c4. 775 : reprise à 3647 refaite pour reproduire l'ancrage.
    - Correction visée, générale (pas propre à SC3) : ne plus déduire la frame du portage d'un compte de lectures
      recalé à chaque phase, mais faire correspondre chaque lecture de manette de PCSX2 à la frame de logique du jeu
      (compteur relevé par le stub à chaque lecture), pour tous les jeux qui lisent la manette par `scePadRead`.
    - 775 (reprise à 3647 depuis les points refaits par 774, PCSX2 4604) : ancrage à 3706 sur 201676476, comme depuis le
      démarrage ; plus d'écart à 3735 ; 23 écarts de 3773 à 3795. L'ancrage d'une lecture trop tôt venait de l'ancien
      point de reprise (pris à PCSX2 4607, une autre phase des doubles lectures de l'avance d'image), non reproduit.
      Option ajoutée à l'essai : `--pad-anchor-keep N` (garder l'ancrage au changement de phase quand l'ancien tombe à N
      lectures près du nouveau). 776 : 3647 → 3800 avec l'option ; 777 : témoin ; 778 : trace de 0x4ba044 à 3773.
    - 776 (`--pad-anchor-keep 2`) : ancrage de 3706 inchangé (201676476), aucun ancrage gardé, mêmes 23 écarts que 775 ;
      777 (témoin avec l'option) : poke relevé. L'option reste à l'essai.
    - 778 (trace de 0x4ba044 à 3773) : écrit par 0x1b2160 depuis 0x1d6e08, avec 2 ou 6 selon l'octet +0x20c7, posé par
      0x1a3248 → 0x23f590 : le signe d'un produit vectoriel des positions x/z des deux combattants par rapport à la
      caméra (*(0x51c330) + 0x10 / + 0x18), c'est-à-dire de quel côté de l'écran se trouve chacun. La pose d'après
      combat suit donc la caméra, qui n'est pas comparée.
    - Banc : lignes `observe <adresse> <octets> [nom]` dans state.txt, blocs comparés à chaque frame et jamais donnés
      (première frame où ils diffèrent, nombre de frames, dans le rapport). SC3 : caméra observée (0x46ea50 et sa copie
      0x46ec10). 779 : 3647 → 3800 avec la caméra observée ; 780 : témoin.
- Images et son sur toutes les frames, sans ralentir (18/12, demande) : séparer l'enregistrement de la comparaison.
  PCSX2 joue l'enregistrement à pleine vitesse avec sa capture vidéo intégrée (toutes les images, et le son), le
  portage enregistre lui-même chaque image et son son ; chaque image notée avec le numéro de frame de logique du jeu,
  pour les apparier sans recherche. La comparaison se fait ensuite, hors ligne : images ramenées à la même taille,
  écarts par zones (effets manquants comme le brouillard), son comparé par fenêtres (spectres). À prévoir dès
  maintenant : que chaque image capturée des deux côtés porte son numéro de frame de logique.
- Comparaison d'images, règles (18/12) : pas de seuil réglé à la main. Luminosité et couleurs générales comparées sur
  chaque image (menus compris), en valeur absolue, sans calibration ; un écart constant de plus de 1 à 2 % signalé
  comme résultat (« portage plus sombre de x % de telle frame à telle frame »). Différences par zone (effets manquants)
  comparées une fois la luminosité de chaque image mise de côté ; leur seuil calculé sur le bruit des seuls détails
  (contours, textures) entre les deux rendus, jamais sur la luminosité, pour qu'une erreur de luminosité ne fausse pas
  le réglage. Images gardées : seulement celles qui ont un écart (les quasi identiques sautées).
- PR #370 (`tests/hw/vu0_round`) fusionnée dans le moteur (18/12, commit 3abea95). Aucun relevé sur PS2 publié pour
  l'instant ; la règle de `mul.s` du moteur (au plus proche) reste à corriger d'après le relevé matériel.
    - 779 (reprise à 3647, caméra observée) : 0x46ea50 et 0x46ec10 différents à chacune des 152 frames comparées dès
      3649 (les deux copies permutées d'un côté à l'autre à certains moments). Mémoires de 767 : *(0x51c330) = 0x46eec0
      des deux côtés ; ses +0x10 / +0x18 (lus par 0x23f590) valent 0,408 / 0,866 dans PCSX2 et 0,374 / 0,918 dans le
      portage à 3921 ; 0x46ea50 ~1686,6 / ~1690,8. La caméra diffère donc nettement, et la pose d'après combat (côté
      vu de la caméra) en découle. 780 (témoin) : poke relevé. 781 : caméra observée (avec 0x46eec0) de 1247 à 2000,
      pour trouver où elle commence à différer.
    - 781 (reprise à 1247 jusqu'à 2000, caméra observée) : 3 écarts, tous de décalage (1424, 1468, 1896). L'objet
      caméra 0x46eec0 (celui que lit 0x23f590) n'est différent qu'à 3 frames, au chargement du combat (1292). 0x46ea50
      et 0x46ec10 diffèrent dès 1292 / 1325 presque à chaque frame, avec des valeurs sans rapport (PCSX2 -1802,4 /
      portage 679,5 à 1292) : une autre structure, pas la caméra lue par la logique. 782 : reprise à 3047 jusqu'à 3780,
      pour trouver où l'objet caméra commence à différer (fin du premier combat, probable).
- Release des outils figés du banc (18/12) : l'AppImage de PCSX2 2.8.2 et le runner Proton utilisés, dans une release à
  part du fork du moteur (pas chez les mainteneurs), la description donnant pour chacun la version exacte, la licence
  (PCSX2 : GPL-3) et le lien vers ses sources (tag 2.8.2 du dépôt de PCSX2) ; l'empreinte SHA-256 est affichée par
  GitHub. À faire avec la page d'outil en anglais (issue), quand d'autres pourront lancer le banc.
- Idée pour après (18/12) : rapport de bug sans le reproduire. Le portage enregistre en permanence les manettes depuis
  le lancement (léger) ; quand un joueur voit un bug, il fait une sauvegarde d'état, et le portage y joint
  l'enregistrement jusqu'à ce moment. Le banc rejoue cet enregistrement des deux côtés et donne la frame où le portage
  s'écarte. (Importer directement la sauvegarde du portage dans PCSX2 : trop fragile, mémoire rangée autrement et état
  de toute la console nécessaire.)
  Règles (pas de télémétrie) : tout reste sur le PC du joueur, rien n'est envoyé automatiquement (le joueur joint le
  fichier à son rapport s'il le veut) ; option visible dans les réglages, désactivée par défaut ; les 3 dernières
  sessions gardées, la plus ancienne effacée au lancement suivant (jamais celle qui vient de finir, pour garder celle
  d'un plantage) ; un enregistrement joint à une sauvegarde pour un rapport jamais effacé automatiquement ; seulement
  les changements de touches (une heure de jeu : quelques centaines de Ko au plus) ; documenté dans le README.
  À proposer au moteur par une PR (la fonction est générale : tous les portages), avec le banc capable de rejouer
  ces enregistrements.
    - 782 (reprise à 3047 jusqu'à 3780, caméra observée) : l'objet caméra 0x46eec0 identique jusqu'à 3705, puis
      différent à 89 frames, d'emblée nettement (0x46eed0 : PCSX2 4,24 / portage 1,46) : juste après la fin du premier
      combat (phase 3704), la caméra de victoire n'est pas la même. 21 écarts de 3773 à 3793 (côté de la pose, qui suit
      la caméra). 783 : trace de 0x46eed0 à 3705.
    - 783 (trace de 0x46eed0 à 3705) : écrit par 0x135b08 (4 écritures dans la frame, la dernière 1,457) ; avant la
      frame, PCSX2 4,2359 et portage 4,2358 (même caméra). La caméra de victoire du portage commence à 3705, celle de
      PCSX2 pas encore. Banc : un bloc observé différent est cherché dans les frames du portage autour (±12), le décalage
      compté. 784 : reprise à 3647 jusqu'à 3780 avec ce décalage mesuré.
    - 784 (reprise à 3647, décalage de la caméra mesuré) : l'objet caméra diffère à 89 frames dès 3705 ; une seule fois
      PCSX2 a les valeurs du portage d'une frame avant : ce n'est pas un départ décalé, c'est un autre plan. Mémoires
      de 783 à 3705 : l'état aléatoire diffère (0x4b5c10 : 6 mots ; *(0x579de0) + 0xa8 = 0x579b98, PCSX2 b87b0925,
      portage 00000001) ; le banc ne le donne qu'aux appuis, et la caméra de victoire est tirée au hasard juste après la
      fin du combat (aucun appui à ce moment). Banc : l'état aléatoire du portage est aussi donné à chaque changement de
      phase. 785 : 3647 → 3800 avec ce changement ; 786 : témoin.
    - 785 (reprise à 3647, hasard donné au changement de phase vu par le banc) : aucun don à 3704, le mot de phase de
      PCSX2 n'y étant pas vu différent ; mêmes 23 écarts, caméra différente dès 3705. Changement : l'état aléatoire du
      portage est donné aux changements de phase du portage lui-même (les frames de son passage 5) et à la frame
      d'avant. 787 : 3647 → 3800 avec ce changement ; 788 : témoin.
- Enregistrement `partie4` (18/12) : trois combats complets d'affilée en mode Arcade avec Siegfried, environ 8900
  frames, joué en plein écran (`port.py --record` écrit maintenant un video.ini « mode = borderless » pour
  l'enregistrement seulement). Pour A2.
    - 786, 788 et 791 (témoins) : poke relevé. 787 : l'état aléatoire n'était donné qu'aux frames où un écart était
      trouvé (placé après le retour anticipé de `check_state`) ; déplacé (789 : contrôle intermédiaire). 790 (3647 →
      3800) : état aléatoire donné à 3703 (2 mots) et 3704 (6 mots) ; la caméra diffère toujours dès 3705 et les 23
      écarts restent : le hasard n'en est pas la cause. Mémoires de 783 : à 3705, PCSX2 a encore la caméra d'avant
      (0x46eed0 4,2359) et le portage la nouvelle (1,457) ; à 3706 les deux ont changé, avec d'autres valeurs : la
      caméra de victoire démarre une frame plus tard dans PCSX2, puis suit un autre chemin. À la fin de 3704, le portage
      a déjà 0x46e984 = 00010000 (PCSX2 0), 0x46e980 de07de07 (PCSX2 45364536), 0x46f2e8/0x46f2ec 0 / 01000500 (PCSX2
      01824580 / 0000020b). 792 : trace de 0x46e984 à 3704.
    - Interruption du suivi le 18/12 de 4h30 à 8h45 (heure de France) : aucun test lancé pendant ces quatre heures.
    - 792 (trace de 0x46e984 à 3704) : écrit par 0x12ecfc (près des fonctions de lecture de la manette), déjà
      différent avant la frame (PCSX2 01010000, portage 01000000) : un état lié à la manette diffère avant la fin du
      combat. 793 : chronométrage du combat entier (C5) ; 794 : mémoires de 3690 à 3703 et trace de 0x46e984 à 3703.
      Règle de suivi : toujours au moins deux tests d'avance dans la file.
    - 793 (C5, combat entier de 1514, `--profile`) : 996 s en tout (16,6 min), dont 908 s pour PCSX2 et 69 s pour les
      passages du portage. `time.sleep` : 810 s. L'avance d'image (3874 frames) : 674 s, soit 174 ms par frame, dont
      l'appui de la touche (197 s, 50 ms), l'attente fixe de 50 ms après (194 s) et l'attente du compteur de frames
      (~283 s). Comparaisons (`check_state`) : 103 s, dont 79 s dans `same_but_float_bits`. Changement à l'essai
      (option `--advance-wait-pause`) : après l'avance, attendre que PCSX2 soit de nouveau en pause (la frame finie)
      au lieu de 50 ms fixes. 795 : 200 frames avec l'option et `--profile` ; 796 : témoin avec l'option.
    - 794 (mémoires de 3690 à 3703) : 0x46e980 (deux demi-mots qui avancent d'environ 0x106 par frame des deux côtés,
      depuis des valeurs différentes : PCSX2 35d535d5, portage cea6cea6 à 3690) et 0x46e984 (3e octet 1 dans PCSX2, 0
      dans le portage) diffèrent dès 3690 ; l'état de manette du jeu (0x4733a0, 0x473310) est le même. À 3703, 0x46e984
      change dans le portage (0x12ecfc) une frame avant PCSX2 : la caméra de victoire dépend de ce compteur (une horloge
      propre, pas la logique du combat). Changement : `timer 0x46e980 0x8 camera-clock` dans state.txt (donné à chaque
      frame comparée, comme les compteurs des combattants). 797 : 3647 → 3800 ; 798 : témoin.
    - 795 (`--advance-wait-pause`, 200 frames de 1514) : 47,4 s pour PCSX2 au lieu de 61 (−22 %), 106 ms par avance au
      lieu de 164 ; mêmes flottants mis de côté que 759 (5075, 1068, 920), aucun écart, aucune frame dont la logique
      n'avait pas tourné. 796 : témoin avec l'option.
    - 796 et 798 (témoins) : poke relevé. 797 (compteur 0x46e980 donné à chaque frame) : rien ne change (caméra
      différente dès 3705, mêmes 23 écarts) : la valeur donnée ne tient pas, PCSX2 retrouve la sienne à la frame
      suivante (+0x701 par frame des deux côtés). Ce compteur est alimenté par une source de temps : la boucle d'attente
      de l'image du jeu (0x12ec68-0x12ecfc : appel de 0x153ef0, le brassage du hasard sauté des deux côtés, et de
      0x148180, lecture d'un compteur matériel), qui écrit aussi les octets 0x473e28 (PCSX2 01010002, portage 01000201)
      et 0x46e984. Le départ de la caméra de victoire dépend donc du rythme d'attente de l'image, pas de la logique du
      combat : un écart de rythme, comme les décalages d'une frame.
    - `--advance-wait-pause` devient le comportement par défaut (795, 796) ; `--advance-fixed-wait` pour l'ancien.
      799 : combat entier chronométré ; 800 : témoin.
    - 799 (combat entier, attente de la pause par défaut, `--profile`) : 749 s au lieu de 996 (−25 %), dont 654 s pour
      PCSX2 au lieu de 908 ; mêmes résultats que 793 (953 écarts dont 3 de décalage, 4 frames rattrapées). Restent :
      l'appui de la touche (197 s), l'attente du compteur de frames, les comparaisons (99 s). `--advance-press S` (durée
      de l'appui, à l'essai) : 801 avec 0,02 s sur 200 frames ; 802 : témoin.
    - 800 et 802 (témoins) : poke relevé. 801 (appui de 0,02 s) : 46,4 s pour PCSX2 au lieu de 47,4, appui 4,9 s au lieu
      de 11,8 ; mêmes résultats. Gain faible (l'attente de PCSX2 absorbe le reste) mais sans risque : 0,02 s par défaut.
      `--no-vsync` (à l'essai) : 803 sur 200 frames ; 804 : témoin.
    - Caméra de victoire (question : correction à faire dans le portage ?) : pas pour l'instant. Son départ dépend de la
      boucle d'attente de l'image du jeu et du compteur matériel qu'elle lit ; le portage n'imite pas ce compteur. Une
      horloge matérielle imitée image par image dans le moteur pourrait aligner ce départ sur la console : idée notée,
      sans effet visible pour un joueur (une frame au début de la caméra de victoire).
    - Vérification de l'horloge, valable pour tous les jeux (18/12, décidée) : la branche `bench` du moteur lit
      `PS2X_CLOCK_DRIFT=<frame>:<cycles>`. À partir de cette frame, ce que le jeu lit des horloges de la console
      (compteurs des timers, Count du COP0) avance de ce nombre de cycles en plus à chaque frame ; la logique (vblanks,
      alarmes) ne change pas. `replay.py --clock-check` (`--clock-drift`, par défaut 589824 cycles, un dixième de frame)
      refait le passage du portage avec cette dérive (run 3c). Les mots que le portage change sous la seule dérive sont
      ceux de l'horloge. Une différence avec PCSX2 faite uniquement de ces mots est marquée `[clock: …]` et comptée à
      part (« DIFFERENCES of the clock »), toujours listée. Raison : le temps du portage est celui du PC, celui de PCSX2
      celui de la console compté cycle par cycle ; ils ne donnent jamais les mêmes nombres. 805 : compilation ;
      806 : caméra de victoire (3647 → 3850) ; 807 : témoin.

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

## Travail autonome du 18/12 (13h45) au 19/12 (14h) — plan validé

Ordre (validé le 18/12) : finir C5, puis E16 (remonté : une planche de `partie4`, la 08, montrait deux instants
différents pour une mémoire identique ; tant que les captures du portage ne sont pas à la frame exacte, les planches
ne sont pas fiables), puis A1 (caméra, vérification de l'horloge corrigée), puis A2 (`partie4` en entier, écarts
classés). Sans aucune action de Harry : pas de demande d'accès, pas de suppression, pas de confirmation.
1. C5 : chronométrer chaque étape de l'avance d'une image (appui, réaction de PCSX2, pause, compteur) ; passages du
   portage lancés en parallèle quand le cache ne vaut plus. Puis C5 clos.
2. E16 : chaque image du portage nommée par son numéro de frame de logique ; le banc ne cherche plus l'image la plus
   proche, il prend celle de la frame, et signale en rouge si elle manque.
3. A1 : résultat de 826 (horloge du portage dérivée, cette fois sur ses propres horloges) ; conclure.
4. A2 : `partie4` entier (828) ; classer les écarts (mots de manette, mots de pose aux fins de round) ; chercher la
   cause des mots de manette.
Suivi : un réveil calé sur la fin de chaque test, et des réveils de secours espacés (toutes les 3 heures) au cas où
la chaîne casserait (leçon de la nuit du 17 au 18/12). La file garde au moins deux tests d'avance.
Limite connue : une compilation passe par la VM (WinBoat) ; si elle ne répond pas, les étapes qui en dépendent
attendent et le reste continue.
- 823 : compilation (horloges du jeu dérivées). 824/825 (portage seul, sans / avec l'horloge en avance d'une
  demi-frame par frame depuis 1100) : cette fois la dérive agit : 0x473e00 (temps mesuré de la frame) passe de 0x106
  à 0x1a4, 0x46e980 avance plus vite ; **0x46e984 ne change pas** : il alterne 0 / 01010000 d'une frame à l'autre,
  indépendamment de l'horloge (la parité de la trame, probablement).
- 826 (vérification de l'horloge, caméra 3647 → 3850) : les valeurs du portage bougent avec l'horloge (au moins les
  mots d'horloge eux-mêmes, à chaque frame depuis 1124), mais **aucun écart de la caméra n'est fait de mots qui
  bougent avec l'horloge** : aucun n'est marqué `[clock]`. Conclusion : l'horloge du portage n'est pas la cause de
  la caméra. 827 (témoin) : poke relevé.
- Piste suivante : 0x46e984 (1 dans le portage, 0 dans PCSX2 à 3704) suit une alternance d'une frame sur l'autre ;
  si celle de PCSX2 est décalée d'une frame (une trame de plus pendant un chargement), la caméra, qui démarre peut-être
  sur une trame paire, démarre une frame plus tard. `state.txt` : 0x46e980 n'est plus donné, il est observé (comparé
  chaque frame, décalage cherché à ±12). 8276 : 3647 → 3850 avec cette observation. Si PCSX2 est décalé d'une frame
  sur cette alternance : une option du moteur pour inverser la parité au bon moment (utile à tout jeu après un
  chargement) sera la prochaine étape.
- 8275 (avance image par image chronométrée, 232 frames) : appui 20,1 ms, **attente du compteur du jeu 79,2 ms**,
  remise en pause 2,3 ms. Le temps est dans la réaction de PCSX2 à la touche d'avance (le compteur était interrogé
  toutes les 10 ms : jusqu'à 10 ms perdus). Changement : interrogation toutes les 2 ms ; 8278 (mesure), 8279 (témoin).
  Au-delà, la réaction de PCSX2 elle-même : rien à gagner côté banc.
- 8276 (observation de 0x46e980, 8 octets) : pas de décalage net (0x46e980 est un compteur libre, différent des deux
  côtés). 0x46e984 observé seul : 8277.
- 828 (`partie4` en entier) en cours depuis 14h11.
- **828 (A2, `partie4` en entier, 3 combats : Kilik, Taki, Cassandra, jusqu'à 8843)** : le banc va jusqu'au bout.
  Mémoire des combattants identique à toutes les captures (26 sur 26 en combat) sauf 2843 (3 mots, pose d'une fin de
  round). 272 écarts gardés et donnés au fil du test (28 de timing) : mots de manette des deux combattants et mots de
  pose aux fins de round, comme jusqu'à 4500. Captures : 12 des 29 images du portage ne sont pas de la frame demandée
  (+1 à +3), 7 images de PCSX2 décalées d'une frame.
- E16, cause des images décalées du portage : en lockstep, la fenêtre présente la dernière image publiée ; si le jeu a
  déjà publié la suivante quand la fenêtre arrive, l'image de la frame demandée est sautée et la capture prend celle
  d'après (d'où aussi des captures qui diffèrent d'un passage à l'autre). Correction (moteur, branche `bench`) :
  `PS2X_LOCKSTEP_HOLD=1`, le jeu ne publie pas sa frame suivante avant que la fenêtre ait présenté la précédente
  (une seconde au plus). Une frame que le jeu ne dessine pas (frame sautée par le jeu lui-même) reste sans image, comme
  sur console. 830 : compilation ; 831 : `partie4` jusqu'à 4500 avec la retenue (images décalées comptées) ; 832 :
  témoin.
- 8277 : l'observation de 0x46e984 seul a encore comparé les 8 octets (les blocs observés sont alignés sur 8) :
  pas de conclusion. 834 : mémoires des deux côtés à 3703-3706 (`--dumps`) pour lire 0x46e984 directement.
- 8278 (interrogation du compteur toutes les 2 ms) : 73,2 ms jusqu'au compteur, mais 8,4 ms jusqu'à la pause (2,3
  avant) : même total (~101 ms). Rien à gagner de plus côté banc : le reste est la réaction de PCSX2. 8279 : témoin
  bon.
- 830 : compilation (retenue du lockstep). **831 (`partie4` jusqu'à 4500, `PS2X_LOCKSTEP_HOLD=1`) : 0 image du
  portage décalée sur 14 captures (6 avant)**, mêmes 120 écarts (le jeu n'est pas touché). La retenue devient le
  réglage par défaut du banc (`port.py`, `SETTINGS`). Reste pour E16 : les images de PCSX2 parfois prises une frame à
  côté (sa capture se fait pendant qu'une frame tourne).
- C5 : la passe du test de synchronisation (run 3b) est faite en même temps que le run 3 (deux portages dans le même
  préfixe, chacun son dossier ; le cache des passages relu avant écriture). 833 : mesure, tout refait (`--no-cache`) ;
  835 : témoin avec la retenue par défaut.
- 832/835 (témoins avec la retenue) : poke relevé ; un écart de timing de plus (1366), les autres comme avant.
- 833 (`--no-cache`, passages du portage refaits) : la passe 3b faite en même temps que le run 3 ne fait rien
  gagner (3 + 3b : 191 s ensemble, ~96 s chacun seuls : deux portages en même temps vont chacun deux fois moins vite).
  Retiré. La retenue du lockstep rend chaque passage plus lent (~96 s au lieu de ~67 s sur `partie3-b050`) ; les
  passages restent en cache, le coût ne revient qu'après une compilation. C5 clos (90 %).
- 834 (mémoires à 3703-3706) : **cause probable de la caméra**. Le mot 0x473e00 (lignes écoulées depuis la trame,
  mesurées à la sortie de la boucle d'attente du jeu) vaut 0x101 (257) à chaque frame dans PCSX2, 0x106/0x107
  (262/263) dans le portage. 0x46e984 : 0 dans PCSX2 (0101 à 3704 seulement), et dans le portage un 1 qui alterne
  entre ses octets 2 et 3 d'une frame à l'autre. Lecture : le travail d'une frame coûte plus de cycles dans le portage
  (son modèle du temps de l'EE) que dans PCSX2 (`EECycleRate=1`, son EE un peu accéléré, choisi pour supprimer ses
  propres frames lentes) ; le jeu voit les frames du portage « en retard » et le note dans 0x46e984, ce qui peut
  décaler d'une frame ce qui en dépend (départ de la caméra, poses de fin de round). Test sans compilation : l'horloge
  du portage un peu en retard (`PS2X_CLOCK_DRIFT=1100:-120000`, environ 6 lignes par frame) : 836 (portage seul :
  0x473e00 doit tomber vers 0x101 et 0x46e984 à 0), 837 (caméra 3647 → 3850 avec cette dérive : la caméra
  démarre-t-elle à la même frame ?), 838 (témoin).
- 836 (portage seul, horloge en retard de 120000 cycles par frame) : 0x473e00 tombe à 0xfe-0x101, comme PCSX2 ; mais
  **0x46e984 alterne toujours** (0 / 01010000). Ce n'est donc pas un drapeau de retard : plutôt l'indice d'un double
  tampon que le portage alterne à chaque frame (son affichage natif remplace celui du jeu) et que PCSX2 laisse à 0.
  837 (caméra avec cette dérive) : mêmes 46 écarts, caméra toujours décalée. 838 (témoin) : poke relevé.
- **A1, conclusion** : la caméra de victoire démarre une frame plus tard dans PCSX2 (3705/3706), puis les poses
  d'après combat (0x4ba044, 0x4ba04c, 0x4ba0c4) diffèrent pendant ~70 frames, sans suite sur le combat suivant.
  Écartés : le hasard (790), l'horloge du portage (826, vérifiée), le temps mesuré par frame (837). Reste inexpliqué ;
  sans effet visible pour un joueur (un 50e de seconde au début de la caméra). Classé comme écart connu de fin de
  combat ; la même famille revient aux fins de round de `partie4` (2847-2860). A1 à 95 % : la cause exacte reste à
  trouver plus tard (piste : ce qui déclenche la caméra à 3705, trace de son déclencheur), sans bloquer A2.
- A2 : traces des mots de manette qui diffèrent dans `partie4` : 839 (combattant 2, 0x4d7858 à 2590), 840
  (combattant 1, 0x4ba0d8 à 3157).
- 839 (trace de 0x4d7858 à 2590, `partie4`) : écrit par 0x1b2160 (appelée de 0x1d6028), le drapeau « commande
  acceptée » du combattant 2 qui suit ses animations ; ce que la fonction lit de déjà différent est sa pile (sans
  intérêt). L'écart de 2589 est marqué timing (PCSX2 une frame en avance), ceux de 2590-2591 non : le drapeau
  retombe une frame plus tôt dans PCSX2 et l'écart dure deux frames. Changement : un écart dont les valeurs de PCSX2
  sont celles du portage jusqu'à 3 frames avant ou après est marqué timing (avant : 1 frame). 841 : `partie4` entier
  avec ce classement ; 842 : témoin. 840 (trace du combattant 1 à 3157) en cours.
- E16 côté PCSX2 : ses images restent prises à une frame près (déjà vu en 649 avec `--shot-paused`) ; le banc met en
  face l'image du portage qui correspond à celle de PCSX2 (« picture closest »), maintenant que celles du portage sont
  à la frame exacte : planches fiables. Reste vu en 840 : une passe (run 3) dont des captures diffèrent des deux
  autres, à suivre.
- 840 (trace de 0x4ba0d8 à 3157) : même fonction 0x1b2160 (appelée de 0x1e26d0), drapeau « commande acceptée » du
  combattant 1 ; ce qu'elle lit de différent est sa pile.
- 841 (`partie4` entier, timing jusqu'à ±3 frames, repris à 3105) : mémoire des combattants identique aux 20 captures ;
  359 écarts gardés, 35 marqués timing. Familles des autres : poses de fin de round du combattant 1 (0x4ba044,
  0x4ba0c4 : 169), drapeaux « commande acceptée » (0x4d7858, 0x4ba0d8, 0x4ba018 : ~110), et une nouvelle au troisième
  combat (Cassandra, 7555-7572) : 0x4d98d0-0x4d98d8 du combattant 2, flottants constants (PCSX2 0,47 / 2,15, le
  portage 0,36 / 2,03) réécrits par le jeu malgré les valeurs données, avec 0x4f2eec (PCSX2 ffffffff, portage 0). Même
  allure que 0x4ba354 en `partie3` (rapport des vies, l'entrée de table +0x2148 du combattant 2 différente après un
  chargement : id 3 dans PCSX2, id 4 dans le portage). C'est le vrai sujet d'A2 : l'ordre des chargements.
  843 : trace de 0x4d7808 (entrée de table du combattant 2) au début du second combat de `partie3-b050` ; 844 : même
  chose au début du premier combat de `partie4`.
- 843 (trace de 0x4d7808 à 3925, `partie3-b050`) : écrit par 0x1de24c, 0x4f92a0 dans le portage ; les 4 mots que la
  fonction lit sont identiques des deux côtés avant la frame : la valeur vient d'un mot écrit plus tôt dans la même
  frame (ou lu par une fonction appelée). 845 : `--trace-fn all@3925` (tous les mots lus pendant la frame, ceux déjà
  différents avant elle) ; 846 : témoin. 844 (même trace sur `partie4` à 1200) : mémoire de PCSX2 à 1200 absente (la
  reprise automatique est partie d'un point plus loin) ; à refaire au début du troisième combat, là où la famille
  0x4d98d0 apparaît.
- 845 (`--trace-fn all@3925`) : 20272 lectures pendant la frame, 2982 mots déjà différents avant elle, presque tous
  dans le tas (0x88xxxx-0x8bxxxx : à 0 dans PCSX2, remplis dans le portage), la table de fichiers (0xd708xx) et les
  objets de la scène : à la frame 3925 du portage, PCSX2 est encore en plein chargement (le sien dure 34 frames de
  plus, lectures du disque à la vitesse d'un lecteur). Lecture : l'entrée de table du combattant 2 (0x4d7808 : id 3
  dans PCSX2, id 4 dans le portage) suit l'ordre dans lequel les chargements se terminent, qui n'est pas le même
  quand le disque est instantané. 846 (témoin) : poke relevé. 847/848 : mémoires à 3965 et 4005 (chargements finis
  des deux côtés) pour comparer les tables d'entrées (0x4f9200-0x4f9300) et ce que contiennent les ids 3 et 4.
- **847/848 (mémoires à 3965 et 4005, `partie3-b050`, second combat) : cause de l'écart du combattant 2 trouvée.**
  L'entrée de table du combattant 2 (+0x2148, 0x4d7808) est écrite par 0x1de200 : `sh s1, 0x2120` (id du
  personnage) puis `sw 0x1de4c0(s1), 0x2148`, où 0x1de4c0 lit la table de pointeurs 0x4fabc8 + 4 × id. La table
  0x4fabc8 et les lignes 0x4f9200… sont identiques des deux côtés, l'id du personnage du combattant 2 aussi (4).
  Mais l'entrée pointée diffère : PCSX2 0x4f9430 (la ligne de l'id 15), le portage 0x4f92a0 (celle de l'id 4).
  Lecture : dans PCSX2, l'installation du combattant 2 s'est faite pendant le chargement, avec un id provisoire (15),
  puis l'id 4 a été écrit en +0x2120 sans refaire l'entrée ; le portage, dont le disque répond tout de suite, l'a
  faite avec l'id 4. La ligne sert ensuite au jeu (demi-mot +4 : 0x44 pour l'id 15, 0x3e pour l'id 4, d'où 0x4ba354
  1,3953 contre 1,3187, et sans doute la famille 0x4d98d0 du troisième combat de `partie4`). Si c'est bien ça, c'est
  le comportement de la console (lecteur lent) que le portage ne reproduit pas : un vrai écart de jeu, dû au disque
  instantané. 849 : écritures de 0x4d7808 dans le portage (qui, à quelle frame, quelle valeur) ; 850 : même passage
  avec `PS2X_CD_TIMED=1` (disque au rythme d'un lecteur) : le portage prend-il alors la ligne de l'id 15 ?
- 849 (écritures de 0x4d7808 dans le portage seul) : écrit par 0x1de24c à la sélection des personnages (l'entrée suit
  le personnage survolé : id 12, 0x4f9390, jusqu'au combat). 850 (`PS2X_CD_TIMED=1`) : inutilisable avec cet
  enregistrement (ses appuis calés sans : le portage part dans d'autres menus). Pour vérifier l'id 15 de la console
  dans le portage, il faudrait un enregistrement fait avec le disque au rythme d'un lecteur. **Question pour Harry** :
  faut-il, pour le jeu lui-même, des lectures du disque à la vitesse d'un lecteur (le comportement de la console,
  ici la ligne de table du combattant 2 au second combat d'Arcade) ? Rien de changé dans le jeu.
- A2 : familles d'écarts toutes identifiées (drapeaux de commande acceptée, poses de fin de round, entrée de table
  suivant l'ordre des chargements). A2 à 85 %.
- **C6, mode rapide (commencé, 18/12 soir)** : `replay.py --fast N`. Depuis un point de reprise, PCSX2 tourne seul
  (728 : ses frames une par une, sans paires), mis en pause toutes les N frames ; sa mémoire est alors comparée à
  celle du portage à la frame atteinte et aux 6 voisines (`memory_state`). Les manettes : les entrées de la table des
  N frames suivantes écrites à chaque pause (la table a 64 entrées : N < 57). Rien n'est donné (hasard, compteurs) :
  un écart est signalé, le mode détaillé dit pourquoi. 851 : premier combat de `partie3-b050` (1514 → 3600, N = 50) ;
  852 : témoin en mode rapide (le poke de 1400 doit apparaître).
- 851 (mode rapide, N = 50, 1514 → 3600) : **23 s** pour ~2100 frames (le mode détaillé : ~12 min), mais 37
  contrôles tous différents (250 à 670 mots), 5 identiques à une frame près. 852 (témoin rapide) : tout différent dès
  1195, avant le poke : le mode rapide n'est pas encore juste. Première cause probable : les compteurs des combattants
  (lignes `timer` de `state.txt`, PCSX2 ~957 devant, donnés à chaque frame en mode détaillé) comparés et jamais
  donnés. Changement : ils sont laissés hors de la comparaison et donnés à chaque pause ; les premiers mots
  différents sont écrits au rapport. 853 : même essai ; 854 : témoin.
- 853/854 (mode rapide, compteurs mis de côté et donnés) : toujours tout différent. Au combat (853) : positions des
  combattants (0x525124…) et drapeaux de commande différents dès le premier contrôle : les manettes n'arrivent
  probablement pas comme il faut. Avant le combat (854, depuis 1168) : mots d'état d'entrée en scène (0x4d7824,
  0x4f2eec…) : le mode détaillé donne à PCSX2 la mémoire du portage aux changements de phase (phasestate), le mode
  rapide non. 855 : mode rapide avec, aux 6 premières pauses, l'horloge du combat des deux côtés et l'état des
  entrées de la table des manettes ; 856 : mode détaillé sur le même début (référence).
- 855 (mode rapide, N = 20, diagnostic) : l'horloge du combat de PCSX2 a une unité de retard sur celle du portage à
  chaque pause (23/24, 49/50, 75/76 ; la pause tombe une frame plus tôt que le compte des frames ne le dit) ; les
  entrées de la table des manettes sont écrites (0 → 64, la table pleine). Écarts dès 1617-1643 : drapeaux de
  commande (0x4ba020…) et positions : les manettes arrivent décalées. 856 (mode détaillé, même début) : propre. 857
  (N = 1) et 858 (N = 5) : si le pas de 1 est juste, c'est l'écriture des entrées en avance qui est fausse ; sinon,
  c'est la façon de compter les lectures de manette en marche libre.
- 857 (N = 1) : la pause arrive ~8 frames après la reprise en marche libre (22 contrôles sur 186 frames) ; écarts dès
  1531, avec beaucoup de compteurs à une unité près (PCSX2 une frame derrière) et des mots de manette (0x4ba018
  04040400 contre 04040600) : les manettes arrivent décalées d'une frame en marche libre. 858 (N = 5) : 7 contrôles
  identiques à une frame près, puis écarts dès 1600. Essai : décalage de la table des manettes (`--padtable-shift`,
  1 par défaut, réglé pour l'avance image par image) : 859 (0), 860 (2).
- 859 (décalage 0) : pire (67 à 270 mots, drapeaux de manette faux dès 1539). 860 (décalage 2) : bien meilleur
  (23 mots à 1539, seulement des compteurs à une unité près, aucun drapeau de manette ; dérive ensuite). En marche
  libre, la table doit donc être décalée davantage qu'en avance image par image. Suite : 861 (décalage 3),
  862 (N = 5, décalage 2).
- 861 (décalage 3) : identique à 860. 862 (N = 5, décalage 2) : écarts dès 1525, compteurs à une unité près plus
  octets bruts de manette (0x4d7798). Changement : `--fast-by-clock`, la frame du portage d'un contrôle trouvée par
  l'horloge du combat de PCSX2 plutôt que par le compteur de frames. 863 (essai), 864 (témoin : poke à 1400).
- 863 : l'horloge du combat identique (23 = 23) mais les autres compteurs à une unité près : la pause tombe au
  milieu d'une frame. Changement : `--fast-settle`, une avance d'une frame après chaque pause pour s'arrêter en fin
  de frame. 865 (décalage 2), 866 (décalage 1, celui de l'avance image par image). Témoin 864 : reprise au
  point de contrôle 1168, avant le combat (horloges 175 contre 42), à refaire sur une reprise en combat.
- 865 (décalage 2, fin de frame) : compteurs à une unité près. 866 (décalage 1, fin de frame, par l'horloge) :
  **premier contrôle identique** (1539), puis à 1566 des drapeaux de manette (PCSX2 voit une entrée que le portage
  n'a pas) : la pause arrive ~7 frames après la cible, les entrées de ces frames n'étaient pas encore écrites.
  Changement : entrées écrites step + 16 frames en avant (N plafonné à 40). 867 (essai), 868 (témoin : poke à 1600).
- 867 : **16 contrôles identiques sur 18, 2 à une frame près, aucun écart** (1514 → 2000 en 8 s). 868 (témoin) :
  le poke à 1600 trouvé au premier contrôle suivant (1619, seul mot 0x4ba2f8 00abcdef). Le mode rapide fonctionne
  en combat : par défaut avec `--fast`, frame par l'horloge et fin de frame. C6 à 70 %. Suite (A3) : parties
  complètes en mode rapide, 869 (partie3) et 870 (partie4).
- Décision (18/12, A2) : pas de lecture du disque à la vitesse d'un lecteur ; les chargements instantanés restent.
  La valeur du combattant 2 (ligne de l'id provisoire 15 sur console) sera corrigée dans le portage, avec Harry
  (build du jeu). D'ici là, le banc classe cet écart comme connu.
- 869 (partie3 complète en mode rapide, 1514 → 5308 en **55 s**) : 136 contrôles, 68 identiques, 15 à 1 à 3 frames
  près, 53 à l'écart. Écarts : 2580 (10 mots, un drapeau 0x4ba0c4 et des flottants, en plein combat, à vérifier
  en mode détaillé : 871), 3720-3947 (fin du combat : famille A1, caméra et pose), puis dès 3983 le second combat
  après chargement (famille A2). 870 (partie4) : reprise à 1276, avant le combat ; l'horloge du combat ne tourne pas
  encore, la frame trouvée par l'horloge est fausse (0x1b contre 0x4d), aucun contrôle identique. Le mode rapide ne
  sait pas encore traverser les phases hors combat ni les chargements : c'est le reste de C6. 872 : partie4 reprise
  à 2000 (en combat).
- 871 (mode détaillé 2500-2620) : changement de phase à 2588/2589, où le mode détaillé donne l'état du hasard ;
  l'écart du mode rapide à 2580 vient de là (rien n'est donné en mode rapide). 872 (partie4 reprise à 1882) : écart
  dès 1933 (mots de phase 0x52661c), la reprise n'est pas en combat. Changement : `--fast-handover`, le mode rapide
  s'arrête avant le prochain changement de phase du portage et le mode détaillé reprend la main. 873 (essai,
  1514 → 2700), 874 (témoin : poke à 2650, après la passation).
- C5 passé à 100 % (18/12) : plus aucune piste de gain (le temps restant est la réaction de PCSX2 à chaque image
  avancée) ; la suite de la vitesse passe par le mode rapide (C6).
- Ordre revu avec Harry (18/12, 23h30) : finir C6, puis E16, A1 et A2 à 100 % **avant** A3. A2 à 100 % passe par
  la correction de la valeur du combattant 2 dans le portage (build du jeu, avec Harry).
- Décision de Harry (18/12, 23h40) : les corrections du portage trouvées par le banc se font au fil de l'eau
  (A2 : valeur du combattant 2 ; A1 : caméra, si l'écart vient du portage), avec une pull request à chaque fois.
- Validé par Harry (18/12, 23h50), dans A1 : **remontée automatique de la cause**. Au premier mot qui diffère, le
  banc trouve l'instruction du jeu qui l'écrit (trace du portage), ce qu'elle a lu, quelle donnée lue diffère déjà
  de PCSX2 (mémoire comparée à la frame), et recommence jusqu'à la première différence de la chaîne. Le rapport
  donne : la donnée, la frame, la fonction qui l'écrit. Premier cas : la caméra de fin de combat. Ensuite valable
  pour tous les écarts, tous les jeux.
- 873/874 : la passation marche (mode rapide 1514 → 2129 en 10 s, 20 et 21 contrôles identiques, le reste à une frame
  près, aucun écart ; mode détaillé ensuite, changement de phase de 2151 passé avec l'état du hasard donné), puis
  arrêt à 2225 : le mode rapide écrasait le compteur de retards du mode détaillé (même nom de variable). Corrigé ;
  875 (essai), 876 (témoin : poke à 2650).
- 875 : passation à 2133, mode rapide 1514 → 2133 en 10 s (22 identiques, 1 à une frame près, aucun écart), puis
  mode détaillé propre jusqu'à 2700 (captures 2147 et 2447 identiques). 876 (témoin, poke à 2650) : le mot vu
  (0x4ba2f8), mais 6 frames après un changement de phase, là où le mode détaillé donne les mots : témoin mal placé,
  refait loin de toute phase. Changement : `--fast-return`, retour au mode rapide après un changement de phase, quand
  l'horloge du combat tourne et que le suivant est loin. 877 (essai 1514 → 3600), 878 (témoin : poke à 3300).
- 877/878 : retour au mode rapide en place (rapide → détaillé → rapide, 5 passages jusqu'à 3600), mais les contrôles
  après un retour à l'écart : au retour, PCSX2 était 9 frames plus loin que le dernier moment du mode détaillé
  (horloge 77 contre 68), et la remise à zéro de l'horloge à 2184 (début de round) tombait dans un passage rapide.
  Changement : départ du retour pris par l'horloge de PCSX2 ; les remises à zéro de l'horloge comptées comme des
  changements de phase. 879 (essai), 880 (témoin : poke à 3300).
- 879/880 : au retour, l'horloge de PCSX2 et celle du portage identiques (le départ par l'horloge marche), mais les
  remises à zéro de l'horloge étaient une fausse piste (elle repart à zéro régulièrement dans un round : passations
  inutiles, retirées). Vraie cause : après une passation, le mode détaillé place PCSX2 avec l'écart du point de
  reprise (horloge 9000 contre 0700 dès 1659), alors que le mode rapide l'a laissé ailleurs. Changement : l'écart
  repris là où le mode rapide laisse PCSX2. 881 (essai), 882 (témoin : poke à 3300).
- 881/882 : l'écart repris après la passation est pire (écarts dès 2135, alors que 875, sans ce changement, était
  propre de 2133 à 2700). Retiré : l'écart du point de reprise reste juste, le mode rapide suivant le compteur de
  frames de PCSX2 une pour une. Le dérapage de 879 venait de la passation à 1620 (fausse phase). 883 (essai : départ
  du retour par l'horloge, passations aux seuls changements de phase), 884 (témoin : poke à 3300).
- 883/884 : **le retour au mode rapide marche**. 1514 → 3600 : 4 passages rapides (57 contrôles, 55 identiques,
  2 à une frame près, aucun écart), passations aux changements de phase 2152, 2274, 2764, 3582 ; témoin : le poke de
  3300 trouvé au contrôle suivant (3301, seul mot 0x4ba2f8). Le mode détaillé entre deux ne montre que les familles
  connues (fin de round 2280 : drapeaux d'entrée, poses 0x4ba044/4c). C6 à 85 %. Changement : avec `--fast-return`,
  une reprise où l'horloge du combat ne tourne pas (avant un combat) commence en mode détaillé. 885 (partie3
  complète), 886 (partie4 complète, chargements entre combats).
- 885 (partie3 complète, rapide + détaillé) et 886 (partie4 complète) : les allers-retours marchent sur toute la
  partie (11 et 20 passages rapides, chargements compris, aucun plantage). partie3 : tous les contrôles identiques
  jusqu'à 3600 ; ensuite (fin du 1er combat, puis 2e combat) tous à l'écart. Cause : après un vrai écart (familles
  A1 et A2 : caméra, ligne du combattant 2), le mode détaillé donne les valeurs du portage et continue, le mode
  rapide ne donnait rien, donc tout ce qui suit diverge. Changement : `--fast-give`, à un contrôle à l'écart, les
  mots du portage donnés à PCSX2 (comme le mode détaillé), l'écart restant signalé. 887 (partie3), 888 (partie4).
- 887/888 (`--fast-give`) : partie3 identique jusqu'à 3600 ; après, des écarts qui restent : 3636-3690 (fin du
  1er combat : famille A1) et dès 4007 la valeur 0x4ba354 (1,2766 contre 1,3187) et 0x4d7ad4 : la ligne du combattant
  2 (famille A2), recalculée à chaque frame depuis la table, donc revient malgré les mots donnés ; elle disparaîtra
  avec la correction du portage (A2). partie4 : un écart propre au mode rapide dans le 1er combat (1824 : 0x526694 ;
  1875, 1979 : mots d'entrée), à éclaircir : 889 (mode détaillé 1700-2000), 890 (mode rapide N = 5, même
  passage). C6 à 90 %.
- 889 (partie4 en mode détaillé, 1582 → 2000) : propre (captures 1643 et 1943 identiques) : l'écart de 888 vient
  du mode rapide. 890 : au départ du point de reprise 1582, l'horloge de PCSX2 vaut 90 et celle du portage 91 : le
  mode rapide comptait ses frames à partir d'une de trop, la passation suivante décalait le mode détaillé (écarts
  dès 1630). Changement : le départ du mode rapide pris par l'horloge de PCSX2 aussi au point de reprise (comme au
  retour). 891 (N = 5), 892 (N = 20), partie4 1582 → 2000.
- 891/892 : le départ par l'horloge marche (1581, horloges égales) ; 892 (N = 20) : mode détaillé propre, puis
  10 contrôles rapides identiques sur 13, écarts à 1822 (un mot de l'objet d'entrée de l'ordinateur, 0x526694), 1874
  (son IA, 0x5267d8), 1978 (entrées). Cause : l'IA de l'ordinateur tire au hasard ; le mode détaillé donne l'état du
  hasard du portage à chaque frame, le mode rapide jamais. Changement : avec `--fast-give`, l'état du hasard du
  portage donné à chaque pause. 893 (partie4 1582 → 2000), 894 (partie4 complète depuis 1582).
- 893/894 : l'état du hasard donné aux pauses ne suffit pas : 1823 toujours à l'écart (0x526694, objet d'entrée de
  l'ordinateur), puis l'IA diverge. partie4 complète : fin de partie bonne (7696-8021 et 8541-8621 identiques),
  le reste à l'écart. Hypothèse : le hasard de PCSX2 dérive entre deux pauses (remué selon le temps qui passe, comme
  0x153ef0 déjà neutralisé des deux côtés), le mode détaillé le recalant à chaque frame. Relevé : mots du hasard
  différents à chaque pause, 895 (partie4, N = 5), 896 (partie3 jusqu'à 3600, où tout était identique).
- 895/896 : le hasard de PCSX2 dérive bien entre deux pauses. partie3 : toujours 8 mots, et tous les contrôles
  identiques (une dérive sans effet sur le combat). partie4 : 6 à 43 mots, et l'IA de l'ordinateur diverge (avec
  N = 5, dès 1652). Relevé des mots du hasard qui diffèrent à chaque pause (adresses, valeurs) : 897 (partie4
  1582 → 1900), 898 (partie3 1514 → 2100), pour trouver ce qui le remue dans PCSX2 et pas dans le portage.
- 897/898 : les mots du hasard qui dérivent : 0x4b5c40-0x4b5c54 (l'état d'un générateur, semé par 0x153008, lui-même
  appelé par la fonction de semis 0x154208, appelée une fois en 0x12d600 avec les compteurs de performance et le
  timer, donc pas la cause en combat), 0x579b98/9c en partie3, et en partie4 0x5fa4c4 (0x10 contre 6 ou 7, près de
  l'écart de 1823). Le mode détaillé ne garde le hasard aligné que parce qu'il le redonne après chaque appui (et à
  chaque frame avec `--follow-all`). Relevé : une frame jouée après chaque pause, le hasard comparé : 899
  (partie4), 900 (partie3), pour savoir si PCSX2 tire autrement en une seule frame.
- 899/900 : après avoir reçu l'état du portage, PCSX2 a déjà un autre hasard au bout d'une seule frame (6 à 12 mots).
  Indice : en partie3, la valeur de 0x4b5c40 de PCSX2 à une pause est celle du portage à la pause suivante (PCSX2
  en avance d'un tirage, ou des clés de frame décalées). Relevé : où se trouvent, dans les frames du portage, les
  mots du générateur de PCSX2 après une frame : 901 (N = 20), 902 (N = 40 : une avance qui dépend du nombre de
  pauses, ou du nombre de frames ?).
- 901/902 : après une frame, les mots du générateur 0x4b5c40 de PCSX2 se retrouvent souvent dans les frames
  suivantes du portage (1 à 3 frames plus loin) : même suite, PCSX2 en avance de quelques tirages. Le générateur
  0x4b5c40 n'est tiré qu'en 0x153ef0 (déjà neutralisé) ; il est avancé par 0x154208, appelée en 0x12d600 avec un
  nombre de pas pris dans les compteurs de performance et un timer (0x10001800) : un nombre qui dépend du temps,
  différent dans PCSX2 et dans le portage. Essai : 0x154208 neutralisée des deux côtés (`--extra-skip 154208`, sans
  toucher à state.txt, ses propres points de reprise, donc une première partie depuis le démarrage) : 903 (partie3),
  904 (partie4).
- 903/904 (0x154208 neutralisée) : sans point de reprise pour ce réglage, les deux ont tourné depuis le démarrage en
  mode détaillé (le mode rapide ne part que d'une reprise). Résultat utile quand même : la neutralisation ne casse
  rien (menus, adversaires suivis ; partie4 sans aucun écart jusqu'à 2000, partie3 4 petits écarts à 1366), et les
  points de reprise de ce réglage existent maintenant. Le mode rapide : 905 (partie3), 906 (partie4).
- 905/906 (0x154208 neutralisée, patch bien en place des deux côtés) : le hasard dérive toujours en une frame :
  l'hypothèse 0x154208 ne suffit pas. Doute sur la sonde elle-même : elle joue une frame par une avance image,
  qui fait parfois jouer deux frames au jeu (le cas des « paires ») et perturbe le passage rapide (contrôles à
  l'écart dès 1566 en partie3, alors que sans sonde tout était identique). Les relevés « une frame après » ne sont
  donc pas fiables. Sans sonde : 907 (partie4, neutralisation : l'écart de 1823 disparaît-il ?), 908 (partie3).
- 907 (partie4, 0x154208 neutralisée, sans sonde) : 8 contrôles identiques sur 13, écarts à 1693 (1 mot), 1821
  (1 mot), 1925, 1951, 1978 : à peine différent de 893. 0x154208 n'est pas la cause ; neutralisation non retenue
  (pas mise dans state.txt). 908 (partie3, même réglage) : identique à 883, tous les contrôles rapides identiques.
- Proposition faite à Harry (19/12, 5h40) : construire la remontée automatique de la cause maintenant, puis s'en
  servir pour finir C6 (le hasard de l'ordinateur en partie4 comme premier cas), puis E16, A1, A2, A3. En attente
  de sa validation.
- **Remontée automatique de la cause (19/12, 5h50, demandée par Harry, en urgence, avant la fin de C6)** :
  `replay.py --cause ADDR@FRAME` (`--cause-window N`, 30 par défaut ; `--cause-depth N`, 6 par défaut). Le banc
  vide la mémoire de PCSX2 et celle du portage à chaque frame de la fenêtre avant FRAME. Pour le mot : la première
  frame où il diffère, la fonction du jeu qui l'a écrit à ce moment-là dans le portage (et qui l'a appelée), les
  mots que cette fonction a lus pendant cette frame, ceux qui différaient déjà avant elle ; il suit celui qui
  diffère depuis le plus tôt, et recommence. Arrêts : une fonction dont toutes les entrées étaient identiques (le
  calcul diffère : l'endroit où chercher), un mot écrit par aucune fonction (DMA, IOP, chargement), le début de la
  fenêtre (plus ancien : relancer plus tôt). Les derniers bits des flottants, les compteurs (state.txt) et les piles
  sont écartés. Générique : rien de propre à SC3 hors state.txt. Premiers essais : 909 (témoin : poke à 1400, la
  remontée doit s'arrêter sur « écrit par aucune fonction » à 1400), 910 (premier vrai cas : la caméra de fin de
  combat, 0x46eed0 à 3790, fenêtre de 40 frames).
- 909/910 (premiers essais de `--cause`) : la mécanique tourne (vidage des deux mémoires sur la fenêtre, recherche
  de la première frame à l'écart, sans plantage). 909 : « pas à l'écart » : la valeur du témoin, 0x00abcdef, ressemble
  à une adresse (entre 0x100000 et 0x2000000, l'autre côté à 0) et la comparaison la range dans « un pointeur d'un seul
  côté » : témoin refait avec 0x7eadbeef (911). 910 : 0x46eed0 déjà à l'écart au début de la fenêtre (3750) ; le relevé
  OBSERVED du même essai le donne à l'écart depuis 3705 (la caméra 0x46ea50 depuis 3649, le début de la comparaison) :
  912, 0x46eed0 à 3712 avec une fenêtre de 22 frames (3690-3712).
- 911/912 : **912 : la remontée a trouvé un premier maillon** : 0x46eed0 (objet caméra) diverge pendant la frame
  3705, écrit par le code au label 0x135b08 (retour d'un appel), à partir d'un registre, donc sans lecture mémoire à
  cet endroit : la remontée s'arrêtait là. Changement : quand le mot est écrit juste après un appel (l'instruction
  d'avant le label est un `jal`), les lectures de la fonction appelée sont prises aussi. 911 (témoin) : la mémoire du
  portage était vidée avant l'écriture forcée de la frame (ordre dans le moteur) : vidage déplacé après les écritures
  forcées et les relevés (moteur, free_host.cpp), d'où une nouvelle compilation du banc. 913 (compilation), 914
  (témoin), 915 (caméra, avec la fonction appelée).
- À faire ensuite (validé par Harry) : une fois la remontée validée sur la caméra et le hasard de partie4,
  l'accélérer : ne vider que la mémoire utile, un seul passage du portage pour toute la chaîne, départ du portage
  depuis le point de reprise le plus proche.
- 913 : compilation du banc faite. 914 (témoin) : la remontée trouve bien la frame 1400 et la fonction qui écrit le
  mot à chaque frame (0x1b25c0, appelée de 0x1b263c), mais conclut à tort « calcul différent » : l'écriture forcée
  vient après celle du jeu. Changement : si la valeur en fin de frame n'est pas la dernière écrite par une fonction,
  la remontée le dit (« changé après, par aucune fonction du jeu ») et s'arrête : 916 (témoin refait).
- 915 (caméra) : **la remontée a passé deux maillons**. 0x46eed0 (objet caméra) diverge pendant la frame 3705,
  écrit au retour de l'appel 0x135b00 (`jal 0x133c70`) ; à ce moment, 8 des 9 mots lus diffèrent déjà, un tableau à
  0x8e2d18, 0x8e3008… (pas de 0x2f0 : un tableau d'objets) : PCSX2 souvent à 0, le portage avec des flottants (3.0,
  5.0, 2.0…), à l'écart depuis 3690 au moins. Suite : 917, 0x8e2d18 depuis 3600 (fenêtre 3645-3690). À surveiller :
  si ces objets sont seulement rangés ailleurs dans le tas de PCSX2, la remontée suit une fausse piste (à vérifier
  sur les vidages : mêmes valeurs à une autre adresse).
- Accélération de `--cause`, première étape (19/12, 6h20, Harry : « imagine s'il y a 100 bugs ») : la fenêtre ne
  touche plus aux passes 1 et 2 du portage (reprises du cache) ; une seule passe du portage vide la fenêtre et
  surveille déjà le premier mot (une passe de moins par recherche). Pistes suivantes : une seule passe par maillon
  (moteur : les lectures de la fonction qui vient d'écrire le mot), ne vider que la mémoire utile, départ du
  portage depuis le point de reprise le plus proche.
- Validé par Harry (19/12) pour C4 : la remontée est une option. À la fin du banc, le rapport HTML (servi en local
  par le banc, ouvert dans le navigateur) liste les écarts regroupés par famille, avec les images ; on coche les
  familles à remonter, un bouton « Remonter » lance les recherches les unes après les autres, et les causes
  s'affichent sous chaque famille. Le menu de réglages (BIOS, ISO, PCSX2, Proton) pourra y entrer aussi. ImGui reste
  pour l'onglet Debug de F2 dans le jeu. Regroupement automatique des écarts en familles (une remontée par famille,
  sur son premier mot) : juste après l'accélération de la remontée.
- Validé par Harry (19/12) pour `--cause` : la remontée se relance toute seule quand la cause est plus ancienne que
  sa fenêtre : nouvelle fenêtre plus tôt, PCSX2 repris du point de reprise le plus proche, seulement les passes
  nécessaires (pas tout le banc, pas les passes de référence). Un plafond de maillons reste comme garde-fou
  (une piste qui tourne en rond), signalé dans le rapport s'il est atteint.
- Pendant l'absence de Harry (19/12, 6h30) : `--cause` se relance seul quand la cause est plus ancienne que sa
  fenêtre (une commande `queue/0-cause-auto-<mot>-<frame>.cmd` ajoutée en tête de file : nouvelle fenêtre, reprise
  avant elle, maillons restants ; `--cause-no-auto` pour ne pas). Et une seule passe du portage par maillon : moteur,
  `PS2X_CAUSE=<frame>` garde toutes les lectures de cette frame dans un anneau (16 384) et les écrit avant chaque
  écriture surveillée : l'auteur et ce qu'il a lu, fonctions appelées comprises (les 1 500 dernières lectures prises
  comme entrées). Sans la nouvelle compilation, l'ancienne méthode (deux passes) reste. 918 (compilation), 919 (témoin),
  920 (caméra), pour comparer durée et résultat avec 916/917.
- 916 (témoin) : **juste** : « 0x4ba2f8 diverge pendant la frame 1400 ; la dernière écriture du jeu (0x1b25c0) laisse
  0, la frame finit à 7eadbeef dans le portage : changé après, par aucune fonction du jeu (écriture forcée) ». La
  remontée ne se trompe pas sur le cas simple.
- 917 (caméra, maillon 2) : 0x8e2d18 déjà à l'écart avant 3645. Vérifié sur les vidages de 3670 : **fausse piste**.
  Le tableau d'objets lu par la caméra est le même dans PCSX2, décalé de 0x100 (0x8e2d14 → 0x8e2e14, 0x8e3008 →
  0x8e3108…) : le tas est rangé autrement, ce n'est pas un écart de la logique. Changement : une entrée qui n'est que
  rangée ailleurs (ses 3 mots retrouvés à moins de 64 Ko dans PCSX2, aux derniers bits d'un flottant près) est
  écartée et signalée. 920 (caméra, refait avec la passe unique et ce filtre, après la compilation 918).
- 918 (compilation avec PS2X_CAUSE) faite. 919 (témoin, nouvelle méthode) : juste, mais 800 s comme avant : après une
  compilation, le cache du portage et les points de reprise sont tous à refaire (empreinte de la compilation), donc
  toutes les passes de référence ont tourné. 920 (caméra) repart du démarrage pour la même raison. 921 : le même
  témoin, cache chaud, pour mesurer le vrai gain.
- 920 (caméra, passe unique) : 1 148 s (premier passage après la compilation, tout refait). 0x46eed0 écrit au retour
  de 0x135b00 pendant 3705 ; la fonction a lu 310 mots, 35 à l'écart ; 36 entrées reconnues « rangées ailleurs »,
  mais d'autres mots du même tableau (zéros, voisins) restaient à l'écart : vérifié, tout le tableau est 0x100 plus
  loin dans PCSX2 (0x8e2d7c → 0x8e2e7c…). La remontée s'est relancée seule (0-cause-auto, fenêtres 3690, 3668,
  3646, 3624, 3602) : **cache chaud, 140 à 178 s par fenêtre** (contre 13 à 19 min). Mais elle suivait le tableau
  déplacé, de fenêtre en fenêtre, sans compter ces fenêtres comme des maillons. Corrigé : le décalage le plus
  fréquent des entrées déplacées est essayé sur toutes les autres ; un mot cible seulement déplacé arrête la
  remontée ; chaque nouvelle fenêtre compte comme un maillon. 922 (caméra refaite).

### Travail autonome du 19/12 (8h30) au 19/12 (15h) — plan validé

Sans aucune action de Harry. Dans l'ordre : finir la remontée automatique (`--cause`) sur la caméra (A1) et sur le
hasard de l'ordinateur en partie4 (C6), puis finir C6, puis E16, puis A1, puis A2. Au moins 2 tests en file,
réveils calés sur la fin des tests, réveils de secours (9h30, 11h, 12h30, 14h), bilan en français à 15h.
- La chaîne relancée seule sur le tableau déplacé s'est arrêtée d'elle-même avec la correction (fenêtre 3558 :
  « rangé ailleurs dans le tas, pas un écart de la logique : arrêt »). 921 (témoin, cache chaud) : juste, **266 s**
  (contre 800 s à froid, et 13 min avant l'accélération) ; une fenêtre de la chaîne : 140 à 178 s.
- 922 (caméra) : conclusion fausse (« entrées identiques ») : les vidages de PCSX2 de 3690 à 3705 manquaient. Cause :
  à une reprise, le banc reprenait la liste des moments à l'index enregistré par le point de reprise, alors que la
  liste de ce passage est plus longue (les frames de la fenêtre y sont ajoutées) : il sautait 16 frames. Corrigé :
  l'index est retrouvé par la frame du point de reprise. Ce défaut touchait toute reprise avec `--dumps` différents de
  ceux du passage qui a fait le point de reprise. 923 (caméra), 924 (témoin).
- 923 (caméra, vidages complets) : 0x46eed0 écrit en 0x135b08 avec la valeur rendue par 0x133c70 (un simple
  « lire le champ +0x18 de l'objet s1 » ; 0x133c60/68 lisent +0x10/+0x14) : la caméra recopie la position d'un objet.
  La remontée concluait « mêmes entrées » parce que l'heuristique « rangé ailleurs » (3 mots semblables à moins de
  64 Ko) écartait aussi les champs de cet objet, à une autre adresse dans PCSX2 mais avec d'autres valeurs.
  Remplacée par une méthode exacte : les pointeurs que les deux côtés gardent à la même adresse donnent des paires
  (adresse dans le portage, adresse dans PCSX2) ; un mot du tas est comparé à son jumeau dans PCSX2 (même écart au
  pointeur le plus proche en dessous, objet de 16 Ko au plus). Vérifié sur les vidages de 3670 : 0x8e2d18 → 0x8e2e18
  (40358d91 / 40358d83, les derniers bits), 0x8e3008 → 0x8e3108 ; 70 381 paires de pointeurs. 925 (caméra).
- 924 (témoin) : juste, 260 s. 925 (caméra, jumeaux du tas) : 399 s ; les 139 entrées du tas sont identiques à leur
  jumeau dans PCSX2 : **la remontée a resserré la cause de la caméra sur un calcul de la frame 3705 fait à partir
  d'entrées identiques**. La chaîne : 0x46eed0 (caméra) ← 0x133c70 (champ +0x18 d'un objet s1) ← 0x132220, qui
  construit la matrice de cet objet à partir de ses angles (+0x120, +0x124, +0.5) : fonctions 0x101398 et 0x101138
  (rotations : sinus et cosinus), puis 0x1010d0 (produit de matrices, VU0). Mêmes angles, autre résultat : le
  portage calcule autrement (fonctions mathématiques natives, arrondis du FPU ou de VU0). Essais : 926 (sin/cos du
  jeu au lieu des fonctions natives : `PS2X_NO_NATIVE=libm`), 927 (`PS2X_FPU_MATH=chop`, arrondi vers zéro).
- 926 (sin/cos du jeu) et 927 (arrondi vers zéro) : l'écart de la caméra reste à 3705 (valeurs à peine changées) : ni
  les fonctions mathématiques natives ni l'arrondi. Indice : la valeur de PCSX2 est celle du portage à la frame
  d'avant. Sur les vidages de 3670 : les pointeurs 0x46ee90-0x46eea4 sont **inversés** entre les deux côtés (portage
  0x46ec10, 0x46ea50, 0x46ec10… ; PCSX2 0x46ea50, 0x46ec10, 0x46ea50…) : les deux copies de la caméra (double
  tampon, 0x46ea50 et 0x46ec10) sont utilisées à l'envers ; l'objet lu par 0x133c70 est donc la caméra de l'autre
  tampon (celle d'une frame plus tôt). Lien avec 0x46e984 (alterne 0/01010000 dans le portage, 0 dans PCSX2, vu le
  18/12). La remontée ignorait ces pointeurs (« le tas rangé autrement ») : un pointeur est maintenant à l'écart
  quand celui de PCSX2 ne désigne pas le jumeau de l'objet du portage (995 pointeurs sur 188 077 dans le vidage de
  3670, dont 0x46ee94). 928 (caméra refaite), 929 (remontée sur le pointeur 0x46ee94 lui-même).
- 928/929 : rien de neuf : les jumeaux venaient aussi des pointeurs inversés de la caméra (0x46ea50 ↔ 0x46ec10 pris
  pour un déplacement). Corrigé : les jumeaux ne valent que dans le tas, après la fin de l'ELF ; les données statiques
  sont à la même adresse des deux côtés. 930 (pointeur 0x46ee94), 931 (caméra).
- 930/931 : sur les vidages de 3699-3701, les pointeurs de caméra 0x46ee90… sont **identiques** des deux côtés (ils
  alternent à chaque frame des deux côtés) ; l'inversion vue à 3670 venait de l'ancien appariement des vidages (port
  F-1 contre PCSX2 F, avant le correctif de reprise). Pas de tampon inversé, donc. Mais le relevé OBSERVED donne la
  caméra elle-même (0x46ea50, 0x46ea54) à l'écart **dès 3649**, bien avant l'objet 0x46eed0 (3705) : la remontée
  partait d'un effet tardif. 932 : `--cause 46ea54@3660` depuis 3600 (fenêtre 3630-3660, relance seule plus tôt si
  besoin).
- 932 : la caméra 0x46ea54 s'écarte pendant la frame 3647 : PCSX2 l'écrit, le port ne l'écrit pas cette frame-là.
  Les autres relevés de la même passe : la copie de caméra 0x46ec10 s'écarte la première (3421), puis 0x46ea50 (3484)
  ; le mot 0x46e980 (parité de trame, alternance des tampons) diffère à toutes les frames ; un changement de manette
  n'a plus les mêmes boutons à 3504 (PCSX2 6f9f7300, le port 7f9f7300). Le banc dit désormais, pour un mot écrit d'un
  seul côté, les écritures du port juste avant et juste après : si le port écrit la valeur de PCSX2 une frame plus
  tard, c'est un décalage de phase (une frame sautée ou jouée deux fois), pas un calcul. 933 : la même remontée avec
  ce relevé. 934 : partie4, `--cause 5fa4c4@1830` (l'état du hasard).
- 933 : le port écrit le quadruple mot de la caméra aux frames paires (3644, 3646, 3648…), PCSX2 change 0x46ea54 à
  3647. Les valeurs relevées ne pouvaient pas être comparées : une écriture de 128 bits était journalisée avec son
  premier mot (0x46ea50), pas avec le mot surveillé. Corrigé dans le moteur (branche bench) : le mot surveillé à sa
  propre adresse ; les écritures des bibliothèques natives (memcpy…) portent leur frame et la remontée les cite. 935 :
  build, 936 : la remontée de la caméra refaite.
- 934 : partie4, le mot du hasard 0x5fa4c4 s'écarte à 1808, écrit par 0x1533d0 (appelée de 0x15c558) ; parmi ses
  entrées déjà à l'écart : 0x46ec50, la copie de la caméra. L'IA du CPU lit donc la caméra : l'écart de C6 (partie4)
  et celui de A1 ont la même source. La remontée continue seule sur 0x46ec50 avant 1800.
- 0-cause-auto-46ec50-1800 (suite de 934) : la copie de caméra 0x46ec50 change dans PCSX2 à la frame 1791, le port
  l'écrit aux frames paires (1790, 1792) et sa valeur de 1792 est celle de PCSX2 à 1791 aux derniers bits près : la
  caméra est mise à jour une frame sur deux, les deux côtés en opposition de phase. La remontée reconnaît maintenant ce
  cas malgré l'écart de flottant. 935 : build fait (écritures de 128 bits). 937 : `--cause 46e984@3700`, l'écrivain du
  mot de parité de trame et ce qu'il lit, pour savoir d'où vient l'opposition de phase.
- 936 / 0-cause-auto-46ea54-3640 : sur cette passe, la caméra 0x46ea54 est déjà à l'écart à 3640 puis à 3620 ; la
  remontée recule seule (fenêtres de 20 frames). 937 : le mot de parité 0x46e984 est à l'écart à toutes les frames,
  la remontée ne donnait donc ni son écrivain ni ses valeurs. Ajouté : pour un mot déjà à l'écart au début de la
  fenêtre, ses valeurs des deux côtés aux premières frames (une opposition de phase s'y voit) et les fonctions qui
  l'écrivent dans le port. 938 : la parité refaite avec ce relevé.
- 0-cause-auto-46ea54-3600 : la caméra s'écarte à 3592, écrite par 0x101058 (appelée de 0x12a1a0) ; toutes ses
  entrées égales sauf le pointeur de tampon 0x46ee98 (PCSX2 0x46ea50, le port 0x46ec10) : les deux tampons de la
  caméra servent à l'envers.
- 938 : le mot 0x46e984, aux mêmes frames : PCSX2 01010000 / 00000000, le port 01000000 / 00010000. Ses écrivains
  dans le port : 0x12cf60 et 0x12ecfc. 0x12cf60 lit le registre CSR du GS (0x12001000), bit 13 FIELD (la trame paire ou
  impaire), et y recale la bascule de trame du jeu. Dans le moteur, FIELD est la parité du nombre de vblanks depuis le
  démarrage ; ce nombre n'est pas le même que dans PCSX2 (les chargements ne durent pas pareil), d'où la parité
  inverse et la caméra en opposition de phase.
- Option de banc ajoutée au moteur : `PS2X_FIELD_INVERT=1` (l'autre parité). 939 : build ; 940 : partie3 3347-3800
  avec l'option ; 941 : partie4 1700-2100 avec l'option. Si la caméra et le hasard de partie4 suivent, le banc
  choisira lui-même la parité de PCSX2 au début de chaque reprise.
- 940 (FIELD inversé dans le port dès le départ) : pire, la caméra à l'écart dès le début du combat (1291) au lieu
  de 3421. Les deux côtés sont donc en phase au départ et se décalent à un moment du combat (une frame où l'un des
  deux compte une trame de plus). L'option n'est pas la correction ; elle reste comme option de banc.
  0-cause-auto-46ee98-3580 : le pointeur de tampon déjà inversé à 3560, la remontée a épuisé ses pas.
  942 : partie3 entière, les pointeurs de tampon observés (`observe 0x46ee90 0x18`) pour la frame exacte de
  l'inversion.
- 942 (partie3 entière, reprise au point de reprise de 3647) : la caméra, sa copie et le mot de parité s'écartent
  tous ensemble à 3649, juste après la reprise ; les pointeurs de tampon, eux, restent les mêmes. Ce point de reprise
  porte la frame 4602 de PCSX2, celui de 932 la frame 4600 : après sa sauvegarde, l'avance suivante de PCSX2 a joué
  deux frames (« 4602 pour 4601 »). PCSX2 se retrouve alors une trame plus loin, et la caméra (mise à jour une trame
  sur deux) passe sur l'autre phase. L'écart de la caméra (A1) et celui de l'IA de partie4 (C6) viennent donc du
  banc, pas du portage.
- Corrigé : après chaque sauvegarde de point de reprise, l'état sauvé est rechargé tout de suite (rien d'en attente
  derrière) et un point de reprise où PCSX2 a bougé n'est pas gardé. Points de reprise passés en version 13 (tous
  refaits). 943 : partie3 entière ; 944 : partie4 entière.
- Correction générale : avant les dernières avances vers une pression, l'état de PCSX2 est sauvé ; si une avance
  joue deux frames (PCSX2 au-delà de la frame de la pression), cet état est rechargé et les avances refaites (3
  essais). Option pour s'en passer : `--no-undo-overshoot`. 943 (en cours) n'a que la correction des points de
  reprise ; 944 (partie4) et 945 (partie3) ont les deux.
- 943 (partie3 entière, points de reprise v13 rechargés après sauvegarde) : la pose de victoire (planche 16, port
  4847 / PCSX2 6071) et la reprise du combat (planche 17) ont la même caméra des deux côtés ; avant, la caméra de
  victoire différait. Deux avances jouent encore deux frames, chaque fois juste après un point de reprise (415 :
  800 pour 799 ; 4848 : 6072 pour 6071) : le rechargement ne suffit pas. La reprise générale des avances (944, 945)
  les couvre. Les relevés de caméra restent à l'écart sur ~400 frames (dès 1292, le chargement du combat), à
  regarder une fois 944 lu.
- 944 : `--auto-resume` repris à 8843 malgré `--until 2100`, rien comparé ; corrigé (reprise avant la frame d'arrêt).
- 9455 (partie4 1582-2100, détaillé) : aucun écart des combattants ni de l'IA ; la caméra et sa copie à l'écart dès
  la reprise, PCSX2 ayant les valeurs du port une frame avant ou après (les deux tampons échangés). Aucune avance
  n'a joué deux frames : ce n'était donc pas la cause. 946 (même plage, mode rapide) : l'IA s'écarte toujours à 1824
  (0x526694). Hypothèse : la parité de trame de PCSX2 à l'entrée du combat dépend de la durée de ses chargements,
  pas la même d'une partie à l'autre (943 presque en phase, 940 presque à l'opposé) ; une fois ses points de reprise
  faits, elle est figée. 947 (détaillé) et 948 (rapide) : la même plage, le port avec l'autre parité
  (`PS2X_FIELD_INVERT=1`), les points de reprise de PCSX2 gardés.
- 947/948 (le port avec l'autre parité FIELD) : la caméra du port identique au bit près, les mêmes écarts (l'IA à
  1829 en mode rapide). La caméra ne suit donc pas FIELD ici mais la bascule de trame du jeu (0x46e984). Les valeurs le
  montrent : la caméra de PCSX2 est la copie du port et sa copie la caméra du port, les deux tampons remplis à
  l'inverse dès la reprise. La bascule passe en `timer` dans state.txt (donnée de port à PCSX2 comme les compteurs
  des combattants). 949 (détaillé) et 950 (rapide) : partie4 1700-2100 avec ce don.
- 949/950 (la bascule 0x46e984 donnée) : rien ne change, mêmes valeurs au bit près que 9455/946. La caméra est
  écrite par 0x101058 appelée de 0x12a198-0x12a1c0, ses tampons choisis par les pointeurs de l'objet 0x46ea48
  (+0x448…+0x45c = 0x46ee90…), identiques des deux côtés ; seuls 19 des 323 écarts sont la valeur du port d'une frame
  voisine. Les pistes « frames jouées en double », « parité FIELD » et « bascule de trame » sont écartées.
  Méthode reprise depuis le début : la remontée sur la copie de caméra au premier écart d'une partie entière (943 :
  1292, le chargement du combat), 8 pas. 951 : partie3 (`--cause 46ec10@1300`), 952 : partie4 (`--cause 46ec10@1420`).
- 951 (partie3, `--cause 46ec10@1300`) : la copie de caméra s'écarte à 1292, au début du combat ; le port écrit la
  valeur de PCSX2 **3 frames plus tard** (1295) : la même suite de valeurs, décalée. Au début du combat, la caméra de
  PCSX2 démarre 3 frames avant celle du port, alors que les combattants sont alignés : la caméra d'intro suit un
  autre compteur que la logique des combattants (sans doute le temps, en trames), et les chargements ne durent pas
  pareil des deux côtés. À trouver : ce compteur, pour le donner à PCSX2 comme les autres compteurs de temps.
- 952 (partie4, `--cause 46ec10@1420`) : remontée partie sur un faux jumeau du tas (0x8e2e00, un pointeur dans PCSX2
  face à un flottant dans le port) ; la suite automatique (0-cause-auto-8e2e00-1390) suit une fausse piste.
- 951, suite : à 1292 le banc note « a phase word apart » : l'étape d'intro du combat (0x4f2ee8) change dans PCSX2 à
  1292, dans le port à 1294 (lectures et sons minutés autrement). Le banc donnait l'état de début de phase
  (`phasestate`) seulement quand PCSX2 arrive après le port ; ici PCSX2 arrive avant, rien n'était donné, et la
  caméra (hors `phasestate`) restait décalée. Corrigé : l'état est donné aussi quand PCSX2 est arrivé le premier, à
  la frame de changement de phase du port ; la caméra (0x46e980, 0xf80 octets) ajoutée à `phasestate`.
  953 : partie3 1200-1500 ; 954 : partie4 1300-2100 en mode rapide (l'IA à 1824).
- 953 (partie3 1200-1500, caméra dans `phasestate`) : l'état de début de phase donné à 1324 (PCSX2 5 frames après)
  porte maintenant la caméra ; après lui, la caméra et sa copie sont les mêmes à chaque frame jusqu'à 1500. Reste
  l'intro, 1292-1324 (~30 frames), où PCSX2 est en avance : le don « PCSX2 arrivé le premier » ne s'est pas fait
  (1294 n'est sans doute pas un moment comparé), à reprendre. 954 (partie4 rapide) en cours.
- Disque : 163 Go dans runs/, dont 140 Go de passes du port gardées par le cache (629 dossiers). Cache limité à ses
  24 passes les plus récentes, copies de mémoire de PCSX2 et des remontées supprimées après 30 min, 20 dossiers et
  2 jeux de points de reprise gardés ; `clean_disk.py` (nettoyage immédiat) et `du_bench.py` (mesure) ajoutés.
- 954 (partie4 1276-2100, rapide) : l'écart de l'IA à 1824 (0x526694) a disparu ; premier écart du mode rapide à
  1930, les drapeaux « commande acceptée » des combattants (famille déjà vue en A2). Caméra encore à l'écart 145
  frames dès 1452, où PCSX2 arrive 43 frames après le port. Corrigé : l'état de début de phase donné quand PCSX2 est
  arrivé le premier se fait à la première frame comparée après le changement de phase du port (pas seulement à sa
  frame exacte), sans le bloc entier des combattants s'il date de plus d'une frame. 955 : partie3 1200-1400 (l'intro),
  956 : partie4 1300-1700 (la caméra à 1452).

### Travail autonome du 19/12 (17h) au 20/12 (17h) — plan validé

Harry absent jusqu'au 20/12, 15h. Ordre : finir A1 (la caméra : intro de partie3, 1452 de partie4) et C6 (premier
écart du mode rapide, drapeaux « commande acceptée » à 1930) ; A1b (faux jumeaux du tas, saut direct à la frame où un
mot s'écarte) ; E16 ; A2 ; puis A3. Une fois tout cela fait : optimisation du code du banc (C2, nettoyage de
`replay.py`), sans changer ses résultats (témoins avant/après). Tests les plus courts possibles, au moins 2 en file,
disque surveillé (`du_bench.py`). Réveils de sécurité toutes les 4 h, résumé pour Harry le 20/12 à 15h.
- 955 (partie3 1200-1400) : le don « PCSX2 arrivé le premier » s'est fait à 1301 avec la mémoire du port de 1294 :
  la caméra remise 7 frames en arrière, écart sur 118 frames (29 avant). 956 (partie4 1300-1700) : 58 frames (145
  avant), même retard de 7 frames. Corrigé : passé une frame, la caméra est donnée avec les valeurs du port de la
  frame même (les blocs observés que le banc a pour elle), plus avec sa mémoire du changement de phase. 957 / 958 :
  les mêmes plages.
- 957 (partie3) : 29-33 frames d'écart de caméra dans l'intro, comme sans le don ; 958 (partie4) : 258 frames, pire.
  Donnée une seule fois, la caméra d'intro de PCSX2 repart de son propre état (son intro commencée 2 frames plus tôt,
  lectures et sons minutés autrement) : ce don rend les choses instables. Laissé à l'option `--phase-first`, éteint
  par défaut ; la caméra reste dans `phasestate` (donnée quand PCSX2 arrive après le port, 953 : bonne ensuite). L'écart
  de caméra pendant l'intro est un décalage de minutage des deux côtés, pas une erreur de calcul. 959 (rapide) et 960
  (détaillé) : partie4 1300-2100, la base pour C6 (premier écart du mode rapide).
- 959 (partie4 1300-2100 rapide) : premier écart à 1930 (drapeaux des combattants), caméra 145 frames. 960 (détaillé) :
  aucun écart des combattants ni de l'IA, mais la caméra à l'écart sur 508 frames : partie de l'intro (1394, PCSX2 en
  avance), jamais rattrapée. Les deux matrices de caméra (0x46ea50, 0x46ec10 ; des flottants, aucun pointeur) passent
  en `timer` : données de port à PCSX2 à chaque frame comparée, comme les compteurs des combattants. L'objet caméra
  (0x46eec0) reste observé. 961 (détaillé) et 962 (rapide) : partie4 1300-2100.
- 961 (partie4 1300-2100 détaillé, matrices de caméra données) : caméra et copie identiques à chaque frame, l'objet
  caméra à l'écart 1 frame (l'intro). Aucun écart des combattants ni de l'IA. **A1 : la caméra est réglée en mode
  détaillé.** 962 (rapide) : premier écart toujours à 1930 (drapeaux des combattants) ; entre deux pauses, l'état du
  hasard (0x4b5c40…) de PCSX2 s'écarte encore de celui du port (6 à 12 mots à chaque pause) : c'est lui, pas la
  caméra, qui reste pour C6. 963 : `--cause 4b5c40@1666` (qui écrit le hasard dans le port entre deux pauses).
- A1b : dans le tas, un pointeur face à une valeur d'une autre sorte (0x8e2e00 en 952) n'est plus suivi comme un
  écart. 964 : le témoin (poke à 1400) refait après ce changement.
- 963 (`--cause 4b5c40@1666`, partie4) : le hasard est tiré par 0x153c70, appelé surtout de 0x1ebb2c (plusieurs fois
  par frame) ; entre 1642 et 1647, PCSX2 a tantôt la valeur du port, tantôt celle de la frame suivante : un tirage de
  plus ou de moins d'un côté. À 0x1ebb18, le tirage n'a lieu que si un flottant calculé par une suite de mul.s/add.s
  est négatif : un flottant proche de zéro, arrondi autrement des deux côtés (la famille « flottants à quelques bits
  près »), change le nombre de tirages. Cause de C6 en mode rapide : l'arrondi des flottants du moteur, c'est-à-dire
  F1 (mul.s, PR #370, en attente du test sur PS2). En mode détaillé, le hasard est redonné et rien ne diverge.
- 964 : le témoin (poke à 1400) toujours trouvé après la modification des jumeaux du tas (A1b).
- E16 : dans 961, l'image 4042 du passage 1 est l'image 4043 du passage 2, sa 4043 la 4044 du passage 2, 4044 identique :
  une capture prise une frame à côté, jamais aux mêmes frames. Le banc prend maintenant chaque image des deux passages
  qui s'accordent sur elle et signale celles prises une frame à côté. 965 (3900-4100) et 966 (4800-5000) : partie4.
- 965/966 (E16) : le banc signale les images du port prises une frame à côté (4043, 8543 en partie4) et garde pour
  chacune celle des deux passages d'accord ; planches de 965/966 sans image décalée. Restent, à la fin des rounds :
  l'objet caméra (0x46eec0, non donné) à l'écart 71/112 frames, et les écarts des combattants dès 3755 (partie4) /
  3773 (partie3), la famille des poses de fin de round (A2). 967 : `--cause 4d7760@3756` (partie4), 968 :
  `--cause 4ba044@3774` (partie3).
- C6 : bloqué sur F1 (arrondi des flottants, PR #370) ; rien d'autre à faire côté banc pour l'instant.
- 967/968 (remontée sur les écarts de fin de round, A2) : « pas à l'écart dans la fenêtre » des deux côtés. Les
  copies de mémoire sont prises avant la comparaison et avant tout don : dans ces passes-là, PCSX2 n'avait donc pas
  l'écart. Dans 965, l'écart de 3755 tombe une frame avant le changement de phase de fin de round du port (3756,
  l'horloge du combat 50 → 1) : PCSX2 y est passé une frame plus tôt. Hypothèse : le moment exact de la fin de round
  varie d'un passage de PCSX2 à l'autre (minutage). 969 (partie4 3743-3800) et 970 (partie3 3647-3800) : les mêmes
  plages refaites, pour voir si l'écart revient.
- 969/970 : les écarts de fin de round reviennent à l'identique dans les passes normales (partie4 : 3755, puis
  3756-3800 ; partie3 : 3736 puis 3772-3795), mais pas dans les passes de la remontée, qui copient toute la mémoire de
  PCSX2 à chaque frame de leur fenêtre (32 Mo, une pause plus longue) : le moment de la fin de round dans PCSX2 dépend
  donc du temps réel (sons, IOP), comme le début du combat. Famille A2 : minutage de la fin de round, pas un calcul du
  portage. 971/972 : les mêmes plages avec `--phase-first` (l'état de la phase donné quand PCSX2 y est le premier).
- 971/972 (`--phase-first`) : aucun changement (57 et 33 écarts). Abandonné pour A2. A2 expliqué : la fin de round
  arrive dans PCSX2 une frame à côté selon le temps réel (sons, lectures), tous les mots des combattants sont ensuite
  décalés jusqu'à la phase suivante. Pas une erreur du portage. Le rapport sépare maintenant les écarts proches d'un
  changement de phase du combat (de 5 frames avant à 60 après) des autres. 973/974 : partie3 et partie4 entières, le
  rapport complet avec cette séparation.
- A3 (parcours Arcade complet) demande un nouvel enregistrement joué par Harry : en attente de son retour.
- 973 (partie3) : repris seul à 5147 (`--auto-resume`), seulement la fin : 160 écarts dès 5149. À refaire en entier :
  975 (`--full`). 974 (partie4 entière) : 273 écarts, dont 150 près d'un changement de phase et 50 de minutage
  (±1 à 3 frames) ; les autres à 2173-2177, 2589-2591, 2847-2860, 3157-3185, 3678-3681 et la fin de round 3767-3800
  (plus de 60 frames après la phase de 3704). Caméra donnée : ses matrices identiques partout ; l'objet caméra (observé)
  à l'écart sur 1263 frames. Images : une seule prise une frame à côté (8543), corrigée par le vote. Encore 6 « went
  past » : 4 de 1 frame (4344, 7944, 8544, 428 ; la reprise des avances n'a pas suffi) et 2 grands sauts dans les menus
  (556, 643 : l'attente d'un écran, autre mécanisme).
- 974 : aucune ligne « played past » : la reprise des avances ne s'armait pas, PCSX2 étant déjà au-delà de la
  pression en y arrivant (juste après un point de reprise : 4343 sauvé à 5727, 5729 pour 5728). Le rechargement à la
  sauvegarde est retiré (il ne tenait pas : PCSX2 repartait après le chargement) ; à la place, si PCSX2 est au-delà
  d'une pression juste après un point de reprise, l'état que ce point vient de sauver est rechargé et les avances
  refaites. Vérifié à la prochaine reconstruction des points de reprise.
- 975 (partie3 entière depuis le démarrage) : 972 écarts. Par centaine de frames : 2 à 1400, 1 à 1800, 30-45 par
  centaine de 3700 à 4000 (fin du round 1), puis presque chaque frame de 4460 à la fin (5300). Le dernier bloc : deux
  flottants du combattant 1, 0x4ba33c / 0x4ba354 (0,604 / 0,681 et 1,396 / 1,318), et leurs pareils au combattant 2
  (0x4d7abc, 0x4d7ad4), à l'écart dès le changement de phase de 4456 et jamais rattrapés malgré le don. 976 :
  `--cause 4ba33c@4462`. 974 (partie4) : un écart isolé à 2173, drapeaux du combattant 2 (0x4d7858…) ; 977 :
  `--cause 4d7858@2174`.
- 976/977 : encore « pas à l'écart dans la fenêtre » : ces écarts n'arrivent pas dans les passes de la remontée.
  La remontée le dit maintenant clairement (« not apart in this pass at all… depends on its timing ») au lieu de
  « derniers bits d'un flottant ». 978 (partie3 4247-4600) et 979 (partie4 1882-2300) : les mêmes plages en passe
  normale, pour savoir si ces écarts reviennent sans la remontée.
- 978/979 (passes normales) : les écarts reviennent à l'identique (4460, 0x4ba33c… ; 2173, 0x4d7858…), alors que les
  passes de la remontée, où PCSX2 avance frame par frame dans toute la fenêtre, ne les ont jamais. Le chemin de
  PCSX2 dépend donc de la façon dont le banc le fait avancer (librement entre deux moments, ou frame par frame).
  Piste : le VU1 en fil séparé de PCSX2 (MTVU), dont le minutage varie quand PCSX2 tourne librement. 980 / 981 : les
  mêmes plages avec `--no-mtvu`.
- 980/981 (`--no-mtvu`) : écarts identiques au bit près : le VU1 en fil séparé n'y est pour rien. Les pressions de
  manette sont lues à la bonne frame (357 sur 357). 982 / 983 : les mêmes plages en passe normale, mais avec la
  mémoire de PCSX2 copiée à chaque frame juste avant l'écart (`--dumps`, PCSX2 alors arrêté à chaque frame comme
  dans la remontée) : si l'écart disparaît, c'est l'arrêt frame par frame qui change le chemin de PCSX2.
- 982/983 (avec `--dumps` sur la fenêtre) : les écarts restent. Les copies de mémoire de 982 : à 4456, 0x4ba354 et
  0x4d7ad4 (combattants 1 et 2) déjà à l'écart (PCSX2 1,396 / 0,604, le port 1,318 / 0,681), 0x4ba33c et 0x4d7abc
  encore à 0 ; à 4460 ces deux-là reçoivent du port les valeurs données, mais 0x4ba354 / 0x4d7ad4 restent à l'écart :
  ce sont eux la source, posés avant 4456 (fin du round 1 ou intro du round 2). Les remontées de 976 partaient du
  mauvais mot. 984 : `--cause 4ba354@4456` (fenêtre 30) ; 985 : la remontée de 2173 (partie4) avec `--dumps`.
- 984 : 0x4ba354 déjà à l'écart à 4426, réécrit à chaque frame par 0x1b2650 (appelée de 0x1d5e60) avec la même
  valeur ; la remontée recule seule (0-cause-auto-4ba354-4426). Le rapport de 975 montre qu'il s'écarte dès 3925, le
  changement de phase de l'intro du round 2 (donné du port 3 fois, puis noté). 986 : `--cause 4ba354@3928` en partant
  directement de là. 985 (partie4, 2173 avec `--dumps`) : l'écart ne se produit pas dans la passe de remontée
  (minutage).
- 986 (`--cause 4ba354@3928`) : pas d'écart dans cette passe jusqu'à 3928 ; dans 975, l'écart y était donné du port
  à 3925 et 3928 puis noté à 3931 (PCSX2 le recalcule autrement après chaque don). 987 : fenêtre jusqu'à 3936.
- A1b, saut direct : quand le mot est déjà à l'écart au début de la fenêtre, la fenêtre suivante finit juste après
  sa première frame d'écart dans le dernier rapport (lignes « noted », dons, DIFFERENCE), au lieu de reculer de 30
  frames à la fois (0x4ba354 : 5 fenêtres de 4456 à 4306 pour un écart né à 3925).
- 987 : 0x4ba354 s'écarte à 3929, écrit par 0x1b2650 (appelée de 0x1d5e60) ; 48 de ses 444 entrées déjà à l'écart.
  La remontée a pris 0x88d3a5 (un octet du tas) alors que ses voisines 0x88d38c…0x88d3a4 sont 0x80 plus loin dans
  PCSX2 : faux jumeau. Corrigé : une entrée sans jumeau propre est essayée au décalage de ses voisines déplacées.
  988 : la même remontée refaite (la suite automatique sur 0x88d3a5 est une fausse piste).
- 988 : même résultat que 987. 0x88d3a5 est un octet lu seul ; la remontée comparait le mot de 4 octets, à l'écart à
  cause de l'octet 0x88d3a8 (PCSX2 0, le port 0x9f). Corrigé : une lecture d'un octet ou d'un demi-mot est comparée sur
  sa propre taille. 989 : la remontée refaite.
- PCSX2 du banc : fork RogerBytes/pcsx2, branche `bench-pine` (depuis v2.8.2). Six commandes PINE ajoutées (0x20-0x25 :
  mémoire entière vers un fichier et retour, avance d'exactement N frames, compteur de frames, sauvegarde et chargement
  d'état synchrones dans un fichier), l'émulation inchangée. AppImage compilée par GitHub Actions. `pine.py` s'en sert
  quand ce PCSX2 répond (lecture de toute la mémoire en un fichier), sinon comme avant.

### PCSX2 du banc (fork RogerBytes/pcsx2, branche `bench-pine`) — à faire

Fait (20/12) : PINE 0x20-0x2D (0x28-0x2B : avancer jusqu'à ce qu'un mot vaille X, plusieurs plages lues et écrites par un fichier ; 0x2C-0x2D : écritures surveillées dans PCSX2, journalisées dans un fichier sans pause, par les points d'arrêt mémoire de son recompilateur ; états non compressés et son coupé par réglages) ; avant : 0x20-0x27 (mémoire entière vers un fichier et retour, avance d'exactement N frames, compteur de
frames, sauvegarde et chargement d'état synchrones, pression de manette directe, image d'une frame dans un fichier).
Ordre : valider la première AppImage (elle compile, le banc s'en sert, résultats identiques à la 2.8.2 d'origine sur
une plage de partie4), puis :
1. Le banc branché sur les nouvelles commandes : avance par PINE au lieu des touches de la manette de contrôle,
   pressions de jeu par PINE au lieu de la manette virtuelle, images par PINE, points de reprise par fichiers.
2. Surveillance des écritures côté PCSX2 (points d'arrêt mémoire de son débogueur, exposés par PINE) : la fonction qui
   écrit un mot dans PCSX2, comparée à celle du port ; la remontée des deux côtés.
3. PCSX2 sans affichage entre deux captures (seulement si la vitesse reste un problème).
4. Lecture et écriture de plusieurs plages en un appel (les blocs comparés et les dons de chaque frame : aujourd'hui
   des milliers de petits messages).
5. « Avancer jusqu'à ce qu'un mot vaille X » (une phase, un écran, l'horloge du combat) : PCSX2 s'arrête de lui-même au
   bon moment au lieu d'être interrogé sans cesse.
6. Points de reprise sans compression (sauvegarde et chargement plus rapides, place disque surveillée).
7. Le son coupé côté sortie pendant les tests (sans toucher à l'émulation du son) : moins de travail pour la machine.
- 990 (passes du port côte à côte, tout refait) : sync test identique sur 7798 frames, partie4 1582-2100 sans écart des
  combattants, caméra identique partout.
- F1 / C6 : PCSX2 2.8.2 n'a pas de multiplication « exacte comme la console » (pas de PS2Float dans ses sources) ; son
  EE calcule en simple précision arrondie vers zéro (réglage « Chop »). Le moteur a déjà les réglages pour faire de
  même (`PS2X_FPU_MATH=chop`, `PS2X_FPU_MUL=chop`), essayés le 17/12 avant les corrections de caméra et de phase.
  994 / 995 : C6 (partie4 1700-2100, mode rapide) avec chacun d'eux : si l'IA ne s'écarte plus à 1824, le banc
  compare le port réglé comme PCSX2, et F1 reste la question de la console elle-même (PR #370).
- Fait (20/12, nuit) : la dernière AppImage de `bench-pine` est téléchargée d'elle-même par le banc à chaque test
  `--bench-pcsx2` quand elle est nouvelle (`fetch_pcsx2.update`) ; avance d'une frame par PINE (0x22, jamais deux) ;
  surveillance des écritures et des lectures dans PCSX2 (0x2C, 0x2F), chaque accès avec son adresse exacte, sa taille
  et sa valeur, filtrable par les adresses d'instruction d'une fonction (0x2E) ; défaut corrigé : plusieurs
  surveillances à la fois recevaient une adresse faussée.
- Remontée (`--cause`) avec le PCSX2 du banc : les écrivains du mot dans PCSX2 à côté de ceux du port ; un mot du tas
  rangé ailleurs dans PCSX2 cherché par les écritures de la même fonction (`--pcsx2-watch`, posé de lui-même sur la
  fenêtre suivante) ; les lectures de la fonction qui écrit le mot, côté PCSX2 (`--pcsx2-watch-read`, une passe mise
  en file d'elle-même une fois) mises en regard de celles du port dans le même ordre : la première valeur lue
  différemment apparaît, avec l'adresse de chaque côté. Tests : 996 (contrôle partie4), 997 (partie3-b050 3800-3940
  avec l'avance par PINE), 998 (remontée 0x4ba354), 999 (objet du tas 0x89ab2f).
- 20/12 matin : 9965 (partie4 1700-2100, tout par le fork) en 3 min 44 au lieu de 15 min 11 (990), mêmes résultats.
  Passes du portage reprises d'un état vérifié avant `--resume-at` (10 à 15 s chacune au lieu de 2 à 3 min) ; les
  écrans d'avant l'état leur sont rendus (sans eux, 99962 ne voyait pas l'écran du combat et ne comparait rien).
  Défauts trouvés et corrigés : capture par PINE appelée hors du fil GS (PCSX2 fermé, corrigé dans le fork, capture par
  la touche en attendant), PCSX2 resté ouvert après un test arrêté (Vulkan refusé aux suivants : le banc le ferme
  avant chaque test), relâche de la manette après la fermeture de PCSX2. Reste du temps PCSX2 : ~100 ms par frame,
  surtout la mise en pause et la reprise à chaque frame : verrou par vsync (« lockstep », PINE 0x30-0x32), la machine
  tourne et s'arrête à chaque vsync jusqu'au feu vert du banc, sans pause ni reprise ; vitesse illimitée pendant ce
  temps.
- 999982 (partie4 1700-2100, verrou par vsync, passes du portage en cache) : 1 min 29 au lieu de 15 min 11 (990) ;
  ~10 ms par frame côté PCSX2 au lieu de ~110 ; mêmes résultats (aucun écart, sync identique sur 700 frames, caméra
  identique). Avec le verrou, la touche de capture n'écrit plus d'image : captures par la commande PINE (corrigée).
  Cause des échecs Vulkan de la nuit : des weston et PCSX2 du banc restés ouverts après des tests arrêtés ; le banc
  ferme les siens (socket `bozo-bench-*`, AppImage du banc) avant chaque test et à la fin.
- Plus tard (idée validée) : le banc dans un conteneur (comparaison, remontée, cache, rapports, file), PCSX2 et le
  portage sous Proton restant sur la machine ; un petit orchestrateur sur la machine lance PCSX2 et le portage à la
  demande du conteneur, regroupe tous les processus d'un test pour tout fermer d'un coup, et sert de point d'entrée à
  l'interface graphique. Le banc marche sous X11 comme sous Wayland (son weston sans écran est indépendant du bureau).
- C6, trace instruction par instruction (999997, partie4 vers 1823, fonction 0x1eb000-0x1ec000) : 7057 instructions,
  1087 calculs à virgule. Additions et soustractions : PCSX2 suit la règle de la PS2 (un bit de garde, puis coupe vers
  zéro), 513 sur 513 ; le moteur fait déjà de même (ops_fpu.h, Q1). Multiplications (567) : PCSX2 coupe vers zéro
  (200 résultats où l'arrondi au plus près donnerait autre chose), le moteur arrondit au plus près (Q3) : c'est
  l'écart de cette fonction. `PS2X_FPU_MATH=chop` (994) remplaçait aussi la bonne addition par une coupe simple
  (faux) ; `PS2X_FPU_MUL=chop` (995) corrige cette fonction mais un autre écart reste à 1821 (tirage au hasard déjà
  différent à 1668) : à remonter avec `PS2X_FPU_MUL=chop`. F1 : la console elle-même (test PR #370 à lancer sur une
  PS2) ; ps2autotests (1.0 × 0x3fffffff = 0x3ffffffe) et PCSX2 vont dans le sens de la coupe.
- Remontée (20/12, matin), ce qu'elle couvre désormais : écritures et lectures du jeu des deux côtés (PCSX2 par son
  fork, filtrées sur la frame en cause), mises en regard dans l'ordre (sans le noyau ni la pile ; deux pointeurs qui
  diffèrent ne comptent pas comme un écart quand la mémoire est rangée autrement, mais comptent quand PCSX2 a l'objet
  du portage à la même adresse : il pointe alors vers un autre) ; l'adresse de chaque côté passée d'une étape à la
  suivante (`--cause-twin`) ; l'étape suivante lancée seule sur la première valeur lue autrement ; les copies
  matérielles dans la surveillance (DMA depuis l'IOP — fichiers du disque virtuel, carte mémoire, manette, son — et
  depuis le scratchpad) ; les registres du matériel lus (compteurs de temps : la valeur dite « un moment, pas un
  calcul », pas suivie) ; `--events` : les lectures du disque virtuel des deux côtés par frame, la première arrivée à
  une autre frame signalée (moteur : `PS2X_EVENT_LOG=1`).
- Ce qu'elle ne couvre pas encore : les programmes propres des unités vectorielles (VU0 en micro-mode, VU1 : surtout
  l'image ; les instructions VU0 « macro » du processeur principal sont dans la trace, sans les registres de la VU0 —
  à ajouter si un écart y mène) ; la comparaison du contenu du scratchpad entre les deux côtés ; la cause d'un écart de
  timing au-delà du premier événement décalé ; l'image et le son (E13).
- PCSX2 sans affichage (point 3) : pas utile pour l'instant (10 ms par frame avec le verrou) ; décidé sur les mesures (part du dessin dans chaque avance). Si on le
  fait : dessiner quand même les quelques frames avant chaque capture (flou de mouvement, traînées, reflets
  réutilisent l'image d'avant), puis comparer ces captures à celles du mode normal.
- Partie3-b050, round 2 : à 3924 PCSX2 arrive dans la nouvelle phase 34 frames après le port ; l'écart de 0x4ba354
  vient 5 frames plus tard : probablement encore une question de cadence, 997 le dira.
- F1 : la PR #370 (arrondi de mul.s) est déjà fusionnée dans BozoEngine. Reste seulement, sans rien bloquer, la
  confirmation sur une vraie PS2. C6 : selon 994/995 (le port réglé comme PCSX2).


### Remontée automatique, 20/12 (matin)

- Les problèmes trouvés en partant du démarrage, tous corrigés dans le banc : relâchement des boutons par PINE (directions), mauvais points d'arrêt (enregistrés après une longue attente de phase ; supprimés près d'un décrochage ; un point d'où la partie décroche tout de suite est écarté et le test refait), un ordre d'arrêt resté en attente dans la file, l'écart plus ancien remonté en premier (ordre : écart recopié, décrochage, puis mot noté), plus aucune recopie depuis le portage pendant une remontée (sauf à un changement de phase), la frame d'après prise quand la remontée s'arrête sur le mot lui-même.
- Les états du portage sont complets : vérifiés contre la passe entière 30 puis 500 frames après (0x4bc124 n'était pas un défaut d'état : l'intro démarre 2 frames plus tôt dans PCSX2, le portage écrit la même valeur 20,0 à 1293).
- Première remontée de bout en bout (lancée seule par celle de 0x4ba0d8 à 1424) : 0x4d9910 / 0x4d9920 (PCSX2 1f800000, portage 0) écrit à 1365 par la fonction 0x1e4ef0 (appelée de 0x1dbd28), qui lit 0x473e10 et ses copies 0x4f7e0c… : le compteur de vblanks depuis le démarrage (PCSX2 2278, portage 1353). L'écart vient du temps que chaque côté a mis pour arriver là (chargements plus longs dans PCSX2), pas d'un calcul. La remontée s'arrête désormais d'elle-même sur un compteur de temps (state.txt).
- À décider : faire terminer les chargements du portage aux mêmes frames qu'une PS2 (A2, disque), ou donner ce compteur depuis le portage (essayé le 16/12 : le banc perdait sa place).

- 20/12 après-midi : l'écart de 1424 (indicateur d'entrée du combattant 1, 0x4ba0d8, octet 0x4ba0da) remonté jusqu'à la fonction 0x1b2160 (appelée de 0x1d6028), qui écrit 1 dans le portage et 0 dans PCSX2 à partir des mêmes 267 mots lus ; mots calculés du compteur de vblanks (0x4d9910, 0x4d9920) donnés comme compteurs de temps ; écritures d'un octet prises en compte par la remontée.

### Plan de travail autonome jusqu'au 21/12 à 20h

Le banc tourne en continu, avec des tests toujours en file et des réveils programmés toutes les deux heures en plus de ceux calés sur chaque test. Ordre suivi :

1. Les remontées automatiques en cours (partie3 : 0x4ba0d8 à 1424 par 0x1b2160, et les nombres de la caméra à 1422 ; partie4 : le premier écart recopié, 0x4d7858 à 1583, avant 1821). Seul le point de départ est lancé à la main ; les corrections portent sur le banc, avec des contrôles de chaque étape.
2. A1c (registres VU0 vérifiés sur un vrai écart), A1e (demandes à l'IOP comparées sur la seule fenêtre de PCSX2).
3. E13 et tout le périmètre des données, avant le reste (décision du 20/12 : tout écart doit pouvoir se remonter, qu'il soit de logique, d'image ou de son), dans cet ordre, chacun relevé des deux côtés, comparé par frame et relié à la remontée :
   1. Image : captures à chaque frame, paquets envoyés au GS (les dessins).
   2. Textures : empreinte de chaque envoi, par frame.
   3. Modèles : données de sommets envoyées à la VU1 (VIF1), par frame.
   4. Mémoire de la VU1 : ce qu'elle fait des modèles.
   5. Carte graphique : mémoire (VRAM) et registres du GS (mode d'affichage, entrelacement, textures en place).
   6. Son : sortie audio enregistrée et comparée par frame.
   7. Mémoire du son (SPU2) et ses voix (quel son, quel volume, à quel moment).
   8. Vidéos : le décodeur IPU (cinématiques, aperçus).
   9. Carte mémoire : ce que le jeu y écrit (sauvegardes, options).
   10. Horloge de la console (date et heure lues par le jeu : sauvegardes, hasard).
   Correction du banc du 20/12 (A054, A057) : après l'attente de phase de 900 frames à 1294, le banc rechargeait l'état de PCSX2 d'un point de sauvegarde d'avant l'attente, PCSX2 repartait en arrière et le banc comparait ensuite un PCSX2 hors de sa place (l'écart « déjà là à 1410 » venait de là). Plus de rechargement après une attente de phase ; un auto-contrôle « place perdue » empêche toute conclusion dans ce cas. Avec la correction, l'écart de 1424 ne se produit plus ; la partie s'arrête à 1434 sur les flottants de la caméra (0x4bc128/0x4bc158), suivis par la remontée automatique.
   Remontée de partie3 (20/12 soir) : la remontée automatique est partie de 3773 et a reculé seule (3736, 3351, 3067, 2749, 2449, 1835, 1530) jusqu'à 0x4ba0d8 à 1424, l'indicateur d'entrée du combattant 1 écrit par 0x1b2160. Tous les écarts suivants en découlent. Cet écart n'apparaît que dans les passes à vitesse normale de PCSX2, pas dans les passes détaillées (plus lentes) : il dépend d'un minutage. Tests A063 à A066 : la même passe courte avec, une à une, ce qui ralentit la passe détaillée (relevé des lectures, copies de mémoire, portage depuis le démarrage), pour trouver ce qui le fait disparaître.
   Cause trouvée (21/12, A069 à A073) : en donnant à PCSX2 à chaque frame les deux flottants de la caméra 0x4bc128 et 0x4bc158 (petites valeurs, vers 0,004 à 0,009, quelques dixièmes d'écart relatif), les écarts de 1424 (combattant 1) et de 1468 (combattant 2) disparaissent. Les entrées des combattants dépendent donc de ces deux flottants. Le banc les laissait de côté comme une dérive de flottants (--float-drift) : la tolérance cachait la cause. Suite : remontée automatique de 0x4bc128 sans tolérance (A074).
   Précision (21/12, A076, A077) : le compteur 0x4d6050 n'est pas la cause (le donner ne change rien). Sans tolérance des flottants, la caméra 0x4bc128 vaut à 1422 un tout petit nombre dans PCSX2 (0x30000000, environ 5e-10) et exactement 0 dans le portage, puis à 1467 un tout petit nombre négatif : le signe de ce reste de calcul décide de l'entrée des combattants. La règle « deux flottants à moins de 0,0001 de zéro sont égaux » le cachait. Origine probable : les derniers bits des calculs flottants (0x4d9924, 0x4d9934 dès 1328), donc l'arithmétique flottante du moteur (point C6).
   Étapes automatiques ajoutées au banc (21/12) : après une remontée, (1) une racine de temps trouvée (compteur, suite décalée) est essayée comme compteur de temps dans une passe courte et gardée dans auto_timers.txt si l'écart disparaît ; (2) si la remontée s'arrête sans cause et que des flottants ont été tolérés avant la frame, ils sont donnés dans une passe courte, puis la liste est coupée en deux passe après passe jusqu'au mot qui compte, et la cause de ce mot est remontée sans tolérance. Vérification : A079 rejoue le cas de partie3 depuis 1424, sans aide.
   Son (A062) : la passe d'événements du portage joue librement (rien de donné par PCSX2) ; une fois le combat parti autrement, les sons de combat (hauteur tirée au hasard) ne se suivent plus. La comparaison des sons vaut jusqu'au combat ; au-delà, elle se lit avec les écarts de la mémoire.
   Horloge de la console (A058) : PCSX2 prend l'heure réglée comme l'heure locale du PC et donne au jeu celle du Japon ; le banc règle donc l'heure pour que le jeu lise 12:00, comme dans le portage.
   Constat du 20/12 (A053) : dans le portage de SC3, le jeu n'envoie presque rien par DMA (4 envois sur le test) : ses fonctions de dessin sont remplacées par le rendu natif avant de construire les listes. Les empreintes GIF/VIF1 servent donc aux autres jeux ; pour SC3, les données de dessin (listes, modèles, textures dans la mémoire du jeu) sont couvertes par la comparaison de la mémoire, et le résultat par l'image.
   Note (20/12) : le portage de SC3 dessine lui-même (rendu natif) ; il n'a ni VRAM, ni registres du GS, ni mémoire de la VU1. Ces trois points sont couverts par ce que le jeu envoie (listes de dessin GIF, modèles VIF1, textures dans le GIF : une empreinte par envoi, la même marche des chaînes DMA des deux côtés, BenchDmaDigest.h) et par l'image finale. Fait le 20/12 : les empreintes des envois GIF et VIF1 et des textures, des deux côtés, comparées dans --events ; à vérifier (A052, A053).
4. C6 (l'écart de 1821).
5. A2.
6. C2 (retrait du vote des images sur trois passes).
7. C3 et C4 (rapport).
8. C7 (ligne de commande pour un agent : rapport JSON, codes de sortie, AGENTS.md).
9. C8 (catalogue des corrections).

Bilan le 21/12 à 20h, avec le planning.

### A285–A290 (24/12 au soir)

- A285 (partie4-cd) et A286 (partie3-cd2) entiers, au réglage d'A259 (disque à 114 400 cycles par secteur, PCSX2 sans fastCDVD) : **inutilisables**. Sans le modèle de lecture de PCSX2 dans le portage, PCSX2 arrive à l'écran 0x8 environ 700 frames après le portage et dépasse un appui de 840 à 870 frames ; ce qui est comparé ensuite n'est pas un résultat. Erreur de choix de test.
- A284 (partie3-cd4 jusqu'à 1900) : pas un résultat non plus (PCSX2 51 frames après un appui à 1593). Les menus restent décalés surtout à la sélection (0xb : 328 frames où les mots de curseur diffèrent).
- Conclusion : les retards fixes du recalage (`retime.py`) changent les choix à la sélection.
- Nouveau recalage `--retime-menu-ready` (replay.py) / `--menu-ready` (retime.py) : chaque appui est placé sur la logique de son menu (les pas du compteur de menu le plus actif de l'écran, `MENU_COUNTERS` sans le mot de frame), à la même valeur que dans l'enregistrement, puis le même nombre de frames après. Un appui déplacé change les chargements qui suivent : un appui au plus est réglé par essai, les suivants suivent du même décalage. Compteur forçable par `RETIME_COUNTER`.
- A287 : l'enregistrement partie3 rejoué tel quel ne donne plus ses écrans avec le portage d'aujourd'hui (0x1e à 481 au lieu de 423). Le recalage « menu prêt » part donc d'abord de l'enregistrement recalé par écrans à l'allure d'origine (`partie3-base`, gardé).
- A289 (recalage) et A290 (comparaison jusqu'à 1900) en file.

### Recalage appui par appui (A289–A301, 24/12 au soir)

- A289 : les compteurs de menu (0x531170, 0x509f38) avancent à chaque frame, chargements compris. Ils ne disent pas quand un menu est prêt : recaler sur eux ne change rien (à la sélection, la partie revenait à l'écran 0x6 au lieu d'aller à 0xb).
- Nouveau critère (`replay.py NOM --retime NOUVEAU --retime-menu-ready`) : l'effet de chaque appui sur les mots de curseur (0x47689c, 0x5760e0, 0x5bc468, 0x614e70), lu de la frame avant l'appui jusqu'à l'appui suivant, comparé à celui de l'enregistrement recalé par écrans à l'allure d'origine (`partie3-base`).
  - appui qui change d'écran : jugé par l'écran obtenu ;
  - appui sans aucun effet : perdu (menu pas prêt), il attend lui-même, 5 frames par essai ;
  - appui avec une partie de son effet : pris, mais son chargement n'est pas fini à l'appui suivant ; l'appui suivant attend, de la durée lue dans la passe (frame où l'effet est complet).
- Corrections en route : fenêtre de lecture trop courte (A291 : 20 frames ; A297 : 120), attente mal placée (A293–A295).
- A299 : premier passage à l'écran 0xb avec le modèle de lecture PCSX2 (CROIX sur 0x6 : l'appui suivant attend 91 frames). A301 : la première flèche sur 0xb n'est prise que 30 frames plus tard que dans l'enregistrement.

### partie5 (25/12, nuit)

- Nouvel enregistrement partie5, fait avec le disque réglé comme PCSX2 (`PS2X_CD_TIMED=1 PS2X_CD_PCSX2_MODEL=1 PS2X_CD_PCSX2_SEEK=1`) : les anciens (partie1 à partie4 et leurs recalages) ne servent plus. Le recalage appui par appui (A289–A301) est abandonné.
- A303 : les deux passes du portage identiques ; tous les appuis des menus tenus jusqu'au combat. Premier écart dès la 2ᵉ frame du combat (1899) : 0x4ba7c0 / 0x4ba7c4 (compteurs) PCSX2 = portage − 1, 0x4ba0c8, 0x4f2eec, positions.
- Défaut du banc corrigé : à 2072 (fin de round dans le portage), PCSX2 était joué seul jusqu'à 900 frames vers la phase du portage, puis 816 frames après un appui. L'attente s'arrête maintenant quand l'horloge du combat de PCSX2 avance 60 frames de suite (`PHASE_RUNNING`) : son combat continue, les deux parties se sont séparées avant. A307 : arrêtée après 61 frames.
- Décision avec Harry (25/12) : l'état du hasard est donné à PCSX2 une seule fois (condition de départ, au premier appui), plus jamais ensuite (`--random-give-always` pour l'ancien comportement).
- A307 : avec le hasard donné une fois à 784, il reste identique jusqu'à la sélection 0xb ; à l'appui de 1477, 32 mots du hasard diffèrent. A308 liste ces mots (jusqu'à 1480).
- A306 (aucun hasard donné) : 663 mots diffèrent dès le premier appui (la graine du démarrage).
- A309 : cycles de PCSX2 par vsync au début du combat (0x4ba7c0, 0x4ba0c8, 0x4f2eec) pour le décalage d'une frame.

### Hasard et début du combat : le disque encore (25/12, nuit)

- A310 → remontée automatique : le hasard (0x4b5c40…) n'est séparé que par le temps. Ses tirages (0x153c70, appelée chaque frame depuis 0x1ebb2c à la sélection 0xb) arrivent 3 frames plus tôt dans le portage à partir de 1442 : la logique du menu y est décalée par les chargements des aperçus de personnages (mots de chargement 0x47689c / 0x5760e0 décalés de 2 frames vers 1438-1448).
- A311 → remontée : 0x4f2eec au début du combat, écrit par 0x1a6360 ; les changements de PCSX2 arrivent +12 frames plus tard au début, puis +6 : des chargements qui finissent plus tard chez PCSX2.
- Les deux écarts viennent donc des temps de lecture du disque, que le modèle mesuré (`PS2X_CD_PCSX2_MODEL`) ne suit qu'à peu près.
- PCSX2 du banc (bench-pine 8249a20) : chaque recherche dans le journal d'événements (`cdseek` : secteur, distance, tampon d'avance, ReadTime, rotation, vitesse, SpindlCtrl ; `cdseektime`). A312 : le jeu lit au démarrage en CAV x4 (SpindlCtrl 0x83, ReadTime 34 132 cycles IOP par secteur au centre, 16 758 vers 1 588 648), puis en CLV x2 (0x02, 34 133 cycles par secteur partout) ; recherches de 100 ms (≥ 14 764 secteurs) et 30 ms (≥ 16) ; lectures servies par le tampon d'avance (jusqu'à 16 secteurs).
- Moteur, branche `bench` (dcbfe31) : `PS2X_CD_PCSX2_EXACT=1` suit le lecteur de PCSX2 événement par événement (cdvdStartSeek, cdvdSectorReady, cdvdReadInterrupt), en cycles IOP (un cycle EE = 1/8), avec la vitesse lue dans le sceCdRMode du jeu (spindlctrl 0 → 0x83, 1 → 0x02, réglable par `PS2X_CD_SPINDL_MAP`). Les événements du portage donnent aussi ce spindlctrl.
- A313 compile, A314 (lecteur exact) et A315 (modèle mesuré) rejouent partie5 dans le portage seul jusqu'à 1910 : durées des lectures à comparer à celles de PCSX2 (A312).

### Lecteur exact de PCSX2 (25/12, nuit, suite)

- PCSX2 bench-pine b4f0e88 : les événements disque avec leur cycle IOP, et chaque secteur remis (`cdsector`).
- Moteur (branche `bench`) : `PS2X_CD_PCSX2_EXACT=1`. Les commits du banc de la soirée n'étaient pas sur `github/bench` (branche locale suivant `origin/tools/bench`) : la VM compilait l'ancien moteur (A313, A314, A315). Corrigé (dcbfe31 poussé, suivi `github/bench`).
- Correspondance de la vitesse (A317 contre A312) : spindlctrl 0 du jeu → 0x02 de PCSX2 (CLV x2) ; 1 (sa première lecture) → 0x83 (CAV x4).
- L'événement « secteur prêt » de PCSX2 n'est jamais déplacé s'il attend déjà (CDVDSECTORREADY_INT) : le modèle le déplaçait (39,5 trames pour 512 secteurs contre 34).
- A330 contre A323, lecture par lecture au cycle près : petites lectures exactes (0 à 5 cycles), grandes 0,01 à 0,11 trame trop courtes (une de 0,37). PCSX2 traite ses événements en retard de 98,5 cycles IOP par secteur en moyenne (14 565 secteurs) : retard moyen ajouté (df320b8). Le découpage en morceaux de 64 secteurs du pilote du jeu ne change pas la durée (lecture d'avance), il est modélisé quand même (2dd9ae9).
- Avec le lecteur exact (A331, A333) : à la sélection 0xb, l'appui de 1477 tombe à +144 des deux côtés et les mots de chargement 0x47689c / 0x5760e0 ne sont plus décalés. Le hasard est identique jusqu'à 1440 (historique d'A334) mais diffère à 1470. A335 (--cause-when) : les tirages de PCSX2 viennent maintenant 1 frame plus tôt que ceux du portage à partir de 1446 (sous le modèle mesuré : 3 frames plus tard). Remontée automatique en cours (écrivain 0x153c70 à 1446).
- Défaut du banc corrigé : une étape automatique déjà faite sous d'autres réglages (--port-env, --pcsx2-set) était sautée sans rien dire (A334). Elle est maintenant refaite (fichier .sig de ses réglages).
- Au début du combat avec le lecteur exact (A333) : le premier écart à 1895 est fait de pointeurs du tas (0x4b9fc8, 0x4ba010…) et de flottants.

### Le tas et malloc natif (25/12, nuit)

- A338-A339 : à la sélection, PCSX2 crée pendant la frame 1444 deux objets (vtables 0x57d7f8 / 0x57d7c0, leur fonction 0x1eba30 tire le hasard depuis 0x1ebb2c) à 0x8b648c ; le portage les crée pendant 1446, à 0x8b640c.
- A341 (historique de 0x47328c) : le tas est disposé autrement dès le démarrage (0x888a80 chez PCSX2, 0x888a00 dans le portage), écrit par 0x12d270 avec le résultat de malloc (0x147f20 → allocateur du jeu 0x14f388, arène 0x4767e0). Base de l'arène : 0x65e010 chez PCSX2, 0x65e000 dans le portage ; sbrk du jeu (0x57a260) : 0x8e4000 chez PCSX2, resté à 0x65e000 dans le portage.
- Cause : le moteur répond lui-même à malloc / free / _malloc_r… (libc.cpp, gameHeap) au lieu du newlib du jeu. L'option du banc `PS2X_NO_NATIVE=libc,libm` (déjà dans le moteur) laisse le jeu utiliser les siens.
- A343 : avec `PS2X_NO_NATIVE=libc,libm`, l'arène du portage = celle de PCSX2 (0x65e010, 0x197fc00) et 0x47328c = 0x888a80. Mais le banc passait encore `--native-rand` (le rand du moteur) : l'état du rand du jeu (0x579b98) restait à 1 / 0. Corrigé au banc : avec la libc du jeu, pas de `--native-rand`, l'état du hasard est lu dans la mémoire du jeu.
- A345 (lecteur exact + libc du jeu) : le hasard identique pendant toute la sélection (plus aucun mot à part à 1477, 1491, 1502…).
- A346 : au début du combat (1890) restent des pointeurs du tas (0x4ba010 : 0x8b7890 / 0x8b5950) et 0x4d77e0 (0x000d000d contre 0x000c000c). A347 : l'arène 0x4767e0 identique jusqu'à 1889. A348 : 0x4d77e0 à part à partir de 1650 (identique à 1620) ; remontée automatique en cours.
- À proposer à Harry : `PS2X_NO_NATIVE=libc,libm` et `PS2X_CD_PCSX2_EXACT=1` par défaut au banc ; un nouvel enregistrement avec ces réglages.

### Fin de nuit (25/12, matin)

- Réglages à garder pour la suite (partie5) : `PS2X_CD_TIMED=1 PS2X_CD_PCSX2_EXACT=1 PS2X_NO_NATIVE=libc,libm`. Avec eux : lectures du disque à moins d'un dixième de trame de PCSX2, tas identique, hasard identique pendant toute la sélection.
- Remontées en cours :
  - 0x509f98 / 0x509f9c (liste remplie par 0x152938 depuis 0x2062a4) : écritures décalées de −2 à +1 frame, à part depuis au moins 975 ; remontée automatique en cours (fenêtres de 120 frames).
  - 0x46dd70 (zone de calcul, écrite par 0x120e4c / 0x102e54 / 0x11e6dc, valeurs voisines de 32 000) : dernier bit différent (PCSX2 46faeeef, portage 46faeef0) entre 1380 et 1470, puis de nouveau à 1516. `PS2X_VU0_ADD=truncate` n'y change rien (A351). Famille connue des flottants à quelques bits (F1, la caméra) : à reprendre avec la trace des opérations flottantes (--pcsx2-trace des écrivains à 1380).
  - Au début du combat (1890) : pointeurs du tas (0x4ba010) et 0x4d77e0 : conséquences des deux pistes ci-dessus (allocations faites dans un autre ordre).

### Latence de fin de lecture (25/12, matin)

- Mesure (A330 contre A323, partie5) : d'une lecture à la suivante (début à début), PCSX2 met 1,15 frame de plus que le portage, lecture après lecture (0,9 plus tard dans la partie) : le temps que la fin de lecture remonte au jeu (pilote de l'IOP, SIF, scrutation par le jeu).
- Moteur (63ec56d) : avec `PS2X_CD_PCSX2_EXACT=1`, la fin de lecture que voit le jeu arrive 5 658 000 cycles EE (1,15 frame) après celle du lecteur (`PS2X_CD_DONE_LATENCY` pour la changer).
- A355 : les intervalles début à début tombent à 0,00 frame près sur la plupart des lectures du démarrage. Reste un cas : la lecture de N secteurs qui suit une lecture d'1 secteur au même endroit (579935, 741524, 778744, 894860…) : 9,23 frames dans le portage contre 10,39 chez PCSX2 (+1,16). Piste : l'attente bloquante sceCdSync(0) du portage reprend à la synchronisation verticale suivant la fin (cd.cpp, sync), celle de PCSX2 dès la réponse de l'IOP.
- A356 (partie5 jusqu'à 1480 avec cette latence) : le hasard diffère de nouveau à 1477. partie5 a été enregistré avec l'ancien modèle du disque : ses appuis ne tombent plus au même moment des menus. Un nouvel enregistrement avec `PS2X_CD_TIMED=1 PS2X_CD_PCSX2_EXACT=1 PS2X_NO_NATIVE=libc,libm` est nécessaire pour la suite.
- A358 / A360 / A362 (portage seul jusqu'à 320, chaque sceCdSync dans les événements) : le jeu n'attend jamais avec sceCdSync(0) au démarrage ; il interroge avec sceCdSync(1), soit en boucle serrée (88 000 appels dans une frame pour la première lecture), soit une fois par frame. La piste sceCdSync(0) est écartée.
- Les cas à +1,16 sont les lectures d'1 secteur avec recherche longue (741524, 778744…) : leur fin tombe 0,04 à 0,05 frame avant la scrutation de la frame dans le portage, juste après chez PCSX2. Les lectures à recherche courte (589287, 594093) ont 0,6 frame de marge et tombent juste.
- A363 / A364 (latence 1,25 puis 1,40 frame) : avec 1,40 frame (6 900 000 cycles EE), tous les intervalles du démarrage de partie5 sont à 0,02 frame près, sauf la toute première lecture (299615), attendue en boucle serrée : elle demande environ 1,0 frame. Une constante ne suffit donc pas. Moteur : 1,40 frame par défaut en attendant le vrai modèle.
- PCSX2 (fork, 65d869e) : chaque vsync et son cycle IOP dans le journal des événements, pour situer les fins de lecture par rapport aux scrutations du jeu et trouver le vrai modèle.
- Banc : un test arrêté (queue/stop) ou bloqué arrête aussi sc3.exe (sous Proton, hors du groupe de processus : A358 tournait encore et bloquait le préfixe pour A360). Prend effet au prochain lancement de la file.
- A366 (PCSX2 avec les vsyncs et les paquets SIF) : au démarrage, le jeu tourne en 50 Hz (737 280 cycles IOP par trame) jusqu'à la scène 0x22 (le choix PAL50 / PAL60, que R-AE passe), puis en 60 Hz (59,94 : PCSX2 à partir de sa vsync 490 ; le portage pareil, carte vide ou non, A382-A383). Le jeu appelle sceCdRead juste après une vsync ; le lecteur de PCSX2 démarre 0,078 trame plus tard (environ 54 000 cycles IOP, l'aller de la RPC). La réponse de l'IOP arrive juste après le dernier secteur : pas de latence à la fin.
- La « latence » de 1,15 / 1,40 trame cachait autre chose : après une lecture attendue à la trame, le jeu de PCSX2 appelle la lecture suivante 3 trames après l'avoir vue, celui du portage 2. C'est le travail du jeu lui-même, pas le lecteur. Moteur : départ 54 000 cycles IOP après l'appel, plus de latence de fin (la première lecture, attendue en boucle serrée, tombe alors juste). A370-A371 (départ à la vsync suivante) cachaient cette trame et décalaient la première lecture : abandonné (option `PS2X_CD_START_AT_VSYNC=1`).
- Suite : trouver la machine d'états du chargement qui compte ces trames (comparaison mémoire de partie5 jusqu'à 400, A376).

### Méthode (25/12)

- Aucune valeur ajustée pour faire coller les résultats : chaque élément d'un modèle (lecteur, délais, coûts) repose sur un événement mesuré dans PCSX2, avec son cycle exact.
- Si un résultat ne colle pas, on cherche la cause ; on ne la compense pas par une constante (les délais de fin de lecture de 1,15 puis 1,40 trame ont été retirés pour cette raison).
- Pendant les chargements, situer chaque mesure par rapport aux vsyncs de PCSX2 (événement `vsync` du journal) et non par la trame du banc : le compteur du jeu n'aligne pas les deux côtés à la vsync près.
- Avant de conclure sur un test, vérifier qu'il a tourné avec le bon code : moteur poussé sur `github/bench` et rebâti, aucun `queue/stop` en attente, sc3.exe bien arrêté entre deux tests.
- Une explication non confirmée par une mesure est écrite « hypothèse » dans la doc, jusqu'à la mesure qui la confirme ou l'écarte (la piste sceCdSync(0) de la latence de fin de lecture, écrite comme probable, était fausse).
- (26/12) Pour un écart d'un domaine que PCSX2 imite (lecteur CD, manette, vsync, DMA, SIF), lire d'abord son code dans le fork (`pcsx2/CDVD/CDVD.cpp` pour le lecteur, etc.), reproduire ses règles dans le moteur (branche bench), puis vérifier par un seul test court. La mesure à l'aveugle (bissection d'un mot sur plusieurs tests) ne sert que là où le code ne répond pas, par exemple les modules de Sony qui tournent tels quels sur l'IOP (la nuit du 25 au 26 : une dizaine de tests de 20 minutes pour situer un seul écart).

### Threads du jeu (25/12)

- A375 : avec le départ des lectures à +54 000 cycles IOP et sans latence de fin, 23 des 26 intervalles du démarrage tombent sur PCSX2 ; trois (594093, 595101, 595325) restent une trame trop courts dans le portage.
- Remontée de 0x55fdd4 (A378 et suite) : ce sont des numéros de thread, différents dès le démarrage. 0x558538 reçoit l'id du thread créé en 0x3f5694 (CreateThread, syscall 0x20) : 3 chez PCSX2, 2 dans le portage. 0x55fdd4 reçoit GetThreadId dans 0x3f4dcc : 1 puis 5 chez PCSX2, 4 dans le portage. La fonction 0x3f4dcc lit 276 fois chez PCSX2 contre 26 dans le portage avant son écriture.
- Hypothèse (à mesurer) : PCSX2 a un thread de plus, créé par une bibliothèque que le portage remplace par du code natif, et le chargement ne tourne pas dans le même thread ni au même moment : ce serait la trame en trop.
- Mesure en cours : PCSX2 (fork, f0291ab) note les appels de threads et de sémaphores (syscalls 0x20-0x4f) ; le moteur note les siens (`kcall`, `createthread`).
- A385 (PCSX2 avec les syscalls de threads) : au démarrage (sa trame 87), `_InitSys` → InitThread (0x43D238) crée le topThread de libkernel (syscall 0x20 depuis 0x43D2B8, entrée 0x43D160, priorité 0), id 2, le démarre et met le thread principal en priorité 1. Les threads du jeu (0x3F5694, 0x3F57FC, 0x3F5884, 0x3F590C) prennent ensuite 3 à 6. Dans le portage, le `_InitSys` du jeu est remplacé (sc3_frame.cpp, `initSys` : seulement InitSysRest) : pas de topThread, les threads du jeu en 2 à 5.
- Banc (branche bench du jeu, 74bb719, et du moteur) : `PS2X_GAME_KERNEL=InitThread` appelle l'InitThread du jeu depuis `initSys`, laissé à son propre code. Hypothèse à vérifier : les trois lectures en trop (594093, 595101, 595325) viennent du topThread absent (iWakeupThread passe par lui sur PS2). Nota : A387 semblait en corriger deux, mais le journal avait été lu en cours de route (lectures suivantes pas encore faites) : conclusion annulée.
- A395 (`PS2X_GAME_KERNEL=InitThread`, branche bench du jeu 74bb719) : topThread créé (id 2, entrée 0x43D160), les threads du jeu en 3 à 6 comme chez PCSX2 ; mais 16 intervalles sur 26 tombent alors une trame trop courts (contre 3 sans). Pas adopté : l'option reste, réglage du banc inchangé.
- Nouvel outil d'analyse (/tmp/an/kseq.py, à verser au banc) : les appels de threads et de sémaphores des deux côtés, par lecture et par trame. Constat : pendant les chargements, le jeu fait tourner ses threads à tour de rôle (0x3F4DCC : ChangeThreadPriority, ReferThreadStatus, SuspendThread, ResumeThread à chaque tour) ; le nombre de tours par trame diffère d'un côté à l'autre (PCSX2 15, 59, 10, 10, 25 ; le portage 20, 45, 10, 19, 9) et la lecture suivante part quand le travail du jeu est fini. Hypothèse : le temps d'exécution du code du jeu (coût des instructions EE) n'est pas le même ; mesure en cours : durée de chaque tour (cycle EE de chaque appel, des deux côtés).
- Numéros des sémaphores : PCSX2 commence à 0 (le sémaphore du topThread = 2 après les deux verrous de la libc), le moteur à 1 (`nextSemaId_ = 1`). À corriger avec les numéros de threads.
- A397 contre A385 (appels de threads et de sémaphores au cycle près, des deux côtés) : chez PCSX2, les appels de libcdvd et de la SIF bloquent le thread du jeu le temps de la réponse de l'IOP (sceSifCallRpc : CreateSema, WaitSema en 0x440334, réveil par _request_end en 0x43FB90), et pendant ce temps les autres threads tournent (la ronde de 0x3F4DCC continue). Durées mesurées (cycles EE, WaitSema → iSignalSema), par serveur : 0x2064B2C0 (commandes S, ex. sceCdGetError) médiane 426 000 (391 000 à 513 000, 24 appels) ; 0x2064B280 (commandes N, sceCdRead…) médiane 58 000 ; 0x2064B240 (fno 5, données selon la taille) de 10 000 à plusieurs millions. Le moteur répond à ces RPC sur-le-champ (libcdvd natif, sif.cpp) : le thread du jeu ne perd jamais ce temps.
- Lien avec le départ des lectures : le délai de 54 000 cycles IOP (≈ 432 000 EE) entre l'appel de sceCdRead et le départ du lecteur est du même ordre : l'aller-retour d'une RPC de libcdvd.
- À faire (moteur, branche bench) : une RPC de libcdvd bloque le thread appelant (les autres tournent) pendant la durée de l'aller-retour de l'IOP, mesurée par serveur dans PCSX2 ; puis revoir les trois lectures en trop et le topThread (A395).
- Moteur (branche bench) : `blockForCycles` (timer.cpp) fait attendre le thread appelant, les autres tournant (l'attente de DelayThread) ; `PS2X_CD_RPC_S=<cycles EE>` l'applique à sceCdGetError (RPC de commande S, serveur 0x2064B2C0).
- A399 (`PS2X_CD_RPC_S=426000`, la médiane mesurée) : les 26 intervalles début à début du démarrage de partie5 tombent sur ceux de PCSX2 à 0,02 trame près ; reste la première lecture à −0,14 trame (dans la même trame). Les trois lectures en trop venaient de là : le thread du jeu ne perdait jamais le temps de la réponse de l'IOP.
- Suite : A400 (partie5 jusqu'à 1480 avec ce réglage, comparaison mémoire et événements) ; les autres appels de libcdvd et de la SIF que le moteur sert sur-le-champ (même mesure par serveur) ; la variation de cette durée (391 000 à 513 000 cycles) à expliquer (phase de l'IOP) avant d'en faire plus qu'une médiane.
- A400 (partie5 jusqu'à 1480 avec `PS2X_CD_RPC_S=426000`) : la logique des menus de PCSX2 prend de l'avance : +2 trames à 858 (écran 0x6), +4 à 950, +9 à 1318, +19 à 1480 ; au premier appui (784), 462 petits mots déjà à part. partie5 a été enregistré avec l'ancien modèle, mais une avance qui grandit d'écran en écran est un écart de temps, pas d'appuis. Hypothèse : les autres RPC servies sur-le-champ par le moteur (carte mémoire, son 0x90000200, serveur 0x81000201 de 4096 octets à chaque trame, commandes N) ; mesure à faire par serveur et par fonction, comme pour sceCdGetError, avant de les modéliser.
- L'enregistrement partie6 attend que les menus tiennent (sinon il faudrait le refaire).
- Moteur : `PS2X_CD_RPC_S` couvre maintenant toutes les commandes S de libcdvd (sceCdGetError, sceCdMmode, sceCdGetDiskType, sceCdBreak, sceCdReadClock) et `PS2X_CD_RPC_N` sceCdNcmdDiskReady (wrapper `withRpc`, cd.cpp).
- A402 (S 426 000 + N 45 600) : les 26 intervalles du démarrage deviennent tous une trame trop courts (comme avec le topThread, A395) ; une attente ajoutée sur ce chemin rend le portage plus rapide d'une trame, pas plus lent : à comprendre (ordre des threads dans la ronde de 0x3F4DCC ?). N pas adopté.
- A403 (S + N, jusqu'à 1000) : l'avance des menus de PCSX2 reste la même qu'avec S seul (+4 à 950) : elle ne vient pas des commandes N.
- Mesure A400 (attente RPC totale chez PCSX2, en trames de 50 Hz, sur 1 863 vsyncs) : serveur 0x2064B240 (fno 5, 0x81000201 côté moteur) 37,1 (dont 33 entre les vsyncs 100 et 200) ; commandes N 31,8 (1 064 appels sans données) ; commandes S 26,8 (388 appels). Les appels N et S ont lieu juste après une vsync, la réponse 0,08 trame plus tard (S) ; N bimodal (44 000 pendant une lecture, 246 000 hors lecture : hypothèse à vérifier).
- Démarrage, en absolu (A399 contre PCSX2, vsyncs du portage lues dans son journal, les deux premières à 60 Hz) : pas de vsync de retard (une première lecture de ce point, en unités de 50 Hz depuis 0, était fausse : retirée). L'appel de 579934 tombe juste après la même vsync des deux côtés (portage vsync 10 + 0,004, PCSX2 163 + 0,0x) et son départ au lecteur aussi (+0,077 / +0,069). La première lecture (299615) dure autant des deux côtés (3 721 000 cycles IOP) ; son écart de −0,14 trame est la phase de son appel : le portage l'appelle avant la vsync où le jeu passe en 50 Hz (cycle 17,04 M, vsync à 17,69 M), PCSX2 juste après la sienne (le BIOS de PCSX2 a tourné avant, le portage part du cycle 0). Sans effet sur la suite : les lectures suivantes partent toutes d'une vsync.
- A404 (S seul, mémoire entière à 300 et 600) : 9 067 mots à part dans 0x400000-0x700000 à 300 (589 blocs), 4 729 à 600 : remontées automatiques lancées (A405 : 0x472424@300, A406 : 0x46e894@300).
- Remontées A405/A406 (partie5 jusqu'à 300, `PS2X_CD_RPC_S`) : les écarts à 300 remontent au démarrage.
  - 0x46F880 à part dès la trame 18 : écrit par 0x12A0D8 ; PCSX2 0x3F695EC3 (0,9116), le portage 0x3F888888 (1,0667 = 16/15). Chez PCSX2 la fonction fait 697 022 lectures avant son écriture, dans le portage 1 159 : hypothèse, un facteur de vitesse que le jeu mesure (boucle de calibrage sur une horloge) et que le portage obtient autrement. À vérifier : ce que lit 0x12A0D8 (horloge, compteur de vsync, timer) et qui fournit la valeur dans le portage.
  - 0x5BC794 à part dès la trame 6 : écrit par 0x10EF4C (appelé de 0x10F940), qui ajoute des nombres de qwords à un paquet de DMA de la mémoire rapide (0x70000000) ; PCSX2 0xE puis 0x11, le portage 0x22. Hypothèse : un paquet de dessin construit autrement par le portage (2D native, `sc3:2d`) ; à vérifier avant de le compter comme écart de logique.
  - 0x473DD8 (292) et 0x46E894 / 0x46E8D0 : décalages de temps, ou conséquences des deux ci-dessus.
- 0x46F880 (= 0x46EA50 + 0xE30) : 0x12A0D8 y écrit 0x46EA50+0x3A0 (0x46EDF0) multiplié selon l'octet 0x473DD8 et le champ 0x50 de *(0x46EA30) par 0,8287 (0x3F54279A), 0,8036 (0x3F4DB9CC) ou 0,9697 (0x3F783E0F), ou rien. Le portage écrit 16/15 tel quel. Ce n'est pas le format d'écran (le banc démarre en 4:3 des deux côtés : `SC3_WIDE_START=0`). Historiques en file : A407 (0x473DD8), A408 (0x46EDF0).
- A407/A408 : 0x473DD8 = 1 et 0x46EDF0 = 1,1 des deux côtés. Donc 1,1 × 0,8287 = 0,9116 chez PCSX2 (champ 0x50 de *(0x46EA30) non nul) et 1,1 × 0,9697 = 16/15 dans le portage (ce champ nul) : l'écart est le champ 0x50 de la structure pointée par 0x46EA30. Remontée automatique en cours (écrivain 0x12F6A0, trame 1).
- Le champ 0x50 de 0x46E880 est écrit par 0x12D57C selon sceScfGetAspect (0x42AB18) : 2 (16:9) → 1. Chez PCSX2 la console répond 16:9 (champ 1, facteur 0,9116), le portage 4:3 (`SC3_WIDE_START=0` dans games/sc3_pal.toml, champ 0, facteur 16/15). Le format d'écran de la console diffère donc entre les deux côtés jusqu'au chargement de la sauvegarde. Test : `--port-env SC3_WIDE_START=1` (A411 sur 0x46F880, A412 mémoire à 300). Si confirmé : le réglage du banc à aligner sur la console de PCSX2 (ou l'inverse), à décider avec Harry ; le commentaire du toml (« as the disc does ») est faux pour le BIOS de PCSX2 utilisé.
- A411 (`SC3_WIDE_START=1`) : 0x46F880 toujours à part (PCSX2 0,9116, le portage 0,825 = 1,1 × 0,75) : en 16:9, le portage remplace ce calcul par le sien (son grand écran), il n'est donc pas comparable en 16:9. Le banc reste en 4:3 et c'est la console de PCSX2 qui est alignée : fork PCSX2 `BENCH_OSD_SCREEN=0|1|2` (le type d'écran de la console, BiosTools.cpp), que replay.py passe selon le `SC3_WIDE_START` du portage (0 → 4:3). Vérification : A413 (0x46F880 à 300), A414 (mémoire à 300).
- A413 (console de PCSX2 en 4:3, fork 4918439) : 0x46F880 égal des deux côtés de 60 à 270 (à part dès 18 avant) ; de nouveau à part à 300 (PCSX2 1,1, le portage 16/15) : remontée en cours. A414 : 9 063 mots à part à 300 dans 0x400000-0x700000 (9 067 avant) : le gros des écarts à 300 a une autre cause ; chaînes automatiques en cours (0x47339C à 150, 0x473E20 à 237, 0x46F880 à 292).
- Remontée suivante (A413 et suites) : le plus ancien écart trouvé est 0x47339C à la trame 37, juste avant le tampon de la manette (0x4733A0) : PCSX2 0 puis 7, le portage 4 dès avant. 7 = DualShock 2 en analogique, 4 = numérique (pad.cpp, `infoMode` : 4 tant que scePadSetMainMode n'a pas mis l'analogique, puis 7 après deux trames). Écrit par aucune fonction du jeu dans le portage (la libpad native). Hypothèse : la machine d'états de libpad (prête plus tôt et en numérique dans le portage ; chez PCSX2 prête à 37 et déjà analogique) ; à vérifier : à quelle trame le jeu appelle scePadSetMainMode des deux côtés, et le mode de départ de la manette du banc dans PCSX2. Suites : 0x473E20 (237, écrit par 0x12FBF8 : 762 327 lectures chez PCSX2 contre 759), 0x46F880 de nouveau à part à 292 (0x12A0D8, 604 698 lectures contre 1 721).
- A418 (portage seul, événements de la libpad) : le jeu lit la manette dès la trame 4 (tampon 0x4733A0, mode 0x41 numérique), appelle scePadSetMainMode (analogique, verrouillé) aux trames 4 et 5, et lit 0x73 (analogique) dès la trame 5. 0x47339C garde le mode de la première lecture (4). Chez PCSX2, 0x47339C reste 0 jusqu'à la trame 37 puis 7 : la manette n'y est prête qu'à 37. Hypothèse : la manette virtuelle du banc arrive tard dans PCSX2 (SDL), ou le pilote de manette de l'IOP met ce temps à la trouver. Mesure en cours : fork PCSX2 (commande de manette par commande, avec le mode répondu et le cycle IOP).
- A419 (fork PCSX2 a1d0658, commandes de manette) : le pilote de manette de l'IOP envoie une commande par trame. Trame 149 (vsync de PCSX2) 0x42 lecture (réponse numérique 0x41) ; 150 0x43 config ; 151-159 en config (0x45, 0x46, 0x46, 0x47, 0x4C, 0x4C, 0x4D, 0x41, 0x43 : réponse 0xF3) ; 160-163 lectures numériques (0x41) ; 164 0x43, 165 0x44 (le changement de mode demandé par scePadSetMainMode), 166 0x43 ; 167-168 lectures analogiques (0x73) ; 169-178 une seconde passe de config (même suite). Le portage : manette prête et numérique dès sa trame 4, analogique dès la 5 (pad.cpp, sans ces trames de config). Ce n'est donc pas une manette branchée tard : c'est le déroulé réel du pilote, que pad.cpp ne suit pas. À faire (moteur, branche bench) : faire suivre à la libpad native ce déroulé, une commande par trame (états FINDPAD, EXECCMD, STABLE et mode lu selon la commande en cours), mesuré ici ; puis vérifier 0x47339C (PCSX2 0 → 7 à la trame 37 du banc).
- Moteur (branche bench) : `PS2X_PAD_PCSX2=1` (pad.cpp) suit le déroulé du pilote mesuré : pas de lecture avant que le pilote ait trouvé et configuré la manette (12 trames après scePadPortOpen), scePadSetMainMode pris seulement d'une manette stable et pas pendant un changement en cours (le jeu le redemande à chaque trame), changement de mode en 3 trames puis configuration de nouveau (états pendant les configurations : hypothèse). A424 : première lecture à la trame 13 (numérique), changement accepté à 13. A425 : 0x47339C = 7 des deux côtés à 60 (4 contre 7 avant). Vérification de la trame exacte (A426) et des écarts à 300 (A427) en cours.
- A426 : 0x47339C = 7 des deux côtés dès 38. A427 (RPC S, console 4:3, manette) : encore 9 062 mots à part à 300 dans 0x400000-0x700000. Parmi eux, les pointeurs du double tampon (0x46EE90…) inversés : les deux côtés ne sont pas sur la même parité de trame à 300 (une trame de jeu de plus ou de moins quelque part avant) ; le reste en découle en bonne partie (hypothèse). Remontées : A428 (0x46EE90), A429 (0x46CD00).
- Chaînes A428/A429 : les plus anciens écarts sont au tout début. 0x46CD00 (trame 3) = le numéro rendu par AddIntcHandler (0x10EED0) : 4 chez PCSX2 (le BIOS a déjà les siens), 1 dans le moteur. Moteur : `PS2X_PS2_IDS=1` (kernel.cpp) numérote les gestionnaires d'interruption à partir de 4 (vérification A431). 0x5BC794 (trame 6, 0x10EF4C) et 0x5BC814 (trame 14, 0x10E968 depuis 0x12E0D8 : PCSX2 0x20000, le portage 0x03030303) : le constructeur de paquets de DMA en mémoire rapide ; remontée A432.
- A431 (`PS2X_PS2_IDS=1`) : 0x46CD00 = 4 des deux côtés. A432 : 0x5BC794 / 0x5BC814 sont écrits par le constructeur de paquets de dessin (0x10EF4C, 0x10E968) ; le portage remplace plusieurs fonctions de ce chemin (Begin 0x10F4C0, PacketFlush 0x10F8C0, SyncPoint 0x10F9D8, GifPacketClose 0x10F810, FrameKick 0x10F0A0 : sc3_packet, sc3_meshes, sc3_ot, sc3_textures, sc3_frame) : ces mots de dessin diffèrent par construction. À décider avec Harry : les déclarer au banc comme zone de dessin du portage (comparée à part, affichée dans le rapport, pas ignorée en silence) ou les laisser.
- Parité du double tampon 0x46EE90 : à part de 60 à 210, égale à 240-270, de nouveau à part à 299 : le nombre de trames dessinées pendant les chargements diffère par moments du compteur de trames du jeu (hypothèse : le travail des threads pendant les chargements, déjà vu sur les lectures). Mesure d'ensemble lancée : A433, partie5 jusqu'à 1480 avec tous les réglages du jour (RPC S, console 4:3, manette PCSX2, numéros PS2), à comparer à A400 (avance des menus +2 à 858, +4 à 950, +19 à 1480).
- A433 (tous les réglages du jour) : l'avance des menus de PCSX2 est la même qu'en A400 : +2 à 858, +4 à 950, puis +3, +4, +5, +6, +7, +8, +9, +10 aux appuis de 1125, 1198, 1211, 1222, 1239, 1290, 1318, 1331 : une trame de plus à chaque appui. 471 mots à part au premier appui (462 avant). Hypothèse : la prise des appuis (le banc ou la libpad), pas le temps des chargements : chaque appui donne une trame d'avance à la logique des menus de PCSX2. À mesurer : la trame où le jeu voit l'appui de chaque côté (tampon 0x4733A0, padreads) autour de 1198.
- Appuis de A433 (results/sc3_pal/replay_partie5/pad.txt) : durées tenues, portage contre PCSX2 (en trames de chaque côté) : 6/6, 12/14, 13/15, 9/9, 7/8, 6/6, 6/6, 8/8, 5/5, 7/8, 6/8. PCSX2 tient certains appuis 1 ou 2 trames de plus (vsyncs) : à voir si ce sont des vsyncs sans trame de logique (logique du jeu plus lente que les vsyncs, l'appui doit alors durer autant de trames de logique) ou un relâchement en retard du banc (--press-until-taken, lâcher à la vsync). Mesure à faire : pour chaque appui, le compteur de logique du jeu (padreads.txt : 4e colonne) au moment de l'appui et du relâchement des deux côtés.
- Mesure (padreads de A433, compteur de logique du jeu) : PCSX2 tient bien certains appuis plus longtemps en trames de logique (14 contre 12, 15 contre 13, 8 contre 7, 8 contre 6) : un défaut du banc. Le relâchement était placé comme les autres moments, à partir du déplacement du curseur ou de la porte d'attente (gate_ref), donc plus tard quand PCSX2 avait pris l'appui en retard. Corrigé (replay.py) : un moment qui ne fait que relâcher tombe à la trame PCSX2 de l'appui + la durée tenue dans le portage. Vérification : A434.
- A434 (relâchement corrigé) : durées en trames de logique 6, 12, 13, 9, 8, 6, 6, 8, 5, 8, 6 (portage 6, 12, 13, 9, 7, 6, 6, 8, 5, 7, 6) : 9 sur 11 justes, deux encore d'une trame trop longues. L'avance des menus reste la même (+2 à 1072, puis +1 à chaque appui jusqu'à +10 à 1331) : elle ne vient pas de la durée des appuis. Hypothèse : le banc fait jouer une trame de plus à PCSX2 à chaque appui (moment d'appui : pause, check_cursor, wait_settled, gate_ref) ; à vérifier dans replay.py en comptant les advance() entre deux moments d'appui contre l'écart de trames du portage.
- A435 (chaque moment de manette, trame du portage et de PCSX2) : de l'appui au relâchement, les écarts sont égaux (correction du relâchement) ; du relâchement à l'appui suivant, PCSX2 joue presque toujours une trame de plus (+1 à 1198, 1211, 1222, 1239, 1290, 1318, 1331 ; +3 à 1125, +4 à 950, +19 à 1477) : l'avance des menus vient de là. À trouver dans replay.py : comment la cible d'un appui est placée (target : gate_ref, draw_ref, anchor_at + delta, ou l'alignement sur la logique `lined`/clock_offset) et pourquoi elle tombe une trame plus loin après chaque relâchement. Remontées en file en attendant : A436 (0x4F3840@850), A437 (0x46F23C@950).
- Cause trouvée (A435) : les appuis « qui attendent PCSX2 » (portes) attendent aussi son image (wait_ready) ; l'image de PCSX2 vient une trame après sa logique (1 à 1125 et 1198, mesuré là où les compteurs du jeu s'accordent), et chaque porte reprenait cette trame (gate_ref = l'image) : +1 trame de logique à chaque appui. Corrigé (replay.py) : le retard d'image est mesuré une fois par écran (`picture_lag`), les portes suivantes de l'écran appuient à la trame de la logique quand l'image n'est en retard que de ce retard-là. Vérification : A438.
- A438 : la première version (attendre l'image puis appuyer à la trame de la logique) jouait PCSX2 au-delà de l'appui, trop tard pour appuyer là : le banc rechargeait un point de reprise (PCSX2 −139 trames à 1211), écarts en cascade. Corrigé : une fois le retard d'image d'un écran mesuré, les portes suivantes ne l'attendent plus. Vérification : A439.
- A439 : plus de retour en arrière ; écarts relâchement→appui égaux au portage (0) de 1211 à 1337, sauf +1 à 1222. Restent les appuis après une longue attente (+4 à 950, +3 à 1125, +19 à 1477) : ils suivent les compteurs du jeu, et ceux du menu (curseurs 0x47689c, 0x5760e0) s'écartent déjà d'une trame dès 902 (écran 0x6) — écart de la logique du jeu, plus du banc. Remontées lancées : A440 (0x47689c@902), A441 (0x5760e0@902).
- A440/A441 : les deux curseurs (0x47689c, 0x5760e0) s'écartent à la trame 901 : même calcul (0x150610), écrit une trame plus tard par le portage — calcul déphasé, pas une valeur fausse. La logique du menu de PCSX2 a déjà +2 trames à 872 depuis le début de l'écran 0x6 (847), donc juste après le chargement de 846. Hypothèse : la fin du chargement (lectures CD après 846) ne tombe pas à la même trame ; mesure des lectures des deux côtés : A442 (jusqu'à 905, --events), A443 (jusqu'à 1480).
- A442/A444 (lectures des deux côtés, écran 0x6) : les lectures du chargement (893969 : 512 secteurs, 894481 : 134, 600245) ont la même durée des deux côtés (6,80 trames contre 6,79 pour 894481) et finissent toutes deux juste avant une vsync ; le traitement qui suit (un pic de ~115 tours de la boucle des tâches, sema 3, 0x3f55xx) tombe à la trame suivante des deux côtés. Ensuite le jeu attend avant la lecture suivante : 3 trames au repos dans le portage (898-900), 4 dans PCSX2 (1244-1247), avec exactement le même travail par trame (18 tours). C'est là que PCSX2 prend une trame (le reste vient de la lecture précédente). Hypothèse : cette attente se compte en temps (minuteur ou budget par trame) et non en trames. À trouver : ce que la boucle au repos attend. A446 : même mesure refaite côté PCSX2, pour voir si les 4 trames reviennent à l'identique.
- A443/A445/A446 : PCSX2 refait à l'identique (A446 : mêmes comptes d'appels par trame). Le chargement de l'écran 0x6 se termine, des deux côtés, au même écart de l'appui de 846 (197 trames, à ±1 près pendant les lectures : l'attente de 4 trames contre 3 compense une lecture lancée une trame plus tôt). La logique du jeu est donc alignée jusqu'à l'attente de START. L'écart de +4 à 950 vient du banc : la porte (compteurs du jeu, puis compte de l'écran, puis image) partait d'un début d'écran détecté 2 trames plus tard dans PCSX2. Corrigé (replay.py, points de reprise v17) : un appui sur le même écran que le dernier moment de manette est espacé de lui par l'écart du portage (950 → 1147) ; les portes ne servent plus qu'après un changement d'écran. Vérification : A449. Pour savoir ce que fait le jeu pendant l'attente (demande de lecture en 0x563da8, active en +4, lsn en +8, fonction 0x404f50) : A447/A448.
- A449 : appuis espacés : 950 à +0 (1147), et de 1198 à 1331 tous à +0. Mais à 1125, PCSX2 était déjà à 1324 pour 1322 : les autres moments de l'écran (vérifications, captures), encore placés au compte de l'écran, l'avaient fait avancer trop loin ; le banc a rechargé un point de reprise et perdu sa place (+55). Corrigé : tous les moments d'un écran sont espacés du dernier moment de manette (points de reprise v18). A447 : la demande de lecture de 600245 (0x563db0) est posée par 0x404a04 des deux côtés, à une trame d'écart à l'intérieur du chargement (compensé ensuite, voir plus haut). Vérification : A450 (jusqu'à 1480), puis A451 (jusqu'à 2700).
- A450 (jusqu'à 1480) : **tous les moments de manette à +0** sauf deux : 846 (+132, PCSX2 met 132 trames de plus à atteindre l'écran 0x1e, attendu par la porte) et 1477 (+15). À 1477, l'appui espacé (1674) a été avancé de 15 trames par le contrôle des compteurs du jeu (horloge du jeu de PCSX2 en retard de 15) : sur l'écran 0xb, un chargement entre 1337 et 1477 dure 15 trames de plus dans PCSX2 (A0 : +15). Écart du jeu, plus du banc. A451 (jusqu'à 2700) : pas d'erreur ; CHECK à 2074 (le match de PCSX2 avance sans le changement de phase du portage : les deux se sont écartés avant). Mesures des lectures avec les appuis désormais bien placés : A452 (jusqu'à 1500), A453 (jusqu'à 2080).
- A452 : correction de la ligne précédente : le chargement de l'écran 0xb n'est PAS plus long. Toutes ses lectures (81390, 596754, 598867, 594102, 894884, 894905) partent à la même trame des deux côtés (écart 197, ±1 selon le comptage de la vsync). Les +15 à 1477 viennent du banc : avant la première direction d'un menu, il laisse PCSX2 tourner jusqu'à ce que le menu reste immobile 15 trames (SETTLED_FRAMES), même s'il l'était déjà. Corrigé : un appui espacé n'attend plus (points de reprise v19). Vérification : A454 (jusqu'à 2100), A455 (jusqu'à 2700).
- A454 (jusqu'à 2100, v19) : **les menus tiennent** : les 32 moments de manette jusqu'à 1537 tombent à la même trame que le portage (écart constant 197), sauf l'appui de 846 (+132), où la porte attend que PCSX2 atteigne l'écran 0x1e (à étudier). Premier écart du match : 1891 (21 mots, dont 0x4d77e0 PCSX2 00060006 / portage 000c000c, 0x4ba354, 0x4d98d0 flottants). Remontées : A456 (0x4d77e0@1891), A457 (0x4ba354@1891). Feu vert donné à Harry pour l'enregistrement de partie6.
- Les +132 à 846 (écran 0x1d → 0x1e) : le jeu de PCSX2 a bien vu CROSS (padreads : 851-856), mais quand son compteur de logique valait 835, contre ~782 dans le portage au même appui : 53 trames trop tard. L'appui est raté et l'écran part tout seul 129 trames plus tard (même pic d'appels, 205 à 978 contre 786). Les compteurs du jeu disaient 796 (le bon moment) ; le banc les a refusés parce qu'ils s'écartaient du compte de l'écran (847, début d'écran détecté tard dans PCSX2). Essai : option `--trust-counters` (les compteurs pris quand les deux s'écartent) : A458. A456/A457 : 0x4d77e0 et 0x4ba354 déjà différents à 1862 ; la remontée automatique continue (chaîne 0-cause-* à 1640).
- A458 : les compteurs ont bien été pris, mais trop tard : le banc avait déjà fait tourner PCSX2 jusqu'au compte de l'écran (839, 43 trames après le bon moment). Corrigé : avec `--trust-counters`, les compteurs sont lus là où PCSX2 se trouve, avant de le faire avancer. Vérification : A459.
- A459 : avec les compteurs lus avant d'avancer, l'appui de 784 part à PCSX2 834 (les compteurs disaient 796, puis la porte a attendu l'image 38 trames) : toujours raté (+139 à 846). Constat : sur l'écran 0x1d, PCSX2 a ignoré CROSS à +96 comme à +111 trames du début de l'écran, alors que le portage le prend à +109 ; l'écran part tout seul plus tard. Le compteur global du jeu (0x473e08) ne sert pas de référence ici : l'écran 0x1d commence 51 trames plus tard dans PCSX2 par rapport à lui. Hypothèse : PCSX2 n'est pas dans le même état sur cet écran (carte mémoire plus lente : les appels sceMc du portage sont répondus nativement, sans délai). Images de PCSX2 sur cet écran : A460 (sans), A461 (avec --trust-counters).
- A460/A461 (images) : l'écran 0x1d est celui des logos Sofdec/ADX en fondu. Au moment de l'appui du portage (783), le fondu du portage est au niveau de celui de PCSX2 à sa trame 823 (port 760) : par le compte de l'écran, PCSX2 est déjà ~23 trames plus loin dans le fondu ; par les compteurs du jeu, c'est le bon moment (796). L'appui fait à la fin du fondu (849) est ignoré. Les compteurs avaient donc raison ; dans A459 c'est l'attente de l'image (38 trames) qui a repoussé l'appui. Corrigé : avec `--trust-counters`, l'image n'est plus attendue après les compteurs. Vérification : A462 (jusqu'à 1500), A463 (jusqu'à 2100).
- A462 : appui de 784 fait à 796 (par les compteurs, sans attente d'image) : ignoré lui aussi (846 : +175). PCSX2 ignore donc CROSS sur l'écran 0x1d à +58, +96 et +111 trames de son début ; l'écran se termine tout seul, 126 trames plus tard que dans le portage, où l'appui le termine en 2 trames. Ensuite l'écran 0x1e (film THX) dure 54 trames dans le portage contre 60 dans PCSX2 : les +132. `--trust-counters` n'aide pas : il reste une option, pas un réglage par défaut. Piste (non vérifiée) : le portage remplace le lecteur Sofdec du jeu (sc3_movies.cpp, au niveau de mwPly : Create, Start, GetStat…) et ne lance pas le film THX (réglage thx_film, désactivé par défaut) ; ce qui se passe sur ces deux écrans d'ouverture (appuis acceptés ou non, durée, allocations du tas comme 0x4d77e0 : PCSX2 00230023, portage 000c000c avant 1640) peut en dépendre. **À décider avec Harry** : pour le banc, faire tourner le lecteur Sofdec du jeu (gros changement du portage) ou garder ces écrans hors comparaison. La remontée de 0x4d77e0 : écrit par 0x1d4a18 (appelée de 0x1de3d8) à 1640, avec déjà 00230023 côté PCSX2 avant. Pendant ce temps : partie4 (A464) et partie3 (A465) jusqu'à 1500, pour voir où elles en sont avec les appuis espacés.
- A464/A465 : partie4 et partie3 n'existent plus dans games/sc3_pal/records (seule partie5 reste, partie6 à enregistrer) : rien à rejouer. Origine de 0x4d77e0 : A466 (--cause-when @1600), A467 (@900).
- A466/A467 : 0x4d77e0 est égal des deux côtés à 900 (0) et à 1600 (00230023) : l'écart naît entre 1600 et 1640 (la chaîne de remontée : écrit par 0x1d4a18, appelée de 0x1de3d8, le portage y met 000c000c). Les écrans d'ouverture n'y sont pour rien ici. Suite : A468 (--cause-when @1639), A469 (--cause @1641).
- A468/A469 : 0x4d77e0 vaut 00230023 des deux côtés à 1600, mais à 1639 le portage a déjà 000c000c (PCSX2 garde 00230023). 0x1d4a18 recopie son argument (a1) dans deux demi-mots (+0x2122/+0x2124 de l'objet 0x4d56bc) : le portage lui passe 12, PCSX2 35 ; la décision est chez l'appelant (0x1de3d8). Fenêtre 1600-1639 : A470 (--cause @1639, fenêtre 45), A471 (--cause-when @1620).
- A470/A471 et chaîne : 0x4d77e0 est un demi-mot de l'objet du combattant 1 (0x4d56c0 + 0x2120, écrit par `sh` en 0x1de240 ; 0x1d4a18 écrit +0x2122/+0x2124) : le numéro du mouvement en cours. Égal à 1620 (00230023), puis le portage passe à 12 avant 1639, sans aucun appui entre 1537 et 1640 : c'est un choix du jeu lui-même (pose d'intro ou IA), donc tiré du générateur aléatoire. Or l'état aléatoire (0x4b5c40…) est déjà différent aux appuis de 1477 et 1491 (32 mots). Hypothèse : le générateur avance à chaque trame sur les écrans d'ouverture, et les +132 trames de PCSX2 sur 0x1d/0x1e le décalent. Vérification : quand 0x4b5c40 se met à différer : A472 (@860, juste après l'ouverture), A473 (@1100).
- A472/A473 : hypothèse précédente fausse pour ce mot : 0x4b5c40 (état aléatoire) vaut 0003adb9 des deux côtés à 860 et à 1100 (posé une fois, trame 4, par 0x1530b8 ; dans PCSX2 il vient du don unique de l'appui de 784). Le générateur n'avance donc pas sur les écrans d'ouverture. Il change entre 1100 et 1477 : A474 (@1300), A475 (@1450).
- A474/A475 : 0x4b5c40 égal à 1300 ; à partir de ~1397 (écran 0xb, pendant ses chargements), le jeu tire un nombre aléatoire à chaque trame (0x153c70, appelé de 0x1ebb2c) : 53 tirages dans le portage jusqu'à 1450, la même suite de valeurs dans PCSX2 mais chaque tirage une trame plus tard. Même calcul, déphasé d'une trame : les mots aléatoires différents aux appuis de 1477/1491 viennent de là (et sans doute le mouvement du combattant à 1639). À trouver : pourquoi la tâche qui tire (0x1ebb2c) démarre une trame plus tard dans PCSX2. A476 (@1400), A477 (@1420, avec --events pour les lectures et appels par trame).
- A476/A477 : 0x4b5c40 encore 0003adb9 des deux côtés à 1400 et 1420. Correction de la ligne précédente : les tirages commencent après 1420 (53 changements entre ~1446 et 1449 dans le portage, plusieurs par trame), et à 1450 la valeur est la même des deux côtés. L'écart vu à 1477 naît donc entre 1450 et 1477 : A478 (@1465), A479 (@1476).
- A478/A479 : 0x4b5c40 égal des deux côtés à 1465 et 1476 (221 tirages du portage depuis 1446, même suite dans PCSX2). Les « mots aléatoires différents » affichés à l'appui de 1477 comparent l'état du portage en fin de trame à celui de PCSX2 avant la trame : ce ne sont pas des écarts. L'état aléatoire est donc aligné jusqu'à 1476. Le mouvement du combattant à 1639 reste à expliquer : A480 (aléatoire @1600), A481 (@1638).
- A480/A481 : état aléatoire encore égal à 1600 (564d9906, 637 tirages du portage depuis 1446) ; à 1638 il diffère : PCSX2 a la valeur du portage une trame plus tard (le portage a fait une trame de tirages de plus entre 1600 et 1638). C'est la cause probable du mouvement 12/35 du combattant à 1639. Bissection : A482 (@1620), A483 (@1630).
- A482/A483 : état aléatoire égal à 1620 et 1630 (même décalage d'une trame de stockage qu'avant, ~6 tirages par trame) ; la trame de tirages en plus du portage tombe entre 1631 et 1638. A484 (@1634), A485 (portage seul jusqu'à 1645, lectures et appels par trame), A486 (PCSX2 jusqu'à 1645, --events).
- A484-A486 : état aléatoire égal à 1634. Lectures et appels par trame (portage A485, PCSX2 A486) : après la lecture 1040687 (port 1573, PCSX2 1572), le jeu attend au repos avant la lecture suivante : 26 trames dans le portage, 30 dans PCSX2 (1038339 : port 1618, PCSX2 1621) ; même schéma ensuite (lecture 830549 dans le portage à 1638, PCSX2 lit 792150 à 1642 : un autre fichier, donc un autre choix du jeu, et une trame de tirages en plus dans le portage). Pendant ces trames de repos, PCSX2 fait en plus, toutes les 2 trames, sceMcGetInfo/sceMcSync (sema 0xa/0xb, fin par _request_end) : la carte mémoire est interrogée en continu. Ses réponses prennent 0,14 M ou 1,4-1,8 M cycles EE. Dans le portage, libmc est répondue nativement et finit dans l'appel. Hypothèse : le temps de la carte mémoire règle ces attentes (et sans doute l'écran 0x1d, où le jeu vérifie la carte au démarrage). Sonde : `PS2X_MC_CYCLES=N` (moteur bench, une opération finit N cycles après l'appel, sceMcSync(1) répond « en cours » jusque-là). A487 (build), A488 (portage seul jusqu'à 1645 avec N=1 500 000, une sonde, pas une valeur adoptée) : l'attente passe-t-elle de 26 à 30 ?
- A487/A488 : la sonde carte mémoire (PS2X_MC_CYCLES=1 500 000) ne change rien : mêmes lectures aux mêmes trames, mêmes appels par trame. Hypothèse écartée (pour ces attentes). Mesures précises : la lecture 1040687 (270 secteurs) dure pareil (portage 1573 + 16,87 → 1589,9 ; PCSX2 1572 → 1589) ; le traitement qui suit tombe à 1591 dans le portage, 1590 dans PCSX2 ; puis 26 trames de repos contre 30, et la lecture suivante (1038339) à 1618 contre 1621. Pendant le repos, les seuls appels en plus de PCSX2 sont ceux de la carte mémoire ; ni son, ni lecture. Suite : qui pose la demande de lecture 1038339, et quand, de chaque côté : A489 (--cause-when 0x563db0@1619), A490 (--cause, fenêtre 30).
- A489/A490 : la demande de lecture (0x563db0) est posée par la fonction en 0x404990-0x404a30 (file des demandes CD) : elle appelle d'abord sceCdSync(1) et repart sans rien poser si le lecteur est occupé ; l'appelant réessaie alors à la trame suivante. Les poses du portage sont décalées dès 855 (+1 trame réelle, puis +4 à 1618). La remontée automatique suit l'état de la demande (0x563daa, déjà différent à 855) et son écrivain 0x404a04 (chaîne 0-cause-auto-563daa-855, 0-cause-writer-404a04-951). Hypothèse à mesurer : le lecteur reste « occupé » plus longtemps dans PCSX2 après une lecture (la réponse de sceCdSync(1)), ou la demande arrive plus tard.
