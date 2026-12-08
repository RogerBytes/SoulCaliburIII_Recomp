# 13 · Journal

Le suivi des changements du fork. Une ligne par changement important, la plus récente en haut, avec son commit. Le
détail complet reste dans `git log` (branche `rae-support`).

## Décembre 2026

| Date | Commit | Changement |
|---|---|---|
| 07/12 | `7f83923`, `275ccfd`, (ce commit) | Médaillons de manches gagnées et leurs compteurs en paire symétrique sur une ligne : joueur 1 médaillon au bord gauche puis compteur, joueur 2 compteur puis médaillon au bord droit ; 40 lignes plus haut en combat ; sur la page « interface (bas) », eux et leur barre à la même hauteur qu'en combat (la page les dessine 12 lignes plus bas) ; chiffres centrés sur le médaillon par leur encre (2,5 lignes plus bas) ; le réglage interface (bas) déplace les quatre |
| 07/12 | (ce commit) | Page « interface (bas) » : la barre suit le réglage X sans se casser (avant, déplacée, elle perdait ses coins d'un côté et sa moitié droite ou gauche était resserrée à part) ; placée comme à 0 puis déplacée comme ses médaillons ; coins de ses bouts pris jusqu'à 12 du bord (le coin intérieur droit, un poil à moins de 632, était resserré : bordure qui plongeait à droite) |
| 07/12 | `6b73847` | Position de l'écran : valeurs tenues à 0 (0x46E8C8/CC, 0x46E9D8/DC, en demi-lignes) ; sa ligne d'aide remplacée dans la langue du jeu (« Désactivé sur PC (TV à tube). », bloc 3 de la table 0x4B7DC0, ligne 62) ; relevé mémoire F12 retiré |
| 07/12 | `bce5af8` | Page « interface (bas) » : son panneau (1,3 M) plus pris pour une bande d'aide quand le réglage le remonte (X 2 / Y -2 : panneau et compteurs déformés) ; relevé de la mémoire (F12 sur les pages d'options : ram_<n>.bin) pour trouver la position de l'écran |
| 07/12 | `d8fff9b`, `7e0a10b` | Réglage « interface (bas) » : le compte du médaillon trouvé contre le médaillon, où que le réglage les mette (déplacé, il restait derrière) |
| 07/12 | `a6ea0fd` | Démarrage moderne : roue de chargement gardée jusqu'à la première image de la vidéo d'intro ; la vidéo d'intro lue à partir de 1,5 s la première fois (son noir du début), image et son, fichier non modifié |
| 07/12 | `5ab4265` | Démarrage moderne : du logo Namco à la vidéo d'intro, tout passé tout seul sous le noir (logo Namco caché, roue pendant ses chargements ; Sofdec/ADX, vidéo de l'éditeur, attente, « Produced by NAMCO ») ; la vidéo d'intro dès les chargements finis |
| 07/12 | `751401c` | Démarrage moderne : l'écran « Produced by NAMCO » (scène 0x31) passé tout seul (remplacé au commit suivant) |
| 07/12 | `4c54842`, `d1fa61f` | Films : plus de détection des bandes noires pendant la lecture ; cadrage fixe par film en 16:9, mesuré une fois (00 : bande en bas, 01 et 04 : 3 lignes, 02 : cadre noir de 15 lignes) ; en 4:3, l'image entière avec ses bandes |
| 07/12 | `52f5234` | Films : bandes noires prises une fois les lignes éclairées stables 3 s, la vue y va en une seconde (vers 8 s, un film qui s'éclaire depuis le noir était recadré sur sa partie éclairée puis montré entier : zoom puis dézoom) |
| 07/12 | `b16dc31` | Films : essai (mauvaise piste, retiré au commit suivant) : film non placé gardé plein écran |
| 07/12 | `f9fe03d` | Moderne : menu des modes, bandes et surbrillance 1,9 ligne plus bas (textes centrés sur le bleu ; textes non touchés) |
| 07/12 | `5d12bd3` | Moderne : menu des modes, bandes coupées avant leur dernière ligne (plus opaque : trait foncé sous la surbrillance), surbrillance coupée sur la même ligne, sa lumière pleine jusqu'au bord ; sans retouche d'image (pack ou non) |
| 07/12 | `bdc7c86` | Moderne : surbrillance, son bord 0,25 rang au-dessus de celui de la bande (0,4 : un rien trop haut) |
| 07/12 | `7b5cfd0` | Moderne : surbrillance, son bord 0,4 rang au-dessus de celui de la bande (trait clair sous le bleu) ; boîte de description à 0,22 M (plus de marge sous les livres) |
| 07/12 | `87bb27b` | Moderne : surbrillance du menu des modes posée sur les coins de sa bande, ses lignes lues dans celles de la bande (bord de la lumière sur le bord du bleu, lus dans les images : avec ou sans pack) ; valeurs à l'œil retirées |
| 07/12 | `e0ef006` | Moderne : surbrillance réglée bande par bande (Solo 28,8, Combat VS 28,35, Magasin 28,7, Options 28,2 lignes sur 43) ; boîte de description entière derrière le livre ; titre de « Régler affichage » plus pris pour le HUD en sortant de l'aperçu |
| 07/12 | `e565681` | Moderne : menu des modes, surbrillance à une part fixe de la bande (28,5 / 43) ; boîte de description entière derrière le livre, ses bords de cristal devant |
| 07/12 | `401f511` | Moderne : HUD du haut, le réglage « interface (haut) » du jeu appliqué à notre HUD (il le cassait) ; surbrillance au quart de rang ; boîte de description derrière les livres |
| 07/12 | `6be084d` | Moderne : menu des modes, surbrillance et bandes échantillonnées en retrait sur les côtés (traits verticaux), surbrillance un demi-rang plus courte ; relevé F12 des maillages avec leur profondeur |
| 07/12 | `956abea` | Moderne : QUITTER des pages d'options à sa place (la boîte de description invisible le prenait) ; cadres des boîtes devant leur fond (luminosité, position de l'écran) ; aperçu du HUD de la position de l'écran placé comme en combat, son panneau plus découpé ; bande du magasin noire ; niveaux et noms du début de combat de la Chronique au-dessus de la bande ; surbrillance du menu des modes sans trait ; livre zoomé devant la boîte de description |
| 07/12 | `b9084a9` | Moderne : écran des données de la Chronique, barre d'aide transparente (le mur s'arrêtait au-dessus) ; résultat de combat, cadre du titre repassé devant son fond bleu ; démo d'un coup, lettres grandies une à une (le texte mordait sur les boutons) |
| 07/12 | `e22edbb` | Moderne : galerie, rebord doré du mur retiré et barre au pied de l'écran ; Chronique, textes et boutons de la barre repassés devant elle ; démo d'un coup (liste des coups), ligne d'aide avec la bande de référence et les règles habituelles |
| 07/12 | `3f7327e` | Moderne : galerie, barre laissée au pied du jeu (le rebord du mur passait dessus) ; Chronique, barre d'aide dessinée en dernier (le décor 3D ne passait plus dessous, elle semblait opaque) ; liste des coups, ligne sélectionnée (titre et badge SP/H) plus prise pour une ligne de saisies |
| 07/12 | `adb41c2` | Chronique : les points du chemin qui passaient sur la place de la mini-carte n'étaient plus déplacés avec elle (le chemin se coupait) ; RALENTI reconnu par sa place, toutes langues |
| 07/12 | `250c705` | Régressions corrigées : liste des coups (mots du bas, badges H/SP/B), PV du résultat, bordure basse des fenêtres de la Chronique ; galerie : barre double centrée ; APPUYEZ du résultat de la Chronique avec sa bande |
| 07/12 | `9f8820b` | RALENTI : l'encre des lettres enfin trouvée (lignes de la police comptées sur 1024) |
| 07/12 | `6a6af26` | RALENTI : écarts entre lettres ramenés à l'écart habituel (le I restait décollé) ; détail des lettres dans le relevé F12 |
| 07/12 | `7fbe983` | Victoire (Moderne) : APPUYEZ avec la bande et la taille de la référence ; RALENTI : espacement selon l'encre enfin actif (Q des sprites) |
| 07/12 | `387c20e` | Documentation du fork créée (`docs/fork/`), à partir des notes de `SC3 RAE 03/outils` |
| 07/12 | `bccd467` | Ralenti (Moderne) : APPUYEZ à la hauteur de ligne de la référence ; RALENTI espacé selon l'encre, remonté dans le coin |
| 07/12 | `5d7054e` | Ralenti (Moderne) : APPUYEZ sans saut à sa réapparition, RALENTI en haut à droite |
| 07/12 | `bf28533` | Ralenti (Moderne) : bande noire du haut retirée |
| 07/12 | `f15c376` | Ralenti (Moderne) : bande du bas à 24 lignes avec ou sans texte, transparence de la référence |
| 07/12 | `2436a77` | Barres d'aide (Moderne) : barre simple 24 lignes partout ; Retour aligné sur ses boutons en 2e ligne |
| 07/12 | `2693c5f` → `27f7445` | Barres d'aide (Moderne) : plus de saut ni de débordement en passant d'une à deux lignes (menus pause compris) |
| 07/12 | `22447ac`, `728a1f9` | Barres d'aide (Moderne) : règle globale simple/double (hauteur, noir `0x55`, boutons sur leur ligne, bloc centré) |
| 07/12 | `4747760` | Barres d'aide (Moderne) : textes, boutons et croix centrés en hauteur (référence : Choix du mode) |
| 07/12 | `5f00c5f`, `82f7442` | Croix : enfin reconnue (lignes comptées sur l'image de la police) ; carrée à l'écran en Moderne |
| 07/12 | `3627c22` | Boutons HD 1:1 depuis les vecteurs de Kenney (modèles gardés), compensations retirées |
| 07/12 | `dd4d44a`, `f336ba4` | Interface Standard / Moderne (F2) ; relevé F12 avec les lignes « shown » |
| 06/12 | `174d9f3`, `190bc95` | Options : film du logo, films HD (onglet Vidéo, correctif du moteur) ; `SC3_ASPECT` retiré |
| 06/12 | `ab148b0` | Textures des persos créés : plus lues comme une échelle de film |
| 06/12 | `409d5d2` → `a37b2b4` | 16:9 : Chronique (cadre, panneau, cartes 4:3, sélecteur, points de route) et création de personnage |
| 06/12 | `1c69a33`, `35fa00c`, `c206aca` | Films HD (`movie_pack`), aperçus du menu, FFmpeg H.264 du kit, extraction des films |
| 06/12 | `62ec4a1` → `58703b7` | Outils de coût (`[sc3:cost]`, `[sc3:cost3d]`, `[sc3:costloop]`) |
| 06/12 | `22e5109`, `4d162c6` | Horloge calée sur l'heure prévue (59,9 images par seconde en combat) |
| 07/12 | (ce commit) | Médaillons : position par défaut centrée sur le bandeau d'aide à deux lignes (milieu à 20 lignes du bas), en combat comme sur la page « interface (bas) » (au lieu de 40 lignes plus haut) |
| 07/12 | (ce commit) | Médaillons et chiffres dessinés par-dessus le bandeau d'aide (drawLate) ; écart au bord de l'écran égal à l'écart au bas (vu pareil, mesuré dans la largeur du médaillon) |
| 07/12 | (ce commit) | Médaillons : calés sur le bandeau d'aide à une ligne (milieu à 12 du bas), réduits à 18 lignes de haut avec leurs chiffres ; même écart au bord et au bas |
| 07/12 | (ce commit) | Position de l'écran : les valeurs que la page affiche et applique sont des flottants à 0x50D730 (trois paires, lues par 0x36F048), pas seulement 0x46E8C8 : bloquées à 0 aussi ; message d'aide écrit aux lignes 62 et 179 |
| 07/12 | (ce commit) | Page « Régler la position de l'écran » : sa dernière ligne (TOUCHE START: PAR DÉFAUT) remplacée par le message d'aide (« Désactivé sur PC (TV à tube). ») : textes demandés par id à 0x18CD48, remplacés à l'appel de 0x36F118 quand le titre de la page est celui de la position (0x3000017) ; PAL seulement |
| 07/12 | (ce commit) | Position de l'écran : la page est aussi écrite à son ouverture (0x36E6EC, ligne START demandée de 0x36E754) : message d'aide là aussi |
| 07/12 | (ce commit) | Position de l'écran : l'override de 0x18CD48 enregistré par son adresse en clair (R-AE seulement) : sous un nom de constante, la liste des overrides refusait la build (`1222afd`, `53edec9` ne compilaient pas) |
| 07/12 | (ce commit) | Position de l'écran : seule sa paire de flottants (0x50D730) est bloquée ; les deux suivantes sont celles des interfaces (haut, bas), bloquées par erreur depuis `f54de89` |
| 07/12 | `18b5bca`, (ce commit) | Écran titre : PRESS START caché tant que l'écran s'éclaircit (le fondu du display, +0xE0) et une demi-seconde après ; la version liée au film (`bd44efc`) retirée (elle cassait le retour à l'écran titre) |
| 07/12 | (ce commit) | PRESS START : caché en le réduisant à un point (rendu transparent, il restait visible) |
| 07/12 | (ce commit) | PRESS START : la vraie cause, l'intro passée reste affichée quelques images après le début de l'écran titre, et les mots du jeu (règle des sous-titres) passaient par-dessus le film ; plus sur l'écran titre |
| 07/12 | (ce commit) | Bande d'APPUYEZ (pose de victoire) : plus tenue 1,5 s une fois START pressé (les barres du combat revenues, ou un autre écran) : elle restait vide sur l'arène |
| 07/12 | (ce commit) | Bande d'APPUYEZ : coupée aussi pendant le fondu de l'écran (elle restait par-dessus) |
| 07/12 | (ce commit) | Bande d'APPUYEZ : coupée à l'instant où START est pressé (joueur 1 ou 2, lu à la fin de chaque image) ; la coupure au fondu (`d590cc4`) retirée |
| 07/12 | (ce commit) | Bande d'APPUYEZ : après START, ignorée seulement tant que ses mots sont encore dessinés (pas 2 s) : un second APPUYEZ juste après a sa bande |
| 07/12 | (ce commit) | Boutons (page des boutons, Moderne) : affichés à 0,92 de leur taille, autour de leur centre (textures inchangées) |
| 07/12 | (ce commit) | Sélection des personnages : le panneau de handicap entier (cadre, barre, 100 %) collé au bord de l'écran du côté de son joueur |
| 07/12 | (ce commit) | Panneau de handicap : les deux moitiés du ∞ rapprochées (0,45 chacune) : plus de trait noir entre elles |
| 07/12 | (ce commit) | ∞ du handicap : au lieu de rapprocher les moitiés, leur bord intérieur coupé de son contour (7 %, texels compris) : un trait restait |
| 07/12 | (ce commit) | ∞ du handicap : à sa place et sa taille d'origine, seuls ses texels pris après le contour du côté intérieur (9 %) |
| 07/12 | (ce commit) | ∞ du handicap : seule la moitié dessinée en second a ses texels pris après son contour intérieur ; la première telle quelle |
| 07/12 | (ce commit) | Moderne : les messages de carte mémoire qui ne font qu'informer (vérification, chargement, sauvegarde, formatage, création, « terminé ») cachés : textes du bloc 0 reconnus à leur demande (0x18CD48), leur boîte (16,19 M) et ce qui est dedans plus dessinés tant qu'elle l'est ; questions et erreurs affichées. `[sc3:card]` dans erreur.txt |
| 07/12 | (ce commit) | Messages de carte : Oui et Non (0x27, 0x28, 0x2), demandés avec chaque message, ne décident plus (ils faisaient réafficher la boîte) |
| 07/12 | (ce commit) | Moderne, messages de carte informatifs : leur minuteur (objet de la machine d'état 0x209C20, +0x64 : 60 images en cours, 120 pour « terminé ») ramené à 1 image quand leur texte est demandé ; la carte répond déjà tout de suite |
| 07/12 | (ce commit) | Moderne : le son d'accès à la carte (son de menu 0xE, 0x2AF128, joué par la machine d'état de la carte) plus joué |
| 07/12 | (ce commit) | Moderne : le clic entendu était le son de fermeture 0xF de la carte (journal `[sc3:sound]`), plus joué non plus (seulement depuis ses fins de messages, pas la réponse aux questions) ; journal des sons retiré |
| 07/12 | (ce commit) | Option « Quick saves » (F2, onglet Game, section Memory card ; sc3.ini `quick_saves`, SC3_QUICK_SAVES ; active par défaut) : messages de carte informatifs cachés (en 4:3 comme en 16:9), attentes et sons coupés ; plus liée à l'interface Moderne |
| 07/12 | (ce commit) | Résultat de combat (Chroniques) : sa 3e ligne (EXP SUIV., Égalités) n'est plus remontée par la règle de l'ouverture des combats des Chroniques (pas avec le diamant des stats) |
| 07/12 | (ce commit) | Création de personnages : les mots que le jeu centre sur une boîte (menu, liste des personnages, titres MENU et PERSONNAGES) resserrés autour de leur milieu |
| 07/12 | (ce commit) | Quick saves : spinner et « Veuillez patienter » (langue du jeu) au milieu de l'écran pendant les messages de carte cachés |
| 07/12 | (ce commit) | Dump 2D (F12) : les dessins laissés de côté faute de texture listés (`dropped`) |
| 07/12 | (ce commit) | Création : le recentrage des mots ne touche plus ceux d'une boîte de message par-dessus (le « Non » sautait à droite) |
| 07/12 | (ce commit) | Volet noir de transition (lignes noires, une ligne sur deux) : chaque ligne dessinée sur 2 lignes de haut, plus de rayures |
| 07/12 | (ce commit) | Bip du Perfect (Siegfried contre Rock) : un clip de l'annonceur écrasé par autre chose que du texte est aussi renvoyé depuis la copie du démarrage (avant, seulement si c'était du texte) |
| 07/12 | (ce commit) | Combats des Chroniques : le bloc de chaque camp (emblème, LV, nom) à 0,75, dans son coin en bas de l'écran (même écart au bord et au bas), par-dessus la bande d'aide, aussi en pause (reconnu à son emblème) |
| 07/12 | (ce commit) | Volet noir : lignes à 1,5 ligne de haut au lieu de 2 (les fils fins de l'effet gardés, sans les larges interstices) |
| 07/12 | (ce commit) | Volet noir : lignes à 1,2 ligne de haut (à 1,5 l'effet de fils disparaissait encore, des marches carrées) |
| 07/12 | (ce commit) | Blocs des camps (Chroniques) : 18 lignes de haut, centrés sur la hauteur de la bande d'aide (12 au-dessus du bas), plus près du coin |
| 07/12 | (ce commit) | Volet noir : retour au dessin d'origine (lignes du jeu telles quelles) ; l'épaississement (`957bbd5` à `9bb839b`) en faisait des marches carrées sans les fils |
| 07/12 | (ce commit) | Volet noir : chaque ligne dessinée avec celle de l'image d'avant une ligne plus bas (les deux trames de l'image entrelacée de la PS2 vues ensemble : les fils serrés, sans trous) |
| 07/12 | (ce commit) | Volet noir : la recopie de l'image d'avant (`a2c568d`) retirée ; la ligne seule au pied de chaque bande de 22 lignes doublée une ligne plus bas (le trou à chaque jonction de bandes fermé, le reste du volet tel que le jeu le dessine) |
| 07/12 | (ce commit) | Volet noir : la ligne ajoutée à chaque jonction va jusqu'au bout le plus long des deux bandes (la ligne seule, souvent plus courte, laissait le trou en haut de l'écran) |
| 07/12 | (ce commit) | Volet noir : la jonction comblée sur une ligne et demie (un trou d'une demi-ligne restait : la capture le montre entre 21,5 et 22) |
| 07/12 | (ce commit) | Volet noir : la ligne de jonction jusqu'au bout le plus long des lignes autour (les trois dernières de la bande, la première de la suivante) + 4 : les petits trous clairs bouchés |
| 07/12 | (ce commit) | Volet noir : la ligne de jonction à la longueur médiane des lignes autour (au plus long + 4, elle ressortait en un long trait très foncé par bande) |
| 07/12 | (ce commit) | Volet noir (essai) : au-delà de la ligne de jonction médiane, une ligne à moitié transparente jusqu'au plus long voisin (les derniers petits trous presque noirs, sans trait foncé). Retour possible : `71e24ce` |
| 07/12 | (ce commit) | Volet noir : l'essai à moitié transparent retiré (des traits fins détachés dépassaient) ; les longueurs voisines remises à zéro à chaque image (celles de l'image d'avant pouvaient allonger une jonction) |
| 07/12 | (ce commit) | Onde de choc du KO restaurée (essai) : ses anneaux lisent l'image copiée par le jeu à TBP 0x1180 (CT16, 640 de large), que le port laissait tomber faute de texture ; lus comme l'image en cours (TBP 0) |
| 07/12 | (ce commit) | Onde de choc du KO : restaurée (`642fe46`, F12 : ses 3 anneaux dessinés, bien placés) ; son alpha plus pris dans l'image (CT16 : alpha plein sur PS2, faible dans celle de la fenêtre : l'onde était pâle) |
| 07/12 | (ce commit) | Onde de choc du KO ronde en 16:9 Moderne : ses anneaux resserrés autour de leur milieu (kGameNarrow), ce qu'ils lisent avec eux (sa déformation gardée, resserrée pareil) |
| 07/12 | (ce commit) | Journal `[sc3:missing]` permanent (sans F12) : chaque page que le jeu lit sans que le portage la trouve, une fois par page et par écran, pour trouver les effets manquants en jouant normalement ; documenté dans « 09 - Outils de capture » |
| 07/12 | (ce commit) | Liste « 14 - À faire » : tester `[sc3:missing]`, puis noter les textures 2D et 3D sans version HD (même principe) |
| 07/12 | (ce commit) | Sélection des personnages (16:9) : un combattant de peu de sommets (Zasalamel costumes 3 et 4, Cassandra costume 6 : 5 900) face à un autre très détaillé (Tira costume 2 : 24 000) n'était pas reconnu comme un corps, rattaché à l'autre combattant et poussé du mauvais côté (trop au milieu) ; tout modèle de 4 000 sommets et plus compte maintenant comme un corps |
| 07/12 | (ce commit) | Boutique (Moderne, 16:9) : la flèche du haut au milieu du cadre de la liste (même hauteur) ; flèches gauche et droite, LB et RB à l'extérieur du cadre, à la même distance de chaque côté |
| 07/12 | (ce commit) | Détecteurs dans `Detection.bat` (`SC3_DETECT`) : `[sc3:missing]` n'est plus permanent ; `[sc3:nohd]` note chaque texture 2D, 3D ou découpée affichée sans remplacement HD et l'écrit dans `sans_hd/` |
| 07/12 | (ce commit) | Détecteurs : `[sc3:missing] 3d`, les morceaux 3D laissés de côté faute de texture (avant, seulement comptés) |
| 07/12 | (ce commit) | `Detection.bat` : le journal précédent rangé dans `journaux\journal_N.txt` à chaque lancement |
| 07/12 | (ce commit) | Triche (`SC3_CHEAT`, `Triche.bat`) : joueur 1 invincible, joueur 2 en un coup, pour parcourir le jeu pendant la détection |
| 07/12 | (ce commit) | Triche : le code PAL (0x4BB6A4) ne vaut pas pour R-AE ; vies trouvées au début du round (gauche invincible, droite en un coup) |
| 07/12 | (ce commit) | Triche : vie de gauche fixe (0x4BB724, vue en combat), remise à son maximum ; celle de droite trouvée à son premier coup (paire qui baisse pendant que la barre rouge attend) |
| 07/12 | (ce commit) | Triche : vie de droite = valeur stable au moins une seconde qui baisse d'un coup vers une valeur à virgule (le 0xC d'après n'est pas une barre rouge qui attend) |
| 07/12 | (ce commit) | Triche : vies fixes trouvées dans un combat des Chroniques (gauche 0x4BB724, droite 0x4D8EA4 ; trois copies, +0, +4, +0xC) |
| 07/12 | (ce commit) | Triche en option : case « Cheats » (onglet Cheats de F2, éteinte à chaque lancement, `SC3_CHEAT`) ; marque `cheats_used = yes` dans sc3.ini pour de bon dès qu'elle agit (pour le netplay) ; sans effet quand la manette du joueur 2 joue |
| 07/12 | (ce commit) | Détecteurs : les textures déjà dans `sans_hd` (sessions précédentes) ne sont plus notées, chaque journal ne liste que les nouveautés |
| 07/12 | (ce commit) | R-AE seulement : Astaroth costume 8 faisait planter (0x1B4460 écrivait hors mémoire, à 0xFFFD3EC4) ; cet appel sauté et noté `[sc3:rae]`, le code PAL intact |
| 07/12 | (ce commit) | Astaroth costume 8 : la mémoire montre son modèle qui déborde sur les données du combattant (cases de mouvement écrasées) ; signalé à Zephix, photos de la mémoire retirées |
| 07/12 | (ce commit) | Triche : son propre onglet « Cheats » dans F2 (plus dans Game) |
| 07/12 | (ce commit) | Chronique, fin d'un combat contre plusieurs : le cadre du résultat (dessiné en dernier) passait par-dessus le volet noir ; les bandes du volet (toute la largeur, 22 de haut, plus près) comptent comme couvertures |
| 07/12 | (ce commit) | Chroniques (Moderne) : le sélecteur et les points du chemin laissés où le jeu les met (comme en Standard, où le sélecteur tombe pile sur sa tour) ; la règle qui les « dé-resserrait » les rapprochait du milieu de l'écran (sélecteur à côté de sa cible, points à côté des chemins) |
| 07/12 | (ce commit) | Chargement d'une chronique (écran de la carte et des bannières) : le mot CHARGEMENT (qui clignote) en bas à droite, à 8 lignes du bord et du pied (par sa place, toutes langues) |
| 07/12 | (ce commit) | Barre d'aide : celle du menu Combat VS avancé (scène 0x15, dessinée loin derrière, à 0,15 M) reconnue comme les autres ; celle du Glossaire (scène 0x30, noire opaque) traitée comme celle de la galerie (transparente, ses mots devant) |
| 07/12 | (ce commit) | Pause en combat (Moderne) : PAUSE J1 collé à gauche sur le bord du nom de gauche (x 78), J2 à droite sur celui de droite (x 563) |
| 07/12 | (ce commit) | Écran VS (Moderne) : SOULCALIBUR III au pied, la lueur (2 pixels à gauche du mot) recentrée sur le mot |
| 07/12 | (ce commit) | Barre d'aide : ses mots plus cachés une image quand l'image d'avant n'en avait pas (sélection des personnages qui charge un combattant : ils sautaient) |
| 07/12 | (ce commit) | F12 : le relevé des dessins couvre deux images de suite (la liste de la création et le cadre des persos bonus n'étaient dans aucune) |
| 07/12 | (ce commit) | Création : le dernier slot (Chaussures et sa pièce, y 390, juste au-dessus de la barre d'aide) était caché pour de bon, pris pour une nouvelle ligne de la barre ; la police des listes de la création exclue de cette règle (la flèche du bas de la liste ouverte réapparaît aussi) |
| 07/12 | (ce commit) | Création : les lignes de la liste ouverte (2,78 M) plus centrées quand leur milieu tombait sur celui d'une boîte (elles sautaient de gauche à droite en faisant défiler) |
| 07/12 | (ce commit) | Entrez votre nom : chaque lettre seule (touches, lettres du nom) resserrée autour de son milieu (elle était collée à gauche de sa case) |
| 07/12 | (ce commit) | Sélection, cadre des persos bonus : la flèche du haut 2,5 lignes plus bas, aussi loin du haut du cadre que celle du bas l'est de son pied (11 lignes) |
| 07/12 | (ce commit) | Entrez votre nom : RB et LB (sur Espace et Effacer) resserrés comme ailleurs (un tiers trop larges : 2,06 pour 1 au lieu de 1,5) |
| 07/12 | (ce commit) | Chargement d'une chronique (écran noir, scène 0x2C, Moderne) : CHARGEMENT en bas à droite, à 8 lignes du bord droit et du pied |
| 07/12 | (ce commit) | Instructions d'une chronique (Moderne) : les tuiles de classe à gauche des noms (30 de haut) ramenées à la hauteur du cadre du nom (27), centrées sur lui, proportions gardées |
| 07/12 | (ce commit) | Carte des points de départ : la flèche au-dessus d'un point (qui dépasse du haut de la carte) suit la carte comme le point (elle restait à côté et sautait) |
| 07/12 | (ce commit) | Chroniques : la règle des marques des mini-cartes (petits dessins plats élargis) limitée aux cartes ; la surbrillance du menu d'unité (ses morceaux sous 20 de large pendant qu'elle s'étend) n'est plus élargie (ses bouts glitchaient) |
| 07/12 | (ce commit) | Chroniques (Moderne) : les effets posés sur la 3D (réparation de Hill, à la profondeur du terrain) laissés où le jeu les met, comme en Standard (ils glissaient vers le milieu en bougeant la caméra) |
| 07/12 | (ce commit) | Sauvegardes rapides : notre propre cadre au milieu (noir à la transparence de la barre d'aide), « Veuillez patienter » dedans, spinner dessous, 1,5 fois plus grand ; le cadre du jeu reste caché |
| 07/12 | (ce commit) | Instructions d'une chronique : la réduction des tuiles de classe vaut pour toutes les classes (cavalier, fantassin… : une texture par classe) ; centrées sur les lignes dorées du cadre du nom (27 de haut) |
| 07/12 | (ce commit) | Menu d'unité : le triangle qui se dessinait au bout droit de la surbrillance (quand son reflet arrive à droite) venait de la même règle des marques de mini-carte, corrigée plus haut |
| 07/12 | (ce commit) | Combat (Moderne) : les chiffres du timer, que le jeu ajoute à l'image (ALPHA 0x48, le décor transparaissait), mélangés comme les autres mots (0x44) : opaques à 100 %, leur socle inchangé |
| 07/12 | (ce commit) | Écran de chargement noir entre deux combats d'une chronique (scène 0x8) : CHARGEMENT à la même place que celui de la scène 0x2C (8 lignes du bord droit et du pied) ; son ombre (2 lignes plus bas) suit le mot au lieu de remonter dessus ; les 8 lignes en largeur comptées comme au chargement d'un chapitre |
| 07/12 | (ce commit) | Test : `SC3_FONDU_VANILLA=1` (`FonduVanilla.bat`) retire notre retouche du fondu noir (les lignes ajoutées entre ses bandes), pour le comparer au jeu tel quel |
| 07/12 | (ce commit) | Écran titre (Moderne) : APPUYEZ SUR LA TOUCHE START dans une barre d'aide au pied de l'écran (la bande de référence dessinée derrière, comme sous la pose de victoire) |
| 07/12 | (ce commit) | Démos (Moderne) : DÉMONSTRATION et APPUYEZ SUR LA TOUCHE START à la même place que les mots d'une barre d'aide, sans barre |
| 07/12 | (ce commit) | Boucle de l'écran titre (démarrage moderne) : l'écran Namco avec APPUYEZ SUR LA TOUCHE START (scène 0xD, après une démo, 4 s avant le titre) plus montré : noir, sans spinner (la version précédente visait par erreur les scènes 0x1D/0x1E, retirée) |
| 07/12 | (ce commit) | Écran titre (Moderne) : à l'appui sur START, APPUYEZ SUR LA TOUCHE START disparaît en même temps que sa barre (il restait à clignoter un moment) |
| 07/12 | (ce commit) | Écran titre (Moderne) : après START, seule la phrase disparaît ; sa barre reste, jusque dans le menu des modes, jusqu'à ce que la barre d'aide du menu arrive (plus de clignotement entre les deux) |
| 07/12 | (ce commit) | Relevé F12 : chaque lettre de la police (place et texels), pour voir une lettre coupée (le O de CHOIX DU MODE) |
| 07/12 | (ce commit) | Police (Moderne) : les lettres d'un même texte, à la même profondeur, ne se coupent plus là où leurs cases se chevauchent (ZTST GREATER rendu GEQUAL) : le O de CHOIX DU MODE n'est plus tranché par le H (le relevé : leurs cases se chevauchent de 1,7 pixel) |
| 07/12 | (ce commit) | Choix du mode : la description sous les livres ne saute plus d'une image (10 lignes) quand elle change (retour d'un menu, autre livre) : ses lignes recalées au dessin sur le bloc de l'image en cours |
| 07/12 | (ce commit) | Choix du mode, en revenant d'un menu : les bandes sous Solo, Combat VS… cherchent leur libellé dans l'image en cours et la précédente (les lignes invisibles du menu quitté, dessinées avant elles, les privaient du leur : Solo et Options collées aux bords, ni remontées ni agrandies) |
| 07/12 | (ce commit) | Choix du mode : les bandes prennent d'abord un libellé visible (en revenant de Magasin ou de Combat VS, les lignes invisibles du menu quitté passent après) |
| 07/12 | (ce commit) | Écran titre : APPUYEZ SUR LA TOUCHE START retenu 1,25 s après la dernière image d'un film (la vidéo d'intro passée : il apparaissait un quart de seconde par-dessus) ; reconnu aussi par sa place (celui de R-AE fait 20 de haut : par sa hauteur seule, il n'était jamais retenu) |
| 07/12 | (ce commit) | Écran titre (Moderne) : la ligne de copyright (™&©1995…) et le logo namco rouge ne sont plus affichés |
| 07/12 | (ce commit) | Écran titre (Moderne) : APPUYEZ SUR LA TOUCHE START et sa barre font partie du fondu d'ouverture (plus cachés pendant, puis affichés d'un coup) ; toujours retenus 1,25 s après la vidéo d'intro |
| 07/12 | (ce commit) | Écran titre (Moderne) : APPUYEZ et sa barre, dessinés après tout, échappaient au fondu de l'écran : leur couleur et l'opacité de la barre suivent maintenant ce fondu (révélés avec l'image) |
| 07/12 | (ce commit) | Écran titre (Moderne) : sa barre fait partie de l'écran dès son début (sous son fondu), plus seulement quand APPUYEZ s'affiche ; APPUYEZ retenu seulement tant qu'une vidéo est encore à l'écran (plus 1,25 s : il surgissait) |
| 07/12 | (ce commit) | Écran titre (Moderne) : la barre et APPUYEZ suivent tout ce qui assombrit l'écran (luminosité de l'affichage, fondu du changement de scène et fondu de l'affichage), plus seulement ce dernier : ils ne s'affichent plus sur le noir du début de l'écran |
| 07/12 | (ce commit) | Écran titre (Moderne) : la ligne de copyright (™&©1995…) de nouveau affichée ; seul le logo namco rouge reste caché |
| 07/12 | (ce commit) | Écran titre (Moderne) : la ligne de copyright descendue juste au-dessus de la barre d'aide (4 lignes au-dessus) |
| 07/12 | (ce commit) | Barre d'aide (Moderne) : quand seul le dernier mot de la ligne de droite change (Retour → Annuler, création), ses boutons et Confirmer restent en place, le mot plus long va plus à droite (le jeu recalait toute la ligne contre le bord : elle bougeait de 8) |
| 08/12 | (ce commit) | Son : réglage « Movie volume » (onglet Game de F2, section Sound, curseur 0 à 100 %, utilisable à la manette) pour le volume des vidéos ; enregistré dans sc3.ini (movie_volume), SC3_MOVIE_VOLUME au lancement |
| 08/12 | (ce commit) | Barres d'aide (Moderne) : plus d'effet qui les fait sortir du bas — passage d'une à deux lignes d'un coup (plus de hauteur intermédiaire suivant l'animation du jeu) ; la première image d'une nouvelle barre (placée sur sa moitié haute seule, une ligne puis deux) n'est plus dessinée, elle s'affiche à la suivante à sa hauteur |
| 08/12 | (ce commit) | Barres d'aide (Moderne) : celle que le jeu fait monter de sous l'écran entre deux pages (ses morceaux et ses mots dépassant du bas, pas reconnus comme barre) n'est plus dessinée pendant sa montée : elle s'affiche à sa place |
| 08/12 | (ce commit) | Barres d'aide (Moderne) : fondu rapide (6 images, un dixième de seconde) quand une barre arrive ou change de hauteur (une ligne → deux), ses mots et boutons avec elle |
| 08/12 | (ce commit) | Solo (Moderne) : la dernière ligne de la description dans le livre (y 376, juste au-dessus de la barre d'aide) n'est plus cachée pour de bon (prise pour la nouvelle ligne d'une barre qui grandit : seule son ombre noire, décalée, restait) ; ce masquage ne vaut plus que 3 images |
| 08/12 | (pack HD) | Essai de polices (pack HD seulement, rien dans le code) : lettres, chiffres et accents de la police des menus (63c62377d081318b, Forum, contour noir) et de celle des aides et descriptions (8b78e804f1898892, BIZ UD Mincho Bold) redessinés dans leurs cases ; symboles et icônes gardés. Originaux sauvegardés (sauvegarde_police_*.dds), scripts dans outils/polices |
| 08/12 | (pack HD) | Essai de polices dans le pack annulé : les deux DDS d'origine remis (vérifiés identiques aux sauvegardes) |
| 08/12 | (branche polices-ttf) | Essai « Modern fonts (test) » (onglet Game de F2, désactivé par défaut ; sc3.ini ttf_fonts, SC3_TTF_FONTS) : en Moderne, les libellés du menu principal (Solo, Combat VS, Magasin, Options) écrits avec la police TrueType Forum (intégrée, licence OFL : docs/fork/OFL-Forum.txt, rendu stb_truetype) au lieu des lettres du jeu. Chaque lettre du jeu relue depuis sa case dans la page de police, le mot entier rendu une fois (crénage de la police, même hauteur de capitales que le jeu, même ligne de base, gras et contour noir par champ de distance, niveaux de mip) et posé centré sur la place que les règles 2D donnent au mot ; couleur du jeu gardée (jaune pour le choix). Textures et pack non touchés ; un mot avec un caractère inconnu reste celui du jeu |
| 08/12 | (ce commit) | Polices TrueType (test) : un peu moins gras (épaississement 0,56 texel du jeu de chaque côté au lieu de 0,75) ; hauteur des capitales inchangée |
| 08/12 | (ce commit) | Polices TrueType (test) : plus de faux gras, Forum tel que dessiné (ses pleins et déliés gardés), seulement son contour noir |
| 08/12 | (ce commit) | Polices TrueType (test) : les mots commencent là où commence le premier trait du mot du jeu (plus centrés : les listes des livres, Solo…, sont de nouveau alignées à gauche) ; espaces trouvées par l'écart entre les traits de deux lettres (3 texels ou plus ; mesuré : −2,5 à 1 dans un mot, 5 à 6 pour une espace) au lieu de l'avance de Forum (« del'’ Épée », « d'’ arènes » corrigés) ; l'ombre noire de la ligne choisie (même page, palette noire) aussi en Forum, plus en lettres du jeu |
| 08/12 | (ce commit) | Polices TrueType (test) : espacement entre les lettres pris dans la table récente de Forum (GPOS, comme HarfBuzz / LibreOffice, sc3_font_forum_pairs.h) au lieu de l'ancienne (kern, fausse : le o rentrait dans le r) — vérifié identique au rendu HarfBuzz ; contour noir fin (0,65 texel du jeu au lieu de 1,1) ; ombre de la ligne choisie : la lettre seule à peine épaissie (plus le gros contour) ; image du mot 4 fois la taille du jeu au lieu de 8, formes des lettres préparées une fois en arrière-plan dès l'option active (plus de saccade à l'entrée dans Solo) |
| 08/12 | (ce commit) | Polices TrueType (test) : la barre de soulignement du jeu (et son ombre) sous une ligne en Forum n'est plus dessinée ; la ligne est soulignée avec le soulignement propre de la police (sa table post : 75 unités sous la ligne de base, 50 d'épaisseur), sur la largeur du texte, dans la même image que ses lettres (même contour, même couleur, son ombre aussi) |
| 08/12 | (ce commit) | Polices TrueType (test) : ombre de la ligne choisie collée à ses lettres (1,5 pixel à droite, 1,1 plus bas que la ligne au lieu de 4 et 3 : avec les traits fins de Forum elle faisait une deuxième copie du texte), noire à 25 % au lieu de 44 %, bord adouci (variante C choisie) |
