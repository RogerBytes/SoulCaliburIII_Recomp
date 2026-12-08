# À faire

Les prochaines missions, dans l'ordre. Une ligne cochée quand c'est fait (et noté au journal, 13).

## Missions suivantes (notées le 07/12/2026)

1. [ ] **Les trois détecteurs, avec `Detection.bat`** (écrits le 07/12, à tester) : **le journal `[sc3:missing]`** (le build du 07/12 à 13 h venait de `797f2d1`, avant ce journal : à refaire) : jouer normalement (sans F12), puis lire les lignes `[sc3:missing]`
   d'`erreur.txt` : les effets que le jeu demande et que le portage ne trouve pas (voir 09 - Outils de capture).
2. [ ] **Textures 2D sans version HD** (`[sc3:nohd] 2d`, écrit, à tester) : le même principe, en continu et sans F12 : noter chaque texture 2D affichée
   qui n'a pas de remplacement dans le pack HD (pas upscalée), une fois par texture et par écran, pour compléter le pack.
3. [ ] **Textures 3D sans version HD** (`[sc3:nohd] 3d`, écrit, à tester) : la même chose pour les textures 3D (décors, personnages, effets) affichées
   sans remplacement dans le pack HD.

## Triche (pour plus tard)

- [x] Faire de la triche de `Triche.bat` (gauche invincible, droite en un coup) une vraie option : case « Cheats » dans un onglet Cheats du menu F2, éteinte à chaque lancement (07/12).
- [x] La rendre détectable : `cheats_used = yes` dans sc3.ini dès qu'elle a agi (pour de bon), affiché dans F2 ; sans effet quand la manette du joueur 2 joue (versus) (07/12).
- [ ] Onglet Cheats : une option « Tout déverrouiller » (personnages, armes, costumes, arènes, modes, bonus) ; trouver où le jeu garde ces déverrouillages ; marque aussi `cheats_used`.
- [ ] La branche `feature/cheats` d'Arzaroth (le projet principal, d01f00e) fait déjà « pas d'IA », vie infinie et KO en un coup par les combattants (`addr::Fighters` + i × taille, vie à +0x37E4, pleine à +0x37E0) : nos adresses (0x4BB724, 0x4D8EA4) sont les mêmes. Aligner notre triche sur la leur avant toute PR.
- [ ] Le netplay, quand il existera, devra couper la triche d'office et lire `options::cheatsUsed()` pour refuser la partie.
- [ ] Versus local plus solide : repérer le mode Versus dans la mémoire du jeu (aujourd'hui : la triche s'arrête quand la manette 2 appuie sur un bouton). Règle : triche seulement en mode 1 joueur, jamais en versus local ni en netplay.

## Relevé pendant la collecte (07/12)

- [x] Plantage d'Astaroth costume 8 (R-AE alpha, aussi celui « après 1 h ») : 0x1B4460 écrit à 0xFFFD3EC4. Contournement R-AE seulement (07/12) : l'appel sauté, noté `[sc3:rae]` ; vérifié : plus de plantage, mais sa bouche ne bouge plus (elle bouge avec ses autres costumes) : mémoire relevée (ram_bad.bin) : derrière les 4 cases de mouvement du combattant (0x4B7F40 + 0x620, 0xB0 chacune), des données de modèle 3D (les mêmes qu'en 0xDD9970) : le modèle du costume 8 déborde sur les données du combattant. Réponse de Zephix : connu, c'est un reste (le Golem d'Urban Reign) qui ne devrait pas exister. Garde-fou gardé ; le retirer quand le costume aura disparu de R-AE.
- [x] Chroniques (16:9 Moderne) : le sélecteur et les points du chemin à côté de leur cible : laissés où le jeu les met (07/12, à vérifier en jeu).
- [x] Chroniques : les effets de réparation des bâtiments pas toujours sur leur bâtiment (corrigé le 07/12, à vérifier). Mini-carte : identique aux trois zooms, rien à corriger (07/12).
- [ ] Bras d'un personnage en partie vide en combat : sans doute les morceaux 3D notés `[sc3:missing] 3d` (textures 64×8 introuvables, modèle 0x1818800, routine 0x2b0).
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
- [ ] Boîte noire F12 (`[sc3:sursaut]`) : les déplacements des 3 dernières secondes, avec les allers-retours signalés.
