# Banc, journal SC3

Journal des écarts trouvés par le banc dans SC3 (R-AE 0.3 PAL) : tests, mesures, adresses du jeu, décisions. Repris de « 14 - À faire » le 26/12/2026. Le fonctionnement du banc, sa méthode et ses règles sont documentés dans le fork du moteur (BozoEngine, branche `bench`, dossier `docs/bench` ; installation et fonctionnement actuels en tête de « 02 - Fonctionnement de l'outil »).

## Règles et méthode du banc (liste unique, à relire avant chaque série de tests)

Cette liste rassemble toutes les règles du banc, à jour au 29/12/2026. Le détail et l'origine de chacune sont dans le journal ci-dessous. Une règle nouvelle s'ajoute ici, pas ailleurs.

**Règles de fond**
1. **Aucun chiffre réglé à la main.** Chaque valeur est déduite du code (portage, moteur, PCSX2) ou mesurée par le banc, et sa source est notée.
2. **Non-régression.** Une règle validée sur un enregistrement est vérifiée automatiquement sur les autres.
3. **Portage à jour.** Le banc refuse de tester un portage qui n'est pas au dernier commit : il recompile, ou vérifie l'exécutable.
4. **Déterminisme.** Deux passages identiques donnent le même résultat. Un écart entre eux est remonté, jamais mis sur le compte de la capture.
5. **Rien à la main sans l'ajouter à la remontée.** Tout ce qui est regardé à la main (un journal, une trace, un fichier) est aussitôt ajouté à la remontée automatique, avec les relevés du moteur ou de PCSX2 qu'il faut. Chaque entrée du journal se termine par une ligne « Règle 5 : » (ce qui a été ajouté, ou « rien »).
6. **Aucune tolérance.** Aucun seuil ni aucune exclusion ne fait taire un écart. Ce qui diffère par construction est compté à part et dit dans le résultat.

**Référence et comparaison**
7. PCSX2 est la référence et tourne en premier. Les enregistrements sont faits dans PCSX2, et le portage les suit. Le PCSX2 du banc est une release fixée (`pcsx2_version.txt`), changée seulement par décision (`fetch_pcsx2.py --use`) et après une non-régression.
8. Les deux côtés partent du même état dès le démarrage. L'aléatoire ne se cale jamais en copiant l'état du portage dans PCSX2 à un appui.
9. Pour un écart dans un domaine que PCSX2 imite, lire d'abord le code du fork de PCSX2 et reproduire ses règles dans le moteur, puis vérifier par un test court. Pas de recherche à l'aveugle. Regarder aussi le code du portage et du moteur.
10. Les réglages qui imitent PCSX2 sont réunis sous `PS2X_PCSX2_LIKE`. Ils restent optionnels, réservés au banc, et ne ralentissent pas le portage normal. Une passe dont le portage a coupé un réglage demandé est « NOT VALID ».
11. Les règles sont globales (toutes les vidéos, tous les jeux), jamais un réglage vidéo par vidéo ou écran par écran.
12. Les films comptent : un enregistrement du banc montre les images et joue le son, comme le jeu normal.

**Remontée des écarts**
13. La remontée part seule du premier écart et va jusqu'à l'origine, sans limite d'étapes. Seul le point de départ se lance à la main.
14. Avant de remonter un écart, lancer d'abord le test le moins cher qui vérifie les causes déjà connues (`--known-causes`).
15. Pendant le démarrage et les chargements, le compteur d'images ne suffit pas : la remontée compare aussi les étapes du jeu (gestionnaires installés, lectures du disque) au cycle près.
16. Un test reconnu faussé est annulé, puis refait dès que sa cause est corrigée, avant tout autre travail.

**Façon de travailler**
17. Lancer le test le plus court qui répond à la question : s'arrêter juste après la trame en cause.
18. Déposer les outils (scripts du banc) avant la demande dans la file.
19. Le banc ne remplit jamais le disque : le nettoyage automatique doit tenir. Rien n'est effacé à cause de son âge (une pause ou une nuit ne fait rien perdre) : on garde les N plus récents (2 janv. 2027). Traces : celles des 2 derniers tests. Points de reprise serrés de PCSX2 : gardés tant que la version de PCSX2 et l'enregistrement ne changent pas, 3 zones au plus par enregistrement, la plus ancienne part en premier. Points serrés du portage : gardés jusqu'à la compilation suivante du jeu, 3 zones au plus. Garde-fou : sous 30 Go libres, les zones les plus anciennes sont effacées d'abord.
20. Un résultat est toujours montré avec ses images (PCSX2 à gauche, la trame choisie du portage à droite), jamais par un verdict chiffré seul.
21. Suivre l'ordre de la feuille de route validée, de la base vers la suite : films, puis menus, puis combats.
22. Noms des demandes de la file : A001 à A999, puis B001, etc.
23. Tout ce qui touche au débogage et aux tests est en anglais (noms, journaux, onglet Debug). La documentation du fork est en français.
24. Une correction pour le banc se fait dans le banc ou dans le moteur, pas dans le portage. Quand le portage doit en tenir compte, le moteur lui fournit un service général (une annonce, une fonction), et le portage n'en fait qu'un usage minimal (30/12, demandé par Harry).
25. Avant toute correction, chercher d'abord si elle peut se faire dans le moteur : tous les portages en profitent, pas un seul. Le portage ne garde que ce qui est vraiment propre au jeu (31/12, demandé par Harry).
26. Chaque sorte de ligne de `state.txt` a son chercheur dans `autostate.py` : le banc la trouve seul et la vérifie à chaque suivi. Une sorte nouvelle s'ajoute aux deux en même temps, jamais à `state.txt` seul.
27. Les performances de PCSX2 ne peuvent plus être améliorées en restant fidèle (mesuré le 2 janv. 2027, B110-B119 : moins de 4 % à gagner sur le travail du banc, l'émulation fixe la vitesse). Sujet fermé : le gain de temps se cherche dans les points de reprise, pas dans PCSX2.

## Feuille de route (liste unique, tenue à jour ; mise à jour le 2 janv. 2027, 11h)

Tous les chantiers, dans l'ordre où ils se font. Le journal, en dessous, en garde l'historique ; les anciens tableaux
d'avancement (22/12, 31/12) restent plus bas, remplacés par celui-ci.

```
Maintenant
M1   Outil de compilation du moteur (docker-windows-build) ██████████ 100 %   (PR #479 fusionnée le 2 janv. 2027 ; B081 validé)
M2   Rangement du fork de PCSX2 du banc                  ██████████ 100 %   (nos ajouts dans leurs fichiers, prises d'une ligne à notre nom ;
                                                                             releases publiées seules, le banc sur une release fixée ;
                                                                             liste des versions disponibles et choix manuel, avec
                                                                             non-régression avant d'adopter ; plus tard, un menu dans
                                                                             l'interface ImGui du banc)
M2a  Prises du PCSX2 du banc posées automatiquement    ██████████ 100 %   (liste des prises : fichier, fonction, ligne repère ; un script
                                                                             les repose sur chaque nouvelle version même si le code a bougé ;
                                                                             ticket seulement si un repère a disparu ; après B059)
M2b  Compilation d'alerte sur le développement de PCSX2 ██████████ 100 %   (chaque semaine, notre code compilé sur la version en cours
                                                                             de PCSX2, sans release : une casse vue avant la version stable)
M2c  Passe complète plus rapide                       ██████████ 100 %   (après M2 : 1. le portage en vitesse libre pendant un test
                                                                             (mesurer d'abord où passe son temps : cadence, rendu, son ;
                                                                             aujourd'hui ~44 vsyncs/s) ; 2. PCSX2 plus rapide pour la
                                                                             référence (~36 vsyncs/s, pas à pas du banc) ; 3. référence et
                                                                             portage lancés en parallèle, plus tard plusieurs
                                                                             enregistrements ensemble (16 cœurs) ; 4. pendant une recherche
                                                                             de cause, chaque relance du même build repart du point de
                                                                             sauvegarde le plus proche, pas de l'allumage (point validé
                                                                             laissé de côté : vérifier partout))
M2d  Rangement du banc (replay.py en modules)          ██████████ 100 %   (déplacement à l'identique, non-régression ligne à ligne du
                                                                             rapport ; des dossiers propres à chaque test, pour en faire
                                                                             tourner plusieurs à la fois (M2c point 3) ; les compteurs coupés
                                                                             à la limite comparée, pas à l'arrêt du portage)
M2e  Recompilateur de l'IOP émulé : abandonné             ──────────   —     (décidé le 1er janv. 2027 : on ne le fait pas. L'IOP ne prend
                                                                             que 24 % du temps ; un recompilateur en gagnerait ~15 %, pour
                                                                             plusieurs nuits et le risque qu'une erreur passe les tests ;
                                                                             les petits gains sûrs de M2c passent avant)
M3   Prise pour les IA : résultats JSON et serveur MCP    ██████████ 100 %   (chaque test écrit aussi un résumé lisible par une machine ;
                                                                             un serveur MCP pour lancer un test, voir la file, lire un
                                                                             résultat, les planches : Claude ou une IA locale pilotent le
                                                                             banc directement, sans fichiers déposés à la main)
M4   Premier passage de PCSX2 plus rapide               ██████████ 100 %   (clos le 2 janv. 2027, B110-B119 : le travail du banc coûte
                                                                             moins de 4 % ; PCSX2 émule partie20 à environ 40 vsyncs/s quoi
                                                                             qu'on retire ; ses performances ne peuvent plus être améliorées
                                                                             en restant fidèle : sujet fermé, on n'y revient pas)
M5   Points de reprise placés intelligemment             ██████████ 100 %   (fini le 2 janv. 2027 : points tous les 50 vsyncs posés par les
                                                                             fenêtres ; chargement d'un point de PCSX2 rendu fidèle (code
                                                                             compilé jeté aux mêmes vsyncs partout, 0 mot d'écart) ; test de
                                                                             remontée 732 s → 502 s, trajets de PCSX2 ~200 s → 6 s)
M9   Auto-test du banc et rapport étalon                ░░░░░░░░░░   0 %   (décidé le 2 janv. 2027, fait avant la suite de M7 : 1. auto-test
                                                                             sans jeu, quelques secondes : de petits exemples figés (journaux
                                                                             de PCSX2 et du portage, fenêtres, mémoires) repassés dans le code
                                                                             du banc, rapport attendu à l'identique ; indépendant de tout
                                                                             portage, lancé aussi par GitHub à chaque modification ; 2. régression
                                                                             sur un vrai jeu (~8 min) : le rapport complet comparé ligne par ligne
                                                                             à un étalon gardé (durées, dates, chemins et noms ignorés), lignes
                                                                             changées, disparues ou nouvelles dites ; un changement voulu accepté
                                                                             par une commande qui remplace l'étalon et le note ici ; un étalon
                                                                             par portage et enregistrement, fait au premier passage)
M7   Temps de chaque étape d'un test, puis gains        ░░░░░░░░░░   0 %   (revu le 2 janv. 2027 : les passages du portage de la remontée
                                                                             partent déjà d'un point proche (18 900, 19 200) ; le suivi complet
                                                                             du portage (275 s) est gardé tel quel, avec affichage, pour pouvoir
                                                                             un jour comparer toutes les images ; le banc note le temps de chaque
                                                                             étape, puis on cherche le gain dans les ~225 s restantes ;
                                                                             mesuré (B155) : l'étude du moment dans la trame, « TIMING »
                                                                             (follow_timing), 115 s, faite deux fois (un mot suivi chaque fois,
                                                                             0x473e08 et 0x4f3808) : les deux mots étudiés en un seul passage
                                                                             du portage et une seule fenêtre de PCSX2, ~50 s ; juste après M9)
M6   Premier passage et passage du portage ensemble      ░░░░░░░░░░   0 %   (décidé le 2 janv. 2027 : le portage suit PCSX2 au fur et à
                                                                             mesure au lieu d'attendre la fin de son premier passage ; environ
                                                                             5 min gagnées quand la référence est à refaire ; après M5)
M8   Rangement complet du code du banc                  ░░░░░░░░░░   0 %   (après M7 et M6, avant le retour à A1 : outils de déterminisme et
                                                                             d'essai dans leur module, replay_follow.py découpé ; non-régression
                                                                             identique)

Partie A — SC3, la partie20 suivie de bout en bout (22 441 vsyncs)
A1   Identique sur la partie (compteur du jeu)          █████████░  95 %   (22 293 valeurs identiques ; reste : le compteur rand
                                                                             entre les vsyncs 18 000 et 20 000, VOICE.AFS à 21 238)
A1b  Banc sans fichier propre à un jeu (tout portage)   ░░░░░░░░░░   0 %   (décidé le 2 janv. 2027, après A1 : le banc marche tout de suite
                                                                          sur n'importe quel portage de BozoEngine, aucun fichier par jeu, aucune PR
                                                                          pour ajouter un portage ; voir « A1b » plus bas)
A2   Son identique                                      ██████░░░░  60 %   (écarts dès la vsync 558)
A3   Enregistrement PCSX2 rejoué par le portage         ████████░░  80 %   (SE.AFS jamais lu, écart à 297)
A4   Deuxième enregistrement, avec des combats          ░░░░░░░░░░   0 %
A5   Aperçu du menu Combats d'arènes (vsync 18 846)     ░░░░░░░░░░   0 %   (à ajouter à la remontée automatique, règle 5)

Partie B — Briques du banc
(1er janv. 2027, demandé par Harry) B1, B3 et B5 avancent pendant A1, à la demande : chaque écart de la partie20 qui
vient de l'IOP du banc, du temps de l'EE ou de la remontée est corrigé et poussé le plus loin possible dans la brique
tout de suite, pour prémâcher la suite ; B6 à B9 sont faits plus tôt si A1 en a besoin (dit à Harry).
B1   IOP du banc (lecteur, SIF, SPU2, manette)          █████████░  95 %
B2   IPU du banc                                        ██████████ 100 %
B3   Temps de l'EE (horloge de démarrage, compteurs)    ███████░░░  70 %
B4   Vérifications de ce que le jeu joue (règle 27)     ██████████ 100 %
B5   Remontée jusqu'au composant (règle 28)             ███████░░░  75 %
B6   Remontée dans le composant (commande, calcul)      ░░░░░░░░░░   0 %
B7   Essai seul des règles du composant (TRIAL_RULES)   ░░░░░░░░░░   0 %
B8   Comparaison avec et sans les modèles (IOP, IPU)    ░░░░░░░░░░   0 %   (l'écart = ce que le moteur doit corriger pour les joueurs)
B9   Essais de corrections                              ░░░░░░░░░░   0 %   (dossiers locaux, essais A/B/C, recherche du commit fautif)
B10  Comparaison des images sur toute la partie         ░░░░░░░░░░   0 %   (décidé le 2 janv. 2027 : au-delà des 12 planches, comparer les
                                                                             images de PCSX2 et du portage sur toute la partie pour trouver
                                                                             seul les effets manquants, les textures ratées, les images en
                                                                             trop ou en moins ; c'est pour cela que le suivi du portage garde
                                                                             l'affichage (pas de mode sans affichage))
B11  Portage : deux passages pas toujours identiques     ░░░░░░░░░░   0 %   (vu le 2 janv. 2027 : « CAUSE 0 … the two passes differ: CHECK »
                                                                             compare deux passages du portage (le suivi et celui de la cause) :
                                                                             la règle 4 côté portage, à vérifier avec un outil comme celui de
                                                                             PCSX2 (mémoire au même moment depuis deux départs))

Partie C — Outil
C1   Ancienne méthode retirée                           ██████████ 100 %
C2   Prise dans le moteur (issue #441)                  █████████░  95 %   (spec écrite ; la PR)
C3   autostate : state.txt fait seul                    ███████░░░  70 %
C4   Banc indépendant du PC                             ██████████ 100 %   (ni Lutris ni VM : Proton, umu, runtime Steam, préfixe,
                                                                             PCSX2 et ses réglages, langue, tout fixé par le banc)
C5   PyPy par défaut pour les paquets (PR moteur)       ██████████ 100 %   (PR #467 fusionnée le 2 janv. 2027)
C6   Installeur simple du banc                          ░░░░░░░░░░   0 %
C7   Bêta : lancement guidé (ISO, portage, BIOS)        ░░░░░░░░░░   0 %
C8   Interface graphique du banc (ImGui)                ░░░░░░░░░░   0 %   (lancer les tests, suivre la file, voir les planches,
                                                                             choisir la version de PCSX2 ; validé le 31/12)
C9   PR : PyPy dans l'outil Docker du moteur            ████████░░  80 %   (2 janv. 2027 : correction faite, mesurée (22,3 → 8,9 min),
                                                                             PR ouverte ; en attente de la réponse du mainteneur)

Partie D — Après
D1   Deuxième jeu (Steambot Chronicles)                 █░░░░░░░░░   5 %
D2   PR du banc (découpées)                             ░░░░░░░░░░   0 %
D3   PR arrondi vers 0 (FPU, VU0)                       █████████░  90 %
D4   Packs PCSX2 du moteur 0.7.126 : correctif SC3       ░░░░░░░░░░   0 %   (mis de côté sur la branche bench)
D5   Petite partie PINE du fork proposée à PCSX2        ░░░░░░░░░░   0 %   (plus tard, après M2)
N1   Déterminisme sur un autre PC (netplay)             █████████░  90 %
R1   Étude de R-AE (mods)                               ░░░░░░░░░░   0 %
I1   Idée (pas un chantier) : le banc comme juge pour une IA spécialisée BozoEngine   (une petite IA locale propose des corrections,
                                                                             le banc les note, une IA plus forte audite ; à terme, s'entraîner sur
                                                                             les essais notés. Premier pas qui ne coûte rien : garder une trace
                                                                             de chaque essai de correction et de sa note, avec B9)
```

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


### Avancement (mis à jour le 22/12/2026, 3h15)

(Historique : la feuille de route à jour est en tête du document.)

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
- Remontée automatique (0x563daa, 26/12 matin) : la demande de lecture CD en 0x563da8 vaut ff020101 dans PCSX2 à la trame 855 (état 2, lecture en cours, juste après le départ de 893969) et 0 dans le portage, alors que la même lecture part à la même trame des deux côtés. Hypothèse : le portage ne passe pas par la même case de la table des demandes, ou la termine tout de suite. Mémoires des deux côtés pour lire toute la table : A491 (853-856), et sur l'attente de 26/30 trames : A492 (1592, 1605, 1617, 1620).
- Code du jeu, sceCdSync (0x4298e0, désassemblé) : en mode 1, « occupé » tant que le mot 0x577ef4 n'est pas à 0 ou que la RPC 0x579090 n'est pas finie (sceSifCheckStatRpc, 0x440370) ; en mode 0, il boucle sur les deux (avec DelayThread 0xfa0). 0x577ef4 est remis à 0 par le rappel de fin de lecture venu de l'IOP. C'est donc ce mot qui règle quand le chargeur peut poser la demande suivante. Mesure directe : A493 (--cause-when 0x577ef4@1620 : qui l'écrit et quand, de chaque côté).
- Événements sceCdSync du portage (A485) : le lecteur redevient libre à 1590 (fin de 1040687), et la lecture suivante ne part qu'à 1618. Pendant les 26 trames de repos, le lecteur n'est donc pas ce qui retient le chargeur dans le portage ; l'attente vient du jeu lui-même. A493 dira si c'est pareil dans PCSX2 (0x577ef4 remis à 0 vers 1589-1590 ?). Si oui, la piste CD est close pour cette attente, et il faut lire le code qui décide de demander le fichier suivant (au-dessus de 0x406c80).
- Code du chargeur de fichiers : la fonction 0x406c20 (qui pose la demande de lecture via 0x404998) n'est appelée par aucun `jal` : elle est dans une table de fonctions en 0x564a98, donc un état d'une machine à états appelée à chaque trame. Ce qui fait passer le chargeur à l'état « demander le fichier suivant » est à lire dans l'appelant de cette table (à trouver depuis les mémoires d'A491/A492 : l'objet du chargeur et son état à chaque trame).
- A491 (mémoires 853-856) : la table des demandes CD est identique ; la case de la demande apparaît une mémoire plus tôt dans PCSX2 parce que sa mémoire est prise après la vsync où la lecture part (même trame des deux côtés). Fausse alerte de la remontée.
- A493 : 0x577ef4 (lecteur occupé) vaut 0 des deux côtés à 1620 ; le portage ne l'écrit jamais (libcdvd natif). Le lecteur ne retient le chargeur ni d'un côté ni de l'autre pendant l'attente : la piste CD est close pour elle.
- A492 (mémoires 1592, 1605, 1617, 1620), comparaison des compteurs : 0x4ba7c0/0x4ba7c4/0x4b7f4c/0x4bc084 (compteurs de trames d'un état) valent 62, 75 aux deux côtés, puis à 1617 PCSX2 0 et le portage 4 : l'état suivant a commencé 4 trames plus tôt dans le portage (les 26 contre 30 trames). 0x473e20 : PCSX2 110, 111, 112, le portage 99, 100, 100 (il ne monte plus dans le portage). 0x473e14 : +7/+6 contre +6/+6. Les flottants de l'animation (0x4b9498, 0x4bce90…) diffèrent déjà au dernier bit à 1592 (cause connue : arrondi des flottants, piste F1). Suite : qui remet 0x4ba7c0 à 0 et pourquoi plus tôt (A494), et 0x473e20 (A495).
- Durée des tests (26/12) : depuis A436, toutes les commandes passaient `--no-defaults`, qui retirait aussi `--auto-resume` : chaque test repartait du démarrage (≈ 20 minutes jusqu'à 1600), les points de reprise étaient écrits mais jamais repris. Corrigé (replay.py) : `--auto-resume` est gardé avec `--no-defaults` (sauf `--full`).
- A494/A495 : 0x4ba7c0 = l'index du tampon d'entrées d'un combattant (objet 0x4b7f40 + 0x2880, écrit par 0x1d7088 depuis 0x1d6360 : il enregistre la manette, +0x20e8, dans un tampon circulaire de 320 entrées) ; il est remis à 0 quand le jeu passe à l'état suivant (vers le combat) : à 1613 dans le portage, 1617 dans PCSX2. Le compteur global 0x473e08 avance pareil des deux côtés (13 puis 12 trames) : pas de trame sautée. Pendant l'attente, aucune RPC du jeu vers l'IOP (seulement la carte mémoire) : l'attente est de la logique pure. Hypothèse (à mesurer) : le passage dépend d'une animation à virgule flottante qui s'approche d'une cible (les flottants de l'animation diffèrent déjà de quelques unités du dernier bit à 1592 : 0x4b9498, 0x4bce90…) ; une approche exponentielle avec seuil peut décaler l'arrivée de plusieurs trames pour un écart d'un bit. Les réglages FPU du moteur suivent déjà PCSX2 (produits et rsqrt coupés vers zéro, recomp.h). La remontée automatique suit le tampon (0-cause-writer-1d7088-1445). A496 : durée d'un test avec la reprise rétablie (jusqu'à 1540).
- Reprise (A496-A498) : A496 = le passage complet (un sur dix, voulu), 32 moments de manette à +0 sauf 846 : non-régression bonne. A497 (même test) a repris au point de 1337 : environ une minute au lieu d'une vingtaine. Mais le relâchement de 1337 y tombe à PCSX2 1536 au lieu de 1534 : l'état des moments de manette (dernier moment, appuis, retard d'image) n'était pas sauvegardé dans les points de reprise. Corrigé (replay.py, points de reprise v20). Validation : A499 (passage complet) puis A500 (même test avec reprise) doivent donner les mêmes moments.
- Reprise validée (A499/A500) : le passage complet et la reprise à 1337 donnent exactement les mêmes moments de manette ; un passage complet prend ≈ 2 min 30 quand les passages du portage sont gardés, une reprise ≈ 1 min.
- **Cause des +132 à 846 trouvée dans le code du portage** : sc3_frame.cpp, `skipLogos` : une fonction propre au portage coupe les logos de démarrage (Namco 0x2, Sofdec/ADX 0x1D, 0x32, 0x31) à l'appui d'un bouton, en écrivant le compteur de la tâche de la scène (+0x40) et le pas du fondu (0x4F44C4). Sur PS2 (et dans PCSX2), les logos ne se coupent pas : c'est pourquoi CROSS y était ignoré et l'écran durait 126 trames de plus. Ce n'était pas le lecteur Sofdec ni la carte mémoire. Les compteurs de temps du jeu (0x473e10, « 186 trames d'écart tout du long » selon la remontée) et sans doute la suite viennent de là. Banc : `SC3_NO_LOGO_SKIP=1` (branche bench du portage, 157a90d) laisse les logos comme sur PS2. Comme partie5 a été enregistrée avec la coupure des logos, ses appuis suivants ne tomberont plus aux bons écrans sans elle : il faut un nouvel enregistrement (partie6) avec `SC3_NO_LOGO_SKIP=1`. Avant cela : moteur et portage du banc mis à jour avec leurs dépôts d'origine (portage 0.9.1, moteur 0.7.102). A501 (build), A502 (portage seul jusqu'à 1000 avec le réglage : les logos doivent durer comme dans PCSX2).
- A501/A502 (portage 0.9.1 fusionné, `SC3_NO_LOGO_SKIP=1`) : l'appui de 784 n'est plus pris ; l'écran des logos 0x1D dure de 693 à 943 (250 trames), comme dans PCSX2 (≈ 246, à confirmer au banc). Code du jeu de 0x1D (0x19A2F0) : aucune lecture de la manette, un compteur à +0x40 jusqu'à 0xB5 puis l'écran suivant. Écran suivant 0x1E (film THX) : le portage ne le joue pas par défaut (réglage thx_film), PCSX2 si. Banc : `SC3_THX_FILM=1` (branche bench du portage) le joue. A503 (build), A504 (portage seul jusqu'à 1100 avec les deux réglages) avant l'enregistrement de partie6.
- Durée des tests, mesurée sur les tests du matin : ≈ 1 min quand les passages du portage sont gardés (PCSX2 seul, depuis un point de reprise) ; ≈ 4 min quand le test ajoute une option de diagnostic (portage, passage 1 ≈ 1 min 30, passage 2 ≈ 1 min 40, PCSX2 ≈ 50 s). Les deux passages ne peuvent pas tourner en même temps tels quels (le passage 2 dépend des images du passage 1 : les appuis qui attendent PCSX2). Fait : un passage repris du portage va jusqu'à --until + 100 arrondi à 250 trames, pour que des tests proches partagent les mêmes passages.
- À faire ensuite (après partie6) : revérifier par un test court chacune des trois corrections destinées aux PR (portage 971c9c5, PR io.cpp, PR de l'arrondi) avec le banc corrigé.
- A503/A504 : avec `SC3_THX_FILM=1`, le film THX ne démarre toujours pas dans le portage (aucune ligne « [sc3:movies] … plays file 4 ») : le jeu ne le demande pas par le chemin attendu, à étudier. L'écran 0x1E se termine à l'appui (950 dans le portage, START de partie5 ; dans PCSX2, l'appui de 1043 a aussi coupé le film) : sa durée dépend de l'appui des deux côtés. Différence de structure à traiter au banc : le portage répond lui-même au lecteur Sofdec (mwPly), PCSX2 fait tourner celui du jeu ; leur mémoire de travail ne peut pas être la même. Enregistrement de partie6 lancé avec `SC3_NO_LOGO_SKIP=1` sans attendre le film.

## 26/12 — Films noirs et muets dans les enregistrements du banc (corrigé)

- Constat : en enregistrement (`port.py --record`) et dans tous les passages `port.py`, le film THX restait noir et muet, puis l'écran titre arrivait très tard. Le jeu normal lisait le film sans problème.
- Mesure (A514, A515, A517, A521) : dès le début du film (image 795 environ), le jeu n'avançait plus que d'une image par seconde, puis d'une toutes les deux secondes. Sans `PS2X_LOCKSTEP_HOLD` (A518), tout le démarrage passait en 2,6 s : le réglage en cause est l'attente d'affichage du banc.
- Cause : pendant un film, une image du jeu publie deux images (`ot::presentAlone` puis l'image du film, `setBackdrop`). La seconde attendait l'affichage de la première, et la fenêtre attendait, pour afficher, la fin de l'image du jeu. Chacun attendait l'autre jusqu'au délai d'une seconde.
- Correction (moteur, branche bench, commits 8f2cf72, 958f1a4, 93beaf1, b53549d) : l'attente ne porte que sur la première image publiée de chaque image du jeu, et seulement sur les images du jeu ; la fenêtre n'attend plus la fin d'une image pendant que le jeu attend l'affichage. Aucun effet sur la mémoire comparée.
- Vérification A525 : film affiché (captures 900, 1000, 1100), jeu à 58,5 images/s pendant le film, démarrage jusqu'à 1250 en 19 s (au lieu de 3 à 8 min). Les captures tombent sur les mêmes images qu'en A523.
- Effet secondaire : les passages du banc qui traversent le film sont plus rapides de plusieurs minutes.

## 26/12 — partie8 : premier BAS refusé par PCSX2 (cause : enregistrement sans les réglages du rejeu)

- A526 : appuis au même compte de logique jusqu'au menu des modes, puis le premier BAS pris par le portage, pas par PCSX2 ; PCSX2 sort de l'enregistrement (écran 0xb jamais atteint).
- Chaîne (A527, A528, 0x419444) : 0x614e68 est le numéro rendu par la fonction 0x418c60 (table 0x642308, 32 places de 0x6c octets, bitmap gp-0x7f90), pas le curseur ; pas de cause trouvée par là.
- Cause réelle : l'enregistrement (`port.py --record`) tournait sans les réglages du rejeu (PS2X_CD_TIMED, PS2X_CD_PCSX2_EXACT, PS2X_CD_RPC_S, PS2X_NO_NATIVE, PS2X_PAD_PCSX2, PS2X_PS2_IDS, SC3_NO_LOGO_SKIP). Écran 0x1e à l'image 732 à l'enregistrement, 943 dans le rejeu du portage : la CROIX faite sur l'écran titre (1076) tombait dans le film au rejeu et le coupait (35 images au lieu de 229), et les appuis suivants n'étaient plus au même endroit par rapport au menu de PCSX2.
- Correction (moteur, branche bench, 02596c2) : `port.py --record` met d'office les réglages du rejeu (RECORD_BENCH_ENV), `--env` les remplace au besoin. partie8 est à refaire (partie9).

## 26/12 — partie9 et graine du hasard

- partie9 : enregistrée avec les réglages du rejeu (`port.py --record` les met d'office). A532 : PCSX2 suit tout l'enregistrement, des logos jusqu'au début du combat (0x8 à 19039) ; le hasard différait au choix des personnages.
- La copie de l'état du hasard au premier appui (START) est retirée (`--random-give-start` la remet, à ne pas utiliser) : rien n'est donné à PCSX2 en cours de partie.
- Origine du hasard (code du jeu, 0x12d5dc-0x12d604) : la graine est la somme des deux compteurs de performance du processeur et du compteur de la minuterie 3, gardée sur 12 bits, passée à 0x154208 qui fait avancer les générateurs d'autant. C'est un temps depuis l'allumage : le portage (sans BIOS avant le jeu) ne peut pas avoir la même valeur que PCSX2. L'horloge de la console n'y est pour rien (A538/A539 : le hasard du portage est le même avec ou sans horloge qui avance ; le réglage PS2X_RTC_TICK a été retiré).
- Règle (validée) : la graine de l'enregistrement, celle que fabrique le portage au démarrage (mode déterministe, la même à chaque démarrage), est gardée à côté de l'enregistrement (`records/<nom>/seed.txt`) et donnée à PCSX2 à l'instruction qui la fabrique (patch `addiu a0, zero, graine` en 0x12d604). Ligne `seed 0x12d604 a0 0x154208` du state.txt ; côté portage, PS2X_SEED_LOG. Seule exception au choix B : la graine de l'enregistrement lui-même, au démarrage.
- A543 : graine de partie9 = 0xbd7 ; état du hasard (0x4b5c10, twister 0x5f9a98, TT800 0x5fa460, rand) identique des deux côtés aux images 100 et 600, sans rien donner d'autre.
- Films : l'intro dure 14 695 images dans PCSX2 contre 14 647 dans le portage, le THX 2223 contre 2174 : un retard presque constant (~48 images) au démarrage de chaque film dans PCSX2 (préparation du lecteur Sofdec : lecture de sa réserve sur le disque), pas une différence de rythme. À reproduire par une règle commune à tous les films, réservée au banc.

## 26/12 (soir) — reprise depuis un point de reprise

- A544 (graine donnée, complet) : le hasard est identique jusqu'au choix des personnages ; écart à l'appui 18969 (adversaire 0xc dans PCSX2, 0xd dans le portage), après un compteur d'animation du choix des personnages (0x47689c, écrit par 0x150610) en retard de 1 à 3 images dans PCSX2.
- A545 (repris d'un point de reprise) donnait un hasard différent dès 18726, A544 non : la reprise n'était pas fidèle.
- Portage : le lecteur de disque imité de PCSX2 (PS2X_CD_PCSX2_EXACT : secteur courant, secteurs en réserve, prochain secteur prêt) n'était pas dans les états ; un test repris le redémarrait au début du disque. Corrigé (moteur, ajouté aux états avec le réglage seulement). A551/A552 (complets) et A553 (repris) : mémoire du portage identique au bit à 18725.
- PCSX2 : deux tests complets identiques au bit, le test repris non (0x473e10, compteur de vsync du jeu, un de moins dès 18700). Cause dans le fork : la retenue du banc se faisait dans VSyncOnCPUThread, au milieu de VSyncStart ; un état sauvé pendant la retenue, rechargé, reprenait par la boucle d'événements sans la fin du début de vsync (interruption VBLANK). Corrigé (pcsx2-bench b027c4b) : retenue en fin de VSyncStart, manette relue après la retenue. Points de reprise invalidés (CP_VERSION 24). À vérifier : A554 (complet) contre A555 (repris), et la latence des appuis inchangée.
- `--full` garde maintenant son résultat pour `--auto-resume` (le test suivant refaisait un test complet).
- Le relevé de la graine reste dans le portage (sc3_bench.cpp) : le recompilateur fait des appels directs vers les fonctions du jeu, seules les adresses déclarées au moment de compiler peuvent être remplacées (emitter.cpp, isExternal) ; une ligne par jeu.

## 27/12 (nuit) — reprise fidèle côté PCSX2

- A554 (complet) contre A555 (repris) : toujours 0x473e10 un de moins dans le test repris, le même nombre d'écarts. Le code de `rcntUpdate_vSync` (Counters.cpp) passe le compteur de vsync en mode GSBLANK et ajoute l'erreur d'arrondi des lignes après le retour de VSyncStart : un état sauvé pendant la retenue, même en fin de VSyncStart, avait encore le mode « rendu » et refaisait le début de vsync une image plus tard. Corrigé (pcsx2-bench 88ba1c9) : retenue après ces deux lignes.
- A556 (complet) contre A557 (repris) : compteur de vsync et hasard identiques, 2 012 mots d'écart restants (ordre du tas, zone du noyau, pile, tampons du son). A558 = A557 et A559 = A556 au bit : chaque mode est reproductible, seule la reprise diffère.
- MTVU (fil séparé pour VU1, « saved states may not be stable » dans le journal de PCSX2) coupé sur tous les lancements du banc (`--mtvu` pour le remettre) : sans effet sur l'écart (A560/A561), gardé coupé.
- A562/A563 (relevés juste après la reprise) : mémoire identique au chargement, 85 mots d'écart une image plus tard, manettes identiques. Un chargement vide le code recompilé de PCSX2 (ClearCPUExecutionCaches) et recalcule ses compteurs (PostLoadPrep, UpdateVSyncRate) ; le test complet continuait après la sauvegarde avec son ancien code recompilé, découpé autrement.
- Corrigé côté banc (CP_VERSION 27, tous les jeux) : à chaque point de reprise, le test complet recharge aussitôt l'état qu'il vient de sauver et continue comme un test repris. A564 (complet) contre A565 (repris) : 0 écart à 18223, 18226, 18260 et 18400.
- A566 (complet) contre A567 (repris), au choix des personnages : 0 écart à 18700 et 18726 dans PCSX2, 0 dans le portage à 18725. La reprise est fidèle des deux côtés ; remontée automatique du compteur d'animation 0x47689c lancée (A568).

## 27/12 (nuit) — choix des personnages : la file de demandes et le tas

- A568 (`--cause-when 0x47689c@18871`) : 0x47689c n'est pas un compteur d'animation. La fonction 0x150568 prend une demande dans la file 0x4768a0 et lui donne un numéro tiré de 0x47689c (+1 par demande, 0x1506b8-0x1506c8) ; en mode 4 elle attend la fin de la demande avec un délai mesuré au compteur de cycles. Portage 47 demandes, PCSX2 34 sur le même passage.
- Étape suivante (writer 0x150610) : 0x150908 lit 0x476960 différent dans l'image 18701 (PCSX2 0x898350, portage 0x896410). 0x150908 construit un nom de fichier (0x150d00, sprintf 0x432ea0) puis appelle 0x3f2968 (ouverture de fichier newlib, structure FILE prise sur le tas) : l'adresse rendue diffère de 0x1f40.
- Étapes suivantes (auto puis passes complètes) : 0x476960 identique en fin d'image des deux côtés (valeur écrite puis relue dans l'image), la remontée s'arrête là.
- Mémoire à 18726 (A566, PCSX2 contre portage) : nombreux pointeurs du tas décalés (écart le plus fréquent 8112 octets) et blocs alloués dans un ordre différent (0x509fd8/0x50a010 échangés). Piste : les films. Le portage remplace Sofdec (sc3_movies : pas de décodeur, lecture du disque par le PC, création et destruction de Sofdec jamais atteintes) ; les allocations et les demandes au processeur d'entrées-sorties faites par Sofdec dans PCSX2 n'ont pas lieu dans le portage (lectures du disque : PCSX2 459-518, portage 35).
- Vérification en cours : mémoire avant et après le film THX (A569 : 900 et 3300) et après le film d'introduction (A570 : 3400 et 18000).
- A569/A570/A571 (mémoire PCSX2 contre portage à 900, 3300 et 18000) : l'ordre d'une liste du jeu (0x509f98-0x50a018, nœuds de 0x38 octets) est déjà différent à 900, avant le film THX. Les films ne sont donc pas la première cause.
- À 900 aussi : le tampon de manette du jeu 0x4733a4 vaut 0x7f7f7f7f dans PCSX2, 0x80808080 dans le portage. Les sticks au repos de la DualShock 2 de PCSX2 valent 0x7f (Pad::ANALOG_NEUTRAL_POSITION, PadTypes.h), ceux du moteur 0x80. Corrigé (moteur 7b2b34e, avec PS2X_PAD_PCSX2 seulement) : un stick au repos se lit 0x7f. CP_VERSION 28.
- Suite : A572 (relevés depuis le démarrage, 100 à 900, ancienne version) pour trouver la première image où la mémoire du jeu diffère, puis A573 (compilation) et A574 (mêmes relevés avec la correction).
- A574 : sticks au repos à 0x7f dans le portage (0x4733a4 = 0x7f7f7f7f à 99), comme PCSX2.
- A572 (mémoire 100 à 900, comparée dans les données du jeu 0x46c900-0x660000) : environ 1 250 mots diffèrent dès l'image 100. La plupart sont l'état interne des bibliothèques du SDK que le moteur remplace (zones à 0 dans le portage : files de la SIF, état de libpad, etc.) : une différence de construction, pas un écart de la logique du jeu. La liste 0x509f98 est identique jusqu'à 300 et diffère à partir de 430.
- Le premier écart d'événement relevé par le banc reste la première lecture du disque (secteur 579934, image 4 du portage) : +7 images d'écart avec les lectures précédentes. Les demandes de chargement, le tas et les films découlent sans doute du minutage du disque et du processeur d'entrées-sorties. Prochaine étape : lire le minutage du lecteur dans PCSX2 (CDVD) et dans le moteur (PS2X_CD_PCSX2_EXACT).
- A575 : remontée du choix des personnages refaite avec la correction de la manette.
- A575 (manette corrigée) : écritures de 0x47689c PCSX2 45, portage 47 (avant : 34 contre 47). Le premier changement décalé remonte à 18014 (avant : 18701) ; la valeur d'avant, posée à 694, introuvable dans PCSX2. Remontée relancée seule (0-cause-writer-150610-18014).
- A576 (événements du démarrage, jusqu'à 400) : première lecture du disque (secteur 579934) et première demande à l'IOP (fno 2) décalées de 7 et 11 images, puis des écarts de 1 à 2 images, et +22 images à la demande fno 32784 (image 273). Dans le moteur, sceSifRebootIop et sceSifLoadModule rendent la main tout de suite (runtime/libs/sif.cpp : « nothing is loaded ») ; dans PCSX2, le redémarrage de l'IOP et le chargement des modules depuis le disque prennent du temps. Piste pour une règle du banc valable pour tous les jeux : compter ce temps comme PCSX2.
- Remontée depuis 18014 : la demande n°30 (0x47689c 0x1d → 0x1e) part 2 images plus tard dans le portage que dans PCSX2, « le même calcul déphasé » : une question de minutage, pas de valeur. La remontée s'arrête là.
- Lecture des relevés à 18000 (fin du film d'introduction) : l'emplacement du lecteur de films du jeu (MwPlySlots, 0x54e714 en PAL) a son état (+4) à 2 (« en lecture ») dans PCSX2 et à 0 dans le portage. Le portage remplace Sofdec (sc3_movies.cpp : create, getStat…) sans jamais écrire cet état. Dans Sofdec (mwPlyGetStat, 0x3b3f90), l'état du lecteur est ce mot, affiné par l'état du décodeur : arrêt 0, préparation 1, lecture 2, fin 3.
- Piste pour la règle commune des films : tenir cet état comme Sofdec, avec la même durée de préparation et la même fin que dans PCSX2. A577 relève toutes les écritures de ce mot dans PCSX2 depuis le démarrage (`--cause-when 0x54e718@18000`) pour mesurer ces durées sur les deux films.
- A577 (écritures de l'état du lecteur, 0x54e718, dans PCSX2 ; numéros de vsync) : film THX créé à 1198, préparation (1) à 1199, lecture (2) à 1242, fin (3) à 3348, arrêt (0) à 3354 ; film d'introduction : préparation à 3632, lecture à 3675, fin à 18284, arrêt à 18290. Les deux films restent 43 images en préparation. Le portage démarre chaque film à l'image même de l'appel (THX : image 1008 du portage = vsync 1199 de PCSX2) : tout le retard des films (environ 43 images) vient de cette préparation.
- Sofdec (0x3b8308) passe en lecture quand l'état du décodeur (décodeur +0x48, lu par 0x3cc0d8) vaut 4 ou 6 : il dépend du remplissage du tampon par les lectures du disque. Règle visée, valable pour toutes les vidéos : le portage garde le film « en préparation » le temps que le disque minuté du moteur lise ce que Sofdec attend. A578 relève l'état du décodeur (0x1358be8) et les lectures du disque au début des deux films.
- A579/A580 (lectures du disque de PCSX2, nouvelle liste `pcsx2_cdreads.txt`) : Sofdec lit son tampon d'entrée, 512 secteurs depuis le début du film, en une lecture que le pilote découpe comme toutes les lectures du jeu (règle A323 du moteur : jusqu'au multiple de 16, puis 64). THX : 4 secteurs à 1202, puis des blocs de 64 de 1208 à 1229, 60 à 1233, prêt à 1242. Intro : 15 à 3635, des blocs de 64 de 3641 à 3663, 49 à 3666, prêt à 3675. Même départ (3 vsyncs après la mise en route), même fin (9 vsyncs après le début du dernier morceau).
- Règle écrite (réglage du banc `SC3_SOFDEC_PREP=1`, valable pour tous les films) :
  - Moteur (cd.cpp, `pcsx2DriveRead`) : une lecture faite pour une bibliothèque que le portage remplace passe par la copie du lecteur de PCSX2, comme les lectures du jeu, et déplace son état (position, lecture anticipée).
  - Portage (sc3_movies.cpp) : à la mise en route d'un film, état 1 (préparation) ; lecture des 512 premiers secteurs du film 3 vsyncs plus tard sur ce lecteur ; état 2 (lecture) 6 vsyncs après sa fin, l'horloge du film arrêtée jusque-là ; état 3 à la fin, 0 à l'arrêt, dans le mot d'état du lecteur (emplacement +4) comme Sofdec.
  - Ajouté aux réglages des enregistrements (port.py). CP_VERSION 29. Moteur fusionné avec la 0.7.105 avant ce changement.
- Vérification : A581 (compilation), A582 (écritures de l'état du lecteur des deux côtés, à comparer avec A577).
- A582 (compilation A581 avec la règle) : dans le portage, chaque film est prêt 43,3 vsyncs après sa mise en route (THX et intro ; PCSX2 : 43) ; l'état du lecteur vaut 2 des deux côtés à 18000. Les écrans qui suivent les films arrivent 43 images plus tard qu'avant. L'enregistrement partie9, fait sans cette préparation, n'est plus aligné après le film THX : un nouvel enregistrement (partie10) est nécessaire.
- Démarrage (lectures de PCSX2 d'A580) : vsyncs 9 à 86, le BIOS charge le programme (secteurs 1588648…) ; 89 à 147, le jeu redémarre l'IOP et charge ses modules (secteurs 16, 257, 260, puis 1767968…1768242) ; 151 : secteur 259 ; 156 : 299615 ; 163 : 579934. Dans le portage, 299615 et 579934 sont lus à l'image 4 : redémarrage et modules instantanés (sif.cpp). A583 relève les événements de PCSX2 au démarrage (nouveau fichier `pcsx2_events_boot.txt`) pour mesurer chaque étape.
- A583 (événements de PCSX2 au démarrage, `pcsx2_events_boot.txt`) : le jeu démarre à la vsync 87 ; il attend jusqu'à 114 sans appel système (redémarrage de l'IOP : lectures 89-106, l'image IOPRP 1768005-1768139), puis charge ses modules par appels à l'IOP (attentes de 3 à 4 vsyncs, 116-147 ; fichiers lus par blocs de 8 secteurs). Dans le portage tout cela prend 0 image (sif.cpp).
- Ce décalage du démarrage est absorbé par l'alignement du banc (le banc cale PCSX2 sur le portage aux écrans et aux appuis) : la première lecture (+7) et la première demande (+11) ne font que poser ce calage. Ce qui compte est la dérive ensuite : écart PCSX2/portage de 36 images à l'écran 0x1, 39 à 0x23, 44 au film THX. À étudier : d'où viennent ces 8 images de dérive pendant les écrans de démarrage (chargements de ces écrans).
- Dérive des écrans de démarrage (A583, lectures appariées) : l'écart PCSX2/portage passe de 159 vsyncs (lecture 579934) à 184 (594604, image 273 du portage) : environ +1 image par fichier chargé. Les durées des lectures elles-mêmes sont proches (579934 : 14 vsyncs dans PCSX2, 13,4 dans le portage) ; ce qui diffère est l'attente entre la fin d'une lecture et la demande suivante : 3 à 6 vsyncs dans PCSX2, 2,4 à 4,9 dans le portage. Le chargeur ne pose sa demande que quand sceCdSync(1) répond « libre » (mot 0x577ef4 remis à 0 par le rappel de fin venu de l'IOP, voir plus haut). A584 relève les écritures de ce mot dans PCSX2 au démarrage (`--cause-when 0x577ef4@280`) pour mesurer le délai entre la fin de lecture de l'IOP (« cdreaddone ») et ce rappel.
- A584 (écritures de 0x577ef4 dans PCSX2, en champs avec les événements) : le rappel de fin arrive dans le même champ que la fin de lecture de l'IOP (« cdreaddone ») ; pas de retard de ce côté. Mesure plus fine, lecture par lecture (départ → départ suivant, en champs) : PCSX2 17, 6, 4, 6, 5, 6, 5, 6, 9, 6, 9, 6 ; portage 16, 5, 3, 5, 4, 5, 4, 5, 8, 5, 8, 5. Les durées des lectures sont égales au centième de champ (579934 : 13,33 des deux côtés), chaque départ part à +0,08 champ des deux côtés ; seul l'intervalle « fin → départ suivant » a exactement un champ de plus dans PCSX2, à chaque fois.
- Hypothèse : la place, dans le champ, de l'interrogation sceCdSync(1) du chargeur (0x429944). Si PCSX2 interroge tôt dans le champ (avant la fin, à +0,05 à +0,4) et le portage plus tard (après), PCSX2 voit « libre » un champ plus tard. Pour la mesurer, la trace d'instructions du fork de PCSX2 note maintenant le compteur de cycles de l'EE (pcsx2-bench f621d75). A585 trace 0x429944-0x429970 au démarrage, à comparer aux appels sceCdSync du portage (événements « cdsync », avec cycles).
- A585 (trace de 0x429944 avec cycles) : PCSX2 interroge le lecteur au tout début du champ (+0,006 puis +0,08), le portage aussi (+0,002) : hypothèse de la place de l'interrogation écartée. Les deux voient la fin de lecture au même champ. L'image de plus est ensuite, entre « fin vue » et « demande suivante » : 5 champs dans PCSX2, 4 dans le portage. Pendant ce temps, PCSX2 montre de gros transferts SIF1 vers l'IOP (blocs de 512 mots, sans doute des données du son envoyées au processeur d'entrées-sorties) et des appels RPC dont le jeu attend la réponse (WaitSema après sceSifCallRpc) ; dans le portage ces services répondent dans l'appel même. Piste : le temps de réponse des services de l'IOP (son, fichiers) ; mesure à faire du délai envoi → réponse de chaque appel dans PCSX2, pour voir s'il suit une règle (taille transférée, service).
- A586 (événements SIF avec cycles) : les appels RPC du jeu vers l'IOP reçoivent leur réponse de 0,003 à 0,025 champ après l'envoi dans PCSX2 : ce n'est pas eux qui coûtent un champ entier. Le compteur d'images du jeu (0x473e08) et celui des vsyncs (0x473e10) avancent ensemble des deux côtés (relevés 100 à 600) : aucune image sautée, ni d'un côté ni de l'autre.
- Il reste à voir quelle étape du chargeur prend une image de plus. A587 relève les écritures de l'état de la demande de lecture (0x563da8-0x563dab, mot vu plus haut) des deux côtés jusqu'à l'image 60.
- A587 (état de la demande de lecture 0x563da8, des deux côtés) : même suite d'étapes (pose 0x4048a4, envoi 0x404a04, 2 en 0x40507c, 3 à la fin en 0x4050f0, effacement en 0x40496c), mêmes durées, sauf l'attente entre l'effacement et la pose suivante : 5 images dans PCSX2 (181 → 186), 4 dans le portage (21 → 25). La pose vient des chargeurs de fichiers du jeu (0x406ca8, 0x414f60, via 0x404870) : c'est leur logique qui attend une image de plus. À poursuivre plus tard ; cette dérive est rattrapée par le calage du banc aux écrans et n'a pas changé le hasard ni les menus jusqu'ici.
- Ordre décidé : la règle des films passe dans le moteur (pour tous les jeux Sofdec), puis vérification complète avec l'enregistrement partie10.
- Règle des films déplacée dans le moteur (pour tout portage qui répond lui-même à Sofdec) : `bozo::libs::sofdecReadyAt` et `sofdecPreparation` (cd.cpp), réglage `PS2X_SOFDEC_PREP=1` (l'ancien nom `SC3_SOFDEC_PREP` reste lu). Le portage n'y garde que ce qui touche à son lecteur : l'horloge du film arrêtée jusqu'au moment rendu par le moteur, et le mot d'état de Sofdec. La taille du tampon (512 secteurs) est un paramètre de la fonction : à lire, pour un autre jeu, dans les réglages que ce jeu donne à Sofdec. Vérification : A588 (compilation), A589 (films du portage jusqu'à 3500).
- Traces de la pose (A590-A596) : le banc fermait la trace de PCSX2 d'après les images du portage ; à cet endroit PCSX2 a environ 40 images de retard sur les instants du portage, la trace se fermait avant la fenêtre voulue (traces vides A590-A594, témoin A595). Corrigé (replay.py : fermée quand PCSX2 a passé sa fenêtre ; nouvelle option `--pcsx2-trace-frames`). A596 : une pose tracée à 444 (lecture 595543 à 445), appelée depuis 0x406cb0 (chargeur de fichiers, 0x406c20), lecteur libre (0x563da8 = 0). La dérive d'une image par fichier reste à expliquer dans ce chargeur ; elle est sans effet sur le hasard et les menus jusqu'ici.
- En attente : l'enregistrement partie10 (avec `PS2X_SOFDEC_PREP`), nécessaire pour tout ce qui suit le film THX (choix des personnages, combat).
- partie10 : film d'introduction coupé par un appui (CROSS à 4722), non retenu. partie11 (films entiers, un R1 à 1332 pendant le film THX, sans effet sur le film) devient l'enregistrement de référence. Graine du démarrage : 0xbd7.
- A597 (partie11, de bout en bout jusqu'au combat, `--until 19260 --events`) :
  - Écarts PCSX2/portage aux écrans (images) : 44 avant les films (0x1e : 987/943), 50 après le film THX (0x31 : 3210/3160), 50 à l'intro (0xc : 3451/3401), 55 après l'intro (0x6 : 18146/18091), puis 0x7 18348/18290, 0xb 18783/18725, 0x8 19276/19213. Avant la règle de préparation, chaque film ajoutait environ 49 images ; il n'en ajoute plus que 5 à 6.
  - Les 14 appuis sont pris ; aux 13 appuis des menus, l'état du hasard est le même des deux côtés (rien n'est donné à PCSX2). Carte mémoire identique en fin de test.
  - Menus : la logique des écrans 0x31 et 0x6 a 5 à 6 images d'écart avec le début de l'écran ; le compteur de demandes 0x47689c a une demande d'avance dans le portage par moments (29/30, 30/31…), de façon passagère. Cohérent avec les images de fin de film en trop.
  - Combat : premier écart à 19318 (bloc 0x4b9fc8 et 0x4d77e0 : 0xd dans PCSX2, 0xc dans le portage ; 0x4ba354, flottant), puis 13 mots à 0x4d7830-0x4d795c à chaque image.
  - Fin des films : THX dans le portage, 1051 images à 30/s, 2102 champs ; dans PCSX2 (A577), 2106 champs entre l'état 2 et l'état 3, puis 9 images jusqu'à l'écran suivant contre 7 dans le portage. Dans Sofdec (0x3b8660), l'état 3 est posé quand l'état du décodeur (0x3cc0d8) vaut 6 ; le portage termine à la dernière image montrée et au son vidé. A598 (changements de l'état du lecteur, avec l'adresse de chaque écriture ; `--cause-when` liste maintenant ces changements) et A599 (état du décodeur) mesurent cette fin dans PCSX2.
- Menu de pause absent pendant un enregistrement (fond et cadre, signalé) : A600 refait la partie11 avec les réglages du banc et prend des captures pendant la pause (22070, 22090, 22105) pour savoir si les réglages du banc en sont la cause.
- A598 (état du lecteur, 0x54e718, avec l'adresse de chaque écriture) : 1 à 1199 (0x3b2a18), 2 à 1242 (0x3b836c), 3 à 3348 (0x3b86f0, quand le décodeur vaut 6), 0 à 3354 (0x3b2d58). A599 (décodeur, 0x1358be8) : 4 à 1242, 6 à 3348. A601 (sous-état du décodeur, 0x1358bec) : 4 à 1242, 6 à 3348 (0x3c9ad0).
- A602/A603 (trace de PCSX2 du test de fin du décodeur, 0x3c9a00-0x3c9aa0) : l'horloge de Sofdec est celle du son, en échantillons joués (48 000 par seconde, 800,8 par champ). Elle vaut 0 aux vsyncs 1243 et 1244, 512 à 1245, puis avance de 800,8 par champ : elle part 2,36 champs après l'état « lecture ». À 3347 elle vaut 1 683 783 ; le film finit au champ suivant (3348), quand elle dépasse la longueur du son. Le temps de fin lu à 0x3c9a30 (35 826 000) n'est pas atteint : c'est la fin du son qui termine le film.
- Règle écrite (réglage `PS2X_SOFDEC_PREP`, tous les films) : moteur, `sofdecClockDelayFields()` (cd.cpp, 2,36 champs) ; portage (sc3_movies.cpp) : l'horloge du film part ce délai après l'état « lecture », et le film finit quand cette horloge dépasse la longueur de son son (échantillons décodés), au lieu d'attendre que le mélangeur ait pris le dernier échantillon. Le journal du portage donne pour chaque film son nombre de champs et d'échantillons. Le délai de 2,36 champs est mesuré dans PCSX2 ; sa cause (latence du pilote son de l'IOP) reste à lire dans le code. Moteur et portage fusionnés avec leurs dernières versions officielles avant ce changement. CP_VERSION 30. Vérification : A605 (compilation), A607 (partie11 jusqu'au combat).
- Menu de pause : A600 (partie11) et A604 (partie10, 6311) ne montraient pas de pause : ces appuis sur START passaient le ralenti du KO et la présentation du combat. A606 prend les captures aux pauses de partie10 (START 9799/9826 et 9910/9982).
- A605 compilé. A606 (partie10, réglages du banc) : 0x31 à 3165 dans le portage (avant 3160 ; PCSX2 3210) : l'écart après le film THX passe de 50 à 45 images (44 avant). Le journal du portage : THX 2111 champs depuis la mise en route, son 1 683 232 échantillons, moins que les 1 683 783 déjà joués par PCSX2 à 3347 : la fin du son était perdue (le décodeur et le rééchantillonneur gardaient leurs derniers échantillons). Corrigé (sc3_movies.cpp, vidage en fin de film) ; A608 compilé, A607 arrêté, A610 refait la comparaison complète.
- Menu de pause (A606, partie10, pause à 9799) : le menu est dessiné (lignes et bandeau d'aide) mais sans fond ni cadre, comme signalé, avec les réglages du banc (interface standard, `SC3_WIDE_2D=0`). A609 refait les mêmes captures avec l'interface moderne pour savoir si le défaut vient de l'interface standard.
- A609 (interface moderne, `SC3_WIDE_2D=1`) : menu de pause identique à l'interface standard, toujours sans fond ni cadre : le défaut ne vient pas de l'interface. A611 essaie l'affichage agrandi (`PS2X_RENDER_SCALE=2`, `PS2X_TEXTURE_UPSCALE=2x`, polices TTF).
- A611 (pause, rendu agrandi) : toujours sans fond ni cadre. A614 (sans `--skip 153ef0`), A615 (sans `PS2X_NO_NATIVE`), A616 (sans `PS2X_PAD_PCSX2`/`PS2X_PS2_IDS`) isolent le réglage en cause.
- A612 (partie11 complète, sans `--events`, 27 min) : dans le portage rejoué, 0x31 à 3165 (PCSX2 3210 : écart 45, 44 avant les films) et 0x6 à 18101 (PCSX2 18146 : 45) : le film d'introduction n'ajoute plus d'écart, le film THX en ajoute encore 1 image. Le son du THX décodé par le portage fait 1 683 232 échantillons (vidage de fin sans effet), PCSX2 en a joué plus de 1 683 783 avant la fin. A613 relève l'horloge de PCSX2 à la fin de l'intro pour comparer avec le son du portage (11 696 416). Les écrans « du portage » du rapport sont ceux de l'enregistrement, fait avec l'ancienne fin des films : un nouvel enregistrement sera nécessaire une fois cette dernière image réglée. Combat : mêmes écarts à 19318.
- Durée : l'option `--events` ajoutait deux passes (dont un fichier de 3 Go) et un blocage de 10 minutes (A597) ; retirée des vérifications complètes.
- A613 (horloge de PCSX2 à la fin de l'intro) : 11 696 194 à 18283 ; le film finit au champ suivant, quand l'horloge dépasse la longueur du son décodé par le portage (11 696 416) : la règle tient pour l'intro. Pour le THX, l'horloge a déjà dépassé le son du portage (1 683 232) à 3347 sans que le film finisse : le son du THX est plus long dans le jeu que ce que le décodeur du portage en tire (au moins 552 échantillons). A617/A618 notent la fréquence, le début et la durée du son tels que le décodeur les lit.
- Pause : A614 (sans `--skip 153ef0`) et A615 (sans `PS2X_NO_NATIVE`) sortent de la partie enregistrée (autres adversaires), donc sans conclusion ; A616 (sans `PS2X_PAD_PCSX2`/`PS2X_PS2_IDS`) : toujours sans fond ni cadre. Les greffons (dossier plugins) sont coupés en mode déterministe (sc3_window.cpp) ; aucun dossier plugins dans les installations. Il manque une image de référence (PCSX2 ou le jeu lancé normalement) du menu de pause.
- A618-A622 (son des films lu par le portage) : 48 kHz, 2 voies, début à 0 ; l'en-tête ADX (premier paquet de son) donne 1 683 209 échantillons pour le THX et 11 696 412 pour l'intro, comme le décodé (1 683 232 et 11 696 416). La longueur du son est donc la même des deux côtés : la fin d'un film dans PCSX2 arrive quand son horloge passe la longueur du son, mais le départ de cette horloge (2,36 champs mesurés sur le THX) donne la fin de l'intro au bon champ et celle du THX un champ trop tôt. A623 mesure le départ de l'horloge au début de l'intro : si ce délai varie d'un film à l'autre, il dépend du moment où l'IOP lance le son, à lire dans son code.
- A623 (horloge au début de l'intro) : lecture à 3675, 0 à 3676 et 3677, 512 à 3678, puis +800,8 par champ : le même départ que le THX (2,36 champs après l'état « lecture »). La fin d'un film n'est pas exactement « horloge ≥ longueur du son » : il faut une marge. THX (1 683 209 échantillons) : encore en lecture au 2105e champ, fini au 2106e ; intro (11 696 412) : encore en lecture au 14608e, fini au 14609e. Avec l'horloge du portage partant 2,36 champs après la lecture, une seule marge tient pour les deux films : entre 592 et 597 échantillons ; 594 retenu (moteur, `sofdecEndMarginSamples`). Le portage prend la longueur du son dans l'en-tête ADX. Origine probable : la fin de lecture du dernier tampon de son sur l'IOP, à lire dans son code. Vérification : A624 (compilation), A625 (écrans jusqu'au titre ; cible 0x31 à 3166 et 0x6 à 18102).
- A625 (marge 594) : 0x31 à 3166 (juste), 0x6 à 18103 (un champ trop tard). Avec l'horloge du portage, (champs − 2,36) × 800,8, le 2105e champ du THX est à longueur + 585,11 et le 14609e de l'intro à longueur + 585,31 : seule une marge entre les deux tient. A627 (marge 585,2) : 0x31 à 3166, 0xc à 3407, 0x6 à 18102 : les deux films finissent au même champ que dans PCSX2 (écart 44 avant et après chaque film). Cette marge, très étroite, montre que la règle n'est pas la vraie : la fin d'un film vient de la fin de lecture du son sur l'IOP (sa position lue une fois par champ, le dernier tampon), à lire dans son code et à reproduire à la place de cette marge (au planning).
- partie11 a été enregistrée avec l'ancienne fin des films : un nouvel enregistrement (partie12) est nécessaire pour la suite (menus, combat, menu de pause).
- partie12 (enregistrée avec la nouvelle fin des films ; films entiers, appuis R2 pendant l'intro) : écrans du portage 0x31 3166, 0xc 3407, 0x6 18102, 0x7 18568, 0xb 18926, 0x8 19410.
- A629 (partie12 jusqu'au combat, 33 min) : écart 44 avant et après les deux films (0x31 3210/3166, 0xc 3451/3407, 0x6 18146/18102). Logique des menus : +0 image sur 14 096 images comparées, -1 sur 341 (avant : +5 à +6 partout). Appuis tous pris, manette vue par le jeu avec les mêmes intervalles des deux côtés, carte mémoire identique. Restent : 0x7 et 0xb arrivent 47 images après PCSX2 au lieu de 44 (l'appui START du titre, à 18568, change l'écran à la même image dans le portage, 2 images après l'appui dans PCSX2) ; le compteur de demandes 0x47689c a une à deux demandes d'avance dans PCSX2 par moments, dès 18108 (début de l'écran titre) ; au combat, premier écart à 19520 (0x4b9fc8, 0x4d77e0…). A631 lance la remontée automatique sur 0x47689c à 18110.
- A628/A630 : pas de pause dans partie12 (les START passent la présentation, les ralentis et la victoire). Le menu de pause reste à capturer dans un enregistrement à venir.
- Fin des films, code de PCSX2 (SPU2) : le son joué « en continu » passe par l'AutoDMA, qui remplit la mémoire du son par blocs de 0x200 (512) échantillons (Dma.cpp, `AutoDMAReadBuffer`) : la première valeur de l'horloge de Sofdec (512, trois champs après la lecture) est un bloc entier. La marge de fin (585 échantillons) peut venir de ces blocs (le dernier bloc joué jusqu'au bout, plus le délai de la demande suivante). Le fork note maintenant chaque transfert AutoDMA et chaque arrêt de voix dans les événements (pcsx2-bench 5599035) ; A632 relève les événements de PCSX2 autour du film THX (voix lancées, lectures) pour voir comment le son est joué.
- A631 (remontée de 0x47689c à 18110, partie12) : à 18110 PCSX2 a déjà posé la demande n°30 (0x1e, vsync 18300), le portage non (0x1d). Le relevé des écritures de PCSX2 saute de 0x16 (vsync 457) à 0x1e (18300) : les écritures 0x17 à 0x1d manquent, alors que le compteur y est passé. La conclusion « valeur propre à PCSX2 » et l'étape suivante (0-cause-writer-150610-694) étaient donc fausses (étape annulée). Cause probable : les points de reprise rechargés pendant la partie (CP 27) font perdre la surveillance d'écriture de PCSX2. Corrigé (pine.py : la surveillance remise après chaque chargement d'état) ; A633 refait la remontée.
- A632 (événements de PCSX2 pendant le film THX, partie12) : aucune voix du SPU2 n'est lancée pour le film (key-on) : son son est envoyé en continu. Côté envois de l'EE vers l'IOP (SIF1), le film ajoute par champ deux messages de 400 octets, deux de 128 et des blocs de 512 octets (8 par champ au début, puis 4,25 en moyenne), de la vsync 1239 à 3346 ; le film finit à 3348, deux champs après le dernier envoi. A634 refait ce relevé avec la PCSX2 qui note aussi l'AutoDMA du SPU2 et les arrêts de voix (5599035, construite après le lancement d'A632).
- A633 : même trou dans le relevé. La vraie cause : la partie de PCSX2 reprend d'un point de reprise (image 3527 du portage) ; les écritures 0x17-0x1d, faites avant (image 694), sont dans l'état chargé, pas dans le relevé. Le banc concluait « jamais écrit » à tort. Corrigé : `--cause-when` fait maintenant partir PCSX2 du démarrage (`--full`). A635 refait la remontée ainsi.
- A634 (événements avec l'AutoDMA du SPU2) : le noyau 1 du SPU2 reçoit en continu, du démarrage à la fin, des blocs AutoDMA de 2048 octets (512 échantillons stéréo), 1,56 par champ en moyenne (800 échantillons par champ) ; rien ne change au début ni à la fin du film. Le son du film n'a donc ni voix ni flux à lui : il est mélangé sur l'IOP, par le pilote son du jeu, dans la sortie continue du jeu. Le délai de départ (2,36 champs, environ 1 890 échantillons) et la marge de fin (585 échantillons) sont ceux du tampon de ce mélangeur, pas une règle de PCSX2 : la vraie règle est dans le pilote son du jeu (module IOP chargé depuis le disque), à lire pour en faire une règle exacte. D'ici là, les valeurs mesurées restent, à vérifier sur un deuxième jeu Sofdec.
- A635 (remontée de 0x47689c depuis le démarrage) : relevé complet, 32 écritures dans PCSX2. A636 (`port.py --watch`) : la demande n°30 (0x1e) part à 18111 dans le portage, soit 9 images après l'écran titre (18102) ; dans PCSX2 à la vsync 18300, 7 images après le sien. Elle part donc 2 images plus tard dans le portage. A637 trace la fonction qui pose les demandes (0x150568-0x150968) des deux côtés pour trouver ce qu'elle attend de plus dans le portage.
- Planning ajouté (demande de Harry) : le banc trouvera seul, pour chaque jeu, les valeurs des films (délai de départ de l'horloge, marge de fin) : Sofdec reconnu à son code dans le programme du jeu, chaque film mesuré dans PCSX2 (état du lecteur, horloge, longueur du son lue dans le fichier), valeurs écrites dans les réglages du jeu et lues par le moteur ; un autre lecteur de films signalé.
- Contrôles du banc sur lui-même (demande de Harry : que la remontée serve aussi à rendre le banc fiable) : avant toute conclusion de `--cause-when`, le banc vérifie que l'historique de PCSX2 est complet. Un mot que le portage compte de un en un (un compteur) et dont l'historique de PCSX2 saute des valeurs est déclaré incomplet (« BENCH CHECK ») : aucune conclusion n'en est tirée, aucune étape n'est enchaînée, et le test est refait une fois depuis le démarrage (`--full --cause-recheck`) ; si l'historique saute encore, le banc le dit et c'est l'outil de surveillance de PCSX2 qui est à revoir. D'autres contrôles de ce genre seront ajoutés à chaque erreur du banc trouvée.
- A637 (fonction qui pose les demandes, 0x150568-0x150968, tracée des deux côtés à la demande n°30) : menus comparés image par image depuis 3527 : 13 259 images, curseurs identiques partout, logique à +0 sur 13 140 et -1 sur 119. La fonction lit deux mots déjà différents : 0x4768d0 (0x0088b510 dans PCSX2, 0x00889c10 dans le portage : une adresse du tas, 0x1900 octets plus bas dans le portage) et 0x4768f4 (0x00575790 / 0). Piste : une allocation du tas de taille différente plus tôt dans la partie. La chaîne a suivi 0x47689c, le compteur même qu'on lui demandait d'expliquer (lu puis réécrit par la fonction) : elle tournait en rond. Corrigé (replay.py : le mot pour lequel on suit un écrivain n'est plus suivi à nouveau, `--cause-word`) ; l'étape arrêtée ; A638 suit 0x4768d0 depuis le démarrage.
- A638 (0x4768d0 depuis le démarrage) : c'est l'adresse du tampon de chaque demande de chargement. Les deux côtés posent les mêmes adresses jusqu'à la 25e demande (88b510, 88da90…), puis la 26e diffère (PCSX2 0x88c190 à la vsync 765, portage 0x88c7d0 à 579), et la 30e aussi (PCSX2 0x88da90, portage 0x889c10). Les demandes se succèdent à des moments décalés, et les tampons libérés et repris changent avec. La chaîne a continué seule : 0x4768f4 (le drapeau « demande en cours » de la file) est remis à 0 par 0x150bb4 une image plus tôt dans le portage dès le 3e fichier du démarrage (image 22), et l'écart grandit d'une image par fichier (-1 à -6). Étape suivante : 0x150bb4 ne lit aucun mot différent et calcule comme PCSX2 : il tourne une image plus tôt. L'origine est la dérive des chargements du démarrage (une image de plus par fichier dans PCSX2, A583-A596), jugée sans effet jusqu'ici : elle ne l'est pas, elle décale les demandes et les tampons jusqu'à l'écran titre. A639 trace la file des demandes (0x150568-0x150c00) des deux côtés au démarrage, avec les cycles, pour voir à quel moment du champ elle voit la fin d'une lecture.
- A640 et code du moteur : au démarrage, la file des demandes du jeu (0x150568…) lit ses fichiers par sa bibliothèque C (fopen, fread, fclose), qui appelle sceOpen, sceRead, sceLseek, sceClose. Sur la PS2 ce sont des appels au serveur de fichiers de l'IOP (attente de la réponse, et pour sceRead la lecture du lecteur). Dans le moteur (cd.cpp, fsOpen/fsRead/fsClose) ils répondaient à l'instant, sans minutage. Durées entre l'ouverture et la fermeture des fichiers du démarrage : PCSX2 15, 3, 3, 3, 4, 3, 4 images ; portage 15, 2, 2, 2, 3, 2, 3 : une image de moins par fichier ; entre deux fichiers, les mêmes durées des deux côtés. C'est la dérive du démarrage. Règle écrite (moteur, réglage `PS2X_CD_FS_TIMED=1`, tous les jeux) : chaque appel de fichier attend la réponse comme une commande S du serveur CD (`PS2X_CD_RPC_S`), et sceRead la lecture de ses secteurs par la copie du lecteur de PCSX2 (`pcsx2DriveRead`, la tête du lecteur déplacée). Vérification : A641 (compilation), A642 (`port.py`, 0x4768f4 sur les 300 premières images, à comparer aux durées de PCSX2).
- A642 (`PS2X_CD_FS_TIMED=1`) : aucun changement (fichiers 15, 2, 2, 2, 3…) : SC3 n'appelle pas sceOpen/sceRead ; sa bibliothèque C passe par la couche de fichiers du jeu, qui lit par sceCdRead (déjà minuté comme PCSX2). La règle reste dans le moteur, en option, pour les jeux qui utilisent ces appels (non vérifiée sur un jeu). Trace de PCSX2 (A640) pour le 2e fichier : ouverture et demande de lecture à la vsync 179 (0x150aec), puis la file interroge l'état de la lecture (0x3f3be8) à chaque image : « en cours » à 180 et 181, « finie » à 182 (fermeture). Dans le portage, une seule réponse « en cours » (21) puis « finie » (22). La lecture du disque elle-même part à 180 (+0,08 champ) dans PCSX2 et dure 0,05 champ ; c'est donc le passage de la demande au lecteur, ou le retour de « finie » jusqu'à 0x3f3be8, qui prend une image de plus. À tracer : la couche de fichiers du jeu (0x3f3be8 et le pilote 0x404800-0x405200) image par image des deux côtés.
- A643/A644 (état du pilote CD du jeu, 0x563da8, des deux côtés) : fichier 1 : ouverture et pose dans la même image des deux côtés (PCSX2 163, portage 4). Fichier 2 : PCSX2 ouvre à 179 et appelle fread (0x150aec) à 179, mais la pose (0x404870, case libre depuis 177) ne vient qu'à 180 ; le portage ouvre et pose à 20. Fichiers suivants : même chose (portage : pose 25, 28, 33… à l'image de l'ouverture). L'image de plus est donc entre l'appel de fread et la pose de la demande au pilote : fread confie sans doute la lecture à un autre thread du jeu, qui la pose à son tour ; dans PCSX2 ce thread passe à l'image suivante, dans le portage dans la même image. Piste : l'ordre des threads dans l'image (priorités, réveil). A645 trace 0x404870 dans PCSX2 (son adresse de retour : quel code pose) et dans le portage.
- A646-A648 (trace du pilote CD et de la couche de fichiers dans PCSX2 ; deux essais coupés par la fin de la partie, corrigé : le banc prolonge maintenant `--until` pour la fenêtre d'une trace) : la pose de chaque fichier (0x404870 → 0x4048a8) est faite par la couche de fichiers 0x406c20, appelée par le répartiteur de périphériques 0x4032f8 (fonction « read » du périphérique, +0x20), aux vsyncs 163, 180, 186, 190. Au 2e fichier, fread est appelé à 179 mais 0x406c20 seulement à 180 : dans PCSX2, l'appel de lecture au périphérique ne part pas pendant fread, il part à l'image suivante (au premier contrôle d'état ?) ; dans le portage, la pose a lieu dans l'image même de fread. A649 trace toute la bibliothèque C et la couche de fichiers (0x3f3000-0x404000) des deux côtés pour voir la branche qui diffère.
- A649-A651 : la lecture d'un fichier est traitée par le service des flux de fichiers de la bibliothèque du jeu (0x3fc260 → boucle 0x3fc288 sur les flux → 0x3fbc58 → appel du périphérique → 0x406c20 → pose). Ce service est appelé par la mise à jour système de chaque image (0x413aec : 0x405318, 0x3fc308, service, 0x3f3760, service…). Dans PCSX2, à la vsync 179, le service tourne quatre fois (cycles 910 332 669 à 910 512 671) et la tâche des fichiers appelle fread après (910 524 620) : la lecture n'est prise qu'au service de l'image suivante (180). Dans le portage, à l'image 20, fread passe avant un appel du service, qui la prend dans la même image. Le code du jeu est le même : c'est l'ordre des deux threads du jeu dans l'image (la tâche des fichiers et celui de la mise à jour système) qui diffère. Le moteur note maintenant les threads qu'il fait tourner (`PS2X_THREAD_LOG`, avec priorité et point d'entrée) ; A652 (compilation), A653 (threads et lectures des images 17-22).
- A653-A655 : threads du jeu côté portage : 1 (principal, priorité 24), 3 (0x3f50c0, priorité 16) et 4 (0x3f51c8, priorité 18). La fonction 0x3f6250 (appelée par 0x3f6378) est appelée par le gestionnaire d'interruption du début de vblank (0x1503b0, installé par AddIntcHandler(2) en 0x150494). Elle incrémente le compteur 0x5573d8 et réveille les threads 3 et 4. Le thread 4 fait tourner les services (0x410440 → service des flux → pose de la lecture). Dans PCSX2, à la vsync 179 : début de vblank à 910 298 957, threads 3 et 4, puis le thread principal (services, fread à 910 524 754). Au début de vblank suivant (916 195 542), le thread 4 pose la lecture. L'ordre est le même dans le portage : fread, puis début de vblank, puis pose. Seule la numérotation des images diffère. PCSX2 compte ses images à la fin de vblank (Counters.cpp, VSyncEnd : g_FrameCount++), le portage à l'appel de fin d'image du jeu (frameBoundary). Le travail du thread principal entre le début et la fin de vblank tombe donc dans l'image N côté PCSX2 et dans l'image N+1 côté portage, alors que celui des threads réveillés au début de vblank tombe dans la même image. Cela explique les durées ouverture → fermeture 3 → 2. Les journaux du moteur donnent maintenant aussi le compte des fins de vblank (`vsync N`), comme PCSX2. A657 (compilation), A658 (drapeau 0x4768f4), A659 (pose 0x563da8) vérifient sur ce compte.
- A658-A659 (compte des fins de vblank) : l'écart n'est pas qu'une question de numérotation. Rapporté aux débuts de vblank (appels de 0x3f6250, compteur 0x5573d8), PCSX2 et le portage ont le même ordre jusqu'à la pose : ouverture par le thread principal après le début de vblank k, pose par le thread 4 après le début de vblank k+1. La fin de la lecture diffère : dans le portage, l'état 3 (0x4050f0, lecture finie) et la fermeture (0x150bb4) arrivent après le début de vblank k+2 ; dans PCSX2, la fermeture arrive après le début de vblank k+3 (928 313 046, contre 927 991 787 pour ce début de vblank). La lecture du disque se termine donc une vblank plus tard dans PCSX2, pour chaque fichier (3 contre 2, 4 contre 3). A660 (portage) et A661 (PCSX2, `--events`) relèvent les lectures du disque (début, fin, cycles) pour comparer le modèle du lecteur à PCSX2.
- A660-A661 (lectures du disque) : le lecteur est juste. Pour la lecture posée à la vsync 180, PCSX2 la commence 57 700 cycles IOP après le début de vblank et la finit à 0,13 vblank ; le portage aussi (0,13). Les données arrivent à 916 998 201 et la réponse RPC à 917 062 692. L'écart est côté EE, dans le programme du jeu. Au début de vblank 181, le thread 4 appelle sceCdSync(1) (fini), puis sceCdGetError (commande S, bloquante : WaitSema 0xc, réponse 483 000 cycles plus tard, à 922 608 852), puis écrit l'état 3. Le thread principal ne fait le tour de chargement (appels 0x3f4dcc) qu'aux vblanks 178, 179 (jusqu'à fread) et 182 : rien à 180 et 181, à part une RPC (0x1fff9d0, sema 0xd) à 922 219 016. Il ne voit donc l'état 3 qu'à 182. Dans le portage, le thread principal refait son tour à chaque image : sceGsSyncV, natif, rend la main au début de vblank suivant, et l'image est complétée à une vblank. À voir : ce que fait le thread principal de PCSX2 entre 910 533 000 et 928 172 000 (aucun appel système). A662-A664 relèvent les entrées de sceGsSyncV (0x425370), sceGsSyncPath (0x425408) et sceDmaSync (0x425048) dans PCSX2.
- A662-A669 : dans PCSX2, sceGsSyncV et sceDmaSync ne sont pas appelés au démarrage. sceGsSyncPath est appelé une fois par vblank (début de vblank + 0,15 à 0,19 million de cycles), et la tâche des fichiers 0x150808 aussi, à chaque vblank (+0,185 à +0,228 million). Dans le portage (A669, threads avec cycles), le thread principal reprend à la vblank dans son attente (0x12e710). Juste après, il arrive à la fin d'image du jeu (sa lecture des lignes écoulées depuis la vblank, `elapsedLines` → `endOfFrame`). Là, le portage remplit l'image jusqu'à une trame entière : le complément PAL dans sc3_frame.cpp, puis `framePeriodCycles` dans l'hôte. La tâche des fichiers passe donc juste avant la vblank suivante au lieu de 0,2 trame après celle-ci. Pendant le blocage de sceGsGetError (commande S, 426 000 cycles), le thread principal de PCSX2 fait sa tâche (il ne voit pas encore la fin) ; celui du portage n'y arrive qu'après, et voit la fin une vblank plus tôt. Règle (moteur et portage, `PS2X_FRAME_PAD_PCSX2=1`) : une fin d'image ne remplit la trame que si aucune vblank n'a commencé depuis la fin d'image précédente. Un jeu qui a attendu sa vblank y a déjà passé la trame ; sur PS2, rien n'attend à la fin d'image elle-même. A670 (compilation), A671 (drapeau 0x4768f4 sur 120 images avec la règle).
- A671-A672 : la règle `PS2X_FRAME_PAD_PCSX2` ne change rien (durées 15,2,2,2,3), elle est retirée. L'image du portage dure naturellement une trame, de fin d'image à fin d'image : aucun remplissage n'était en jeu. Ce qui retient le thread principal est la boucle de budget du jeu (0x12e710-0x12e80c). Elle attend que l'horloge d'image (0x12d0f0, des pas de 512 cycles relancés par 0x10e918 à chaque image) atteigne 94 % du budget (0x473e06 × 94 / 100), en lisant les lignes (0x148180). Le thread principal du portage est encore dans cette boucle au début de vblank et n'en sort qu'après 0,45 trame ; celui de PCSX2 fait sa tâche des fichiers 0,2 trame après le début de vblank. A673 (PCSX2, relances de l'horloge d'image 0x10e918 depuis le démarrage) et A674 (portage, `SC3_CLOCK_LOG`) comparent le moment des relances par rapport aux vblanks, pour trouver où le portage prend du retard.
- A676-A679 (boucle de budget) : dans PCSX2, le jeu remet son horloge d'image à zéro à peu près au début de vblank. Il entre dans la boucle de budget 0,28 à 0,44 million de cycles après et en sort 0,35 million avant la vblank suivante (94 % du budget). Dans le portage, la remise à zéro (0x12ee1c) arrive 0,527 million de cycles après le début de vblank, et l'entrée dans la boucle 0,866 million après. Cause : avant de remettre l'horloge à zéro, le jeu attend que les lignes comptées depuis sa marque de vblank (0x148180 : T3 moins la marque +0x100, recopiée de +0x102) atteignent une cible. La marque +0x102 est posée par le rappel sync-V du jeu (0x12cf40, installé par sceGsSyncVCallback en 0x13c524), qui lit T3. Sur PS2, libgraph appelle ce rappel au début de vblank. Le moteur l'appelait à la fin d'image du portage, faute de `syncVCallbackAtVblank()` pour SC3, soit 0,5 trame après la vblank : la marque était posée trop tard et tout le reste suivait. Règle (moteur, `PS2X_SYNCV_AT_VBLANK=1`) : le rappel sync-V au début de chaque vblank, comme libgraph. A680 (compilation), A681 (drapeau 0x4768f4 et horloge, 120 images).
- A681 (rappel sync-V au début de vblank) : durées ouverture → fermeture 16,3,3,3,4,3,4 (PCSX2 15,3,3,3,4,3,4 ; avant 15,2,2,2,3,2,3). La remise à zéro de l'horloge d'image tombe 21 000 cycles avant le début de vblank (PCSX2 : 25 000 à 40 000). Reste la première durée (16 contre 15). A682 : comparaison complète partie12 avec `PS2X_SYNCV_AT_VBLANK=1`. Les réglages qui imitent PCSX2 restent des options du banc, et les optimisations par défaut du portage (chargements plus rapides, etc.) ne sont pas retirées.
- A682 (comparaison complète, rappel sync-V au début de vblank) : mêmes résultats qu'A629. Écrans aux mêmes trames (0x31 3166/3210, 0xc 3407/3451, 0x6 18102/18146, 0x7 18568/18615, 0xb 18926/18973, 0x8 19410/19462) ; logique des menus +0 sur 14 096 trames, −1 sur 341 ; au START du titre, le compteur de demandes 0x47689c vaut toujours 35 côté PCSX2 et 33 côté portage. La correction a remis les durées de lecture du démarrage d'aplomb, mais la demande n°30 garde une autre cause, à remonter à nouveau avec la règle active.
- Vidéos, vraie règle de fin (A683) : le disque porte les modules IOP CRI_ADXI.IRX (CRI ADX Driver 9.44 du 28/02/2005 : IOPRNA, PSM, PSMOUT, DTX, SJ), SDRDRV.IRX, LIBSD.IRX et NUSOUND.IRX ; ils sont copiés dans runs/sc3_pal/disc/ par `probe.py --disc-files .IRX`. Le son des films passe par le PSM d'ADXI : PSMOUT sort le PCM par sceSdBlockTrans (AutoDMA du cœur 1, des blocs de 2 048 octets = 512 échantillons stéréo) et renvoie à l'EE, par DTX, les échantillons sortis. Sofdec lit son horloge par 0x3cd040 (0x3c99fc → 0x3c9a18). Hypothèse à vérifier : l'horloge vue par l'EE avance par blocs de 512 et la fin vient quand les blocs sortis couvrent la longueur ADX plus un bloc. Elle tient avec les deux films (décalage du début entre 2,14 et 2,17 trames, compatible avec la première valeur 512 à la 3e trame) ; la marge 585,2 n'en serait que l'approximation continue. A684 (fin du THX) et A685 (début du THX) relèvent dans PCSX2 les blocs AutoDMA (`--events`) et chaque lecture de l'horloge (0x3c9a18) pour fixer la règle, avant de lire le code d'ADXI qui la confirme.
- A684 (PCSX2, `--events`) : l'AutoDMA du cœur 1 tourne sans arrêt depuis la vsync 162. Ses blocs (2 048 octets = 512 échantillons stéréo) partent tous les 393 216 cycles IOP (512 × 768, 48 kHz), au cycle IOP ≡ 199 987 modulo 393 216. Les vsync de PCSX2 sont espacées de 615 015 cycles IOP (59,94 Hz), d'où les 800,8 échantillons par trame des films. Banc : la passe d'événements du portage (`--events`) avec `PS2X_EVENT_LOG=1` notait chaque envoi de texture et chaque appel noyau, soit 240 000 lignes avant l'image 1271 du film THX, et le portage tombait à une image par seconde (A684 arrêté). Elle passe maintenant `PS2X_EVENT_LOG=cd`, ne garde que les lectures du disque et les demandes à l'IOP qu'elle compare, et le portage tourne à sa vitesse. Autre erreur du banc : `--pcsx2-trace …@N` prend une image du portage, pas une vsync de PCSX2. A684 visait la vsync 3488 au lieu de 3348, d'où une trace vide. A686 (fin du THX, image du portage 3148) et A687 (début, 1048) relèvent chaque lecture de l'horloge Sofdec (0x3c9a18), pour la caler sur les blocs AutoDMA.
- A685-A687 (horloge Sofdec dans PCSX2, lue en 0x3c9a18) : l'horloge est continue, pas découpée en blocs de 512. Elle vaut (vsync_k − t0) / 768 à quelques échantillons près, avec t0 ≈ 806 912 000 cycles IOP, soit 2,36 trames après l'état « en lecture » du THX (vsync 1242). Seule la première valeur (512 à la vsync 1245) tombe juste sur un bloc. Elle ne change qu'une fois par trame. Au THX, elle passe la longueur ADX (1 683 209) à la vsync 3347 (L + 574 ; L − 228 à 3346), et la fin (état 3) tombe à 3348. Avec la grille des blocs AutoDMA (393 216 cycles IOP, phase 199 987) : la fin des données du THX tombe dans le bloc qui finit à 2 099 973 427, avant la vsync 3347, et le bloc suivant finit à 2 100 366 643, entre 3347 et 3348. La règle « fin vue à la première vsync après la fin du bloc qui suit celui des dernières données » donne 3348 pour le THX, mais 18285 pour l'intro au lieu de 18284 (t0 de l'intro extrapolé). A688 relève l'horloge à la fin de l'intro pour mesurer son t0 et trancher.
- A690 (fin de l'intro, `--pcsx2-trace …@v18270`) : dernière lecture de l'horloge à la vsync 18283, à L − 218 ; la fin tombe à 18284, sans que l'horloge ait jamais passé la longueur. Le THX, lui, lit encore L + 574 à 3347 avant de finir à 3348. Aucune règle sur l'horloge seule ne tient pour les deux films. La règle qui tient vient du pilote son d'ADXI (PSM → AutoDMA du cœur 1) :
  - les blocs (512 échantillons, 393 216 cycles IOP) partent d'une grille fixe, posée par la demande 0x40c du jeu au pilote (serveur 0x90000200) : premier bloc 31 850 cycles IOP plus tard, deuxième 166 189 après, puis tous les 393 216 (199 987 modulo 393 216) ;
  - le son d'un film s'entend à partir de 1 461 700 cycles IOP après le début de vblank de son état « en lecture » (1 461 231 mesurés au THX, 1 462 128 à l'intro) ;
  - le pilote remplit chaque bloc un bloc à l'avance. La fin est le premier bloc de la grille dont le remplissage trouve le dernier échantillon déjà donné (entendu + 512 ≥ longueur ADX). Sofdec la voit au début de vblank suivant, et le film finit à la trame d'après.
  Résultat : 2106 trames après l'état « en lecture » pour le THX et 14 609 pour l'intro, les valeurs de PCSX2. Les deux films ne tiennent ensemble que pour une avance du remplissage comprise entre 262 et 564 échantillons, et 512 (un bloc) est la valeur physique. Moteur : `sofdecNoteSoundStart` (sif.cpp, à la demande 0x40c) et `sofdecEndTicks` (cd.cpp). Portage : sc3_movies.cpp relève le début de vblank de l'état « en lecture » et finit le film à la trame calculée. La marge de 585,2 ne sert plus qu'en secours, si la grille n'est pas posée. A691 (compilation), A692 (portage jusqu'à 18200 : journal « last block seen », attendu 2106 et 14 609).
- A692-A700 (règle de fin des films dans le portage) : l'intro finit à 14 609 trames, comme PCSX2 ; le THX à 2105 au lieu de 2106. La règle n'est pas en cause, c'est le temps du démarrage : le portage met 701 664 586 cycles IOP entre la demande 0x40c et l'état « en lecture » du THX, PCSX2 704 591 451, soit environ 4 trames de moins. Le dernier bloc du THX tombe à 532 172 cycles dans sa trame au lieu de 582 743, alors que la marge de PCSX2 n'est que de 32 000. Les lectures du disque du démarrage (A696, A699) le montrent : l'écart entre les vsync de PCSX2 et celles du portage passe de 153 à 157-159 entre les vsync 10 et 169 du portage, une trame de plus à chaque paire « lecture d'un secteur, puis du fichier » (741 524 : 9 trames dans PCSX2, 8 dans le portage). Cause, mesurée sur cette paire : PCSX2 lance le lecteur 69 000 à 70 000 cycles IOP après la vblank, le portage 57 000. La première lecture finit donc avant le sceCdSync du thread 4 dans le portage, et après dans PCSX2. Ce délai de l'IOP varie dans PCSX2, sur 120 lectures, entre 50 800 et 74 000 cycles : des paliers vers 50 800, 57 500 et 64 200, plus environ 12 000 quand un bloc AutoDMA du son tombe juste après la vblank. C'est le travail propre de l'IOP après chaque vblank (son, manette, autres demandes RPC servies avant), que le portage ne fait pas tourner. Un modèle à fenêtre fixe (`PS2X_CD_RPC_S_IOP`, réponses S après 60 000 cycles IOP) ne règle pas la dérive : il n'est pas retenu. La vraie correction est de reproduire le temps de l'IOP : faire tourner ses modules (le moteur sait déjà compiler des modules IOP de son, `native/compiled_libraries`), ou un modèle de son ordonnanceur mesuré sur PCSX2 (journal des événements IOP à ajouter au fork). Les mêmes dérives de chargement touchent les menus (demande n°30 : 35 contre 33 au START du titre).
- A702-A703 (IOP de PCSX2 échantillonné entre chaque vblank et le lancement du lecteur, avec la liste de ses modules) : après chaque vblank, l'IOP fait tourner padman, sio2man, NU_SOUND et le SIF ; cdvd_driver ne lance le lecteur qu'à la fin de ce travail, vers 57 600 cycles IOP après le début de vblank (57 300 à 58 700 mesurés). Aux vsync 186 et 218, un bloc du pilote ADX (grille de 393 216 cycles IOP) tombe 4 600 cycles après la vblank : son thread tourne vers +18 000 (environ 5 000 cycles), puis à nouveau vers +58 000 avant le lecteur, qui ne part qu'à +69 600 et +69 100, soit environ 11 800 de plus. Les trames PAL de PCSX2 font 737 280 cycles IOP. Règle (moteur, `PS2X_CD_IOP_MOMENT=1`) : le lecteur part à la fin du travail de vblank de l'IOP (+57 600), 11 800 plus tard si un bloc ADX tombe dans les 50 000 premiers cycles, et tout de suite si la lecture est demandée après ce travail. Banc : la passe d'événements compare maintenant seule, lecture par lecture, le moment de départ du lecteur après la vblank des deux côtés (lignes `MOMENT:`, fichier `cdread_moments.txt`) ; `--pcsx2-watch` et `--pcsx2-watch-read` acceptent plusieurs plages séparées par des virgules, en une seule passe de PCSX2. A704 (portage jusqu'à 3200 avec la règle : durées des lectures du démarrage, fin du THX attendue à 2106), A705 (comparaison complète avec la règle et `--events`).
- A704-A725 (démarrage, temps de l'IOP) :
  - les tests du banc ne recompilent pas le portage : A704 et A705 ont tourné sans la règle (A705 arrêté). Chaque changement du moteur passe maintenant par `build.py --quiet` en file avant ses tests ;
  - dans PCSX2, la recherche de FLISTD.TXT (sceCdSearchFile, vsync 150) lit le secteur 259 du répertoire racine depuis 1 768 005, là où le chargeur de l'IOP vient de lire CRI_ADXI.IRX, soit un déplacement de 5 trames. Le portage répondait sans lire le disque et démarrait les modules sans les lire : son démarrage avait environ 4 trames d'avance. Règles (moteur, options du banc) : `PS2X_CD_SEARCH_TIMED=1`, la recherche lit son secteur de répertoire par le lecteur de PCSX2 (le cache de cdvdman gardé, vitesse 0x83) ; `PS2X_CD_MODULE_TIMED=1`, un module chargé depuis `cdrom0:` est lu par le lecteur en morceaux de 8 secteurs, 15 625 cycles IOP entre deux (relevés de PCSX2). Avec les deux, la recherche dure 5,00 trames comme dans PCSX2, et les lectures du démarrage tombent dans les mêmes trames que PCSX2, comptées depuis la demande 0x40c ;
  - correction du moteur : un appel bloqué pour un temps (`blockForCycles`) reprenait avec 0 au lieu de sa propre réponse. La recherche « échouait », et le jeu sautait la lecture de FLISTD.TXT. Il reprend maintenant avec sa réponse. Les commandes S (`withRpc`) gardent le 0 d'avant : à revoir à part ;
  - reste au démarrage : la demande 0x40c au pilote ADX tombe 46 800 cycles IOP après la vblank dans le portage, contre 149 700 dans PCSX2. La grille ADX, et donc les blocs qui retardent le lecteur, en dépendent. Cause : la RPC sid 0x81000201 fno 0 (4096 octets) obtient sa réponse tout de suite dans le portage, environ 49 000 cycles IOP plus tard dans PCSX2. À modéliser : le temps de réponse des RPC de l'IOP (règle globale). A726 : comparaison complète avec toutes ces règles et `--events`.
- Règles du banc (29/12) :
  1. **Aucun chiffre réglé à la main.** Chaque valeur est déduite du code (portage, moteur, PCSX2) ou mesurée seule par le banc, et sa source est notée ici. Les valeurs du temps de l'IOP posées cette nuit (57 600, 11 800, 50 000, 5 000 cycles IOP) seront relevées par le banc sur PCSX2 pour chaque jeu.
  2. **Non-régression.** Une règle validée sur un enregistrement est rejouée sur les autres (partie5, partie10, partie11) avant d'être retenue.
  3. **Le portage testé est toujours à jour.** `built_from.ini` porte le commit du moteur (`engine_commit`) en plus de celui du portage. `port.py` et `replay.py` (une fois par comparaison, `--check-build`) comparent ces commits aux dernières versions des branches (`[build] sources` du fichier du jeu, `git ls-remote`). Si le jeu installé est en retard, ils le recompilent (`build.py --quiet`), et refusent de tester s'il l'est encore.
  4. **Un portage déterministe.** Deux passages identiques doivent donner les mêmes images. Les captures par trame étaient nommées d'après les trames finies au moment de l'affichage : une image publiée avant la fin de sa trame sortait sous le numéro voisin (A705, trame 22230). Chaque image porte maintenant le numéro de sa propre trame, posé quand elle est publiée (moteur : `Renderer::waitedPictureFrame`), et les captures prennent ce numéro (ligne `[bench] capture: …` quand les deux diffèrent). Un écart entre passages est signalé comme « NOT DETERMINISTIC, to trace », et non plus mis sur le compte de la capture.
  5. **Toute remontée faite à la main enrichit la remontée automatique** (ajoutée le 29/12). Chaque fois qu'une étape de remontée d'un écart est faite à la main (un relevé, une trace, une comparaison), elle est ajoutée aussitôt à la remontée automatique, avec les relevés du moteur ou de PCSX2 qu'il a fallu créer : le même type d'écart doit ensuite être remonté sans intervention. Premier cas : les étapes d'A748-A750 (qui écrit le mot, dans quel contexte, les interruptions des deux côtés) sont devenues l'enchaînement des écarts de moment.
  6. **Aucune tolérance.** Aucun seuil ni aucune exclusion ne fait taire un écart. Ce qui diffère par construction (la mémoire du noyau du BIOS, les mots patchés des sauts) est compté à part et dit dans le résultat, jamais ignoré en silence.
- Valeurs de l'IOP mesurées par le banc (29/12, règle 1) : plus aucun chiffre en dur dans le moteur pour ces règles. `replay.py` (`measure_iop`) les relève dans les journaux d'événements de PCSX2 des parties du jeu (jusqu'aux 20 derniers, mis en commun) :
  - la demande de lecture du jeu, reconnue seule : l'appel RPC suivi d'une seule lecture (l'appel du chargeur de modules en déclenche plusieurs) et qui revient avec le travail de vblank ;
  - `PS2X_CD_IOP_WORK` : la médiane du départ du lecteur après la vblank, pour les lectures demandées tôt et sans bloc ADX avant (57 638 cycles IOP) ;
  - `PS2X_CD_IOP_ADX` : le surplus médian quand un bloc ADX tombe dans ce travail (11 742) ;
  - `PS2X_CD_IOP_CALL` : la médiane du délai entre la demande et le départ du lecteur, quand l'IOP est libre ;
  - `PS2X_CD_MODULE_PIECE` et `PS2X_CD_MODULE_GAP` : la longueur la plus fréquente des lectures qui se suivent sur le disque (8 secteurs) et l'écart médian entre la fin de l'une et le départ de la suivante (12 964).
  Le résultat est gardé dans `runs/<jeu>/iop_timing.txt`, avec sa source et le nombre d'échantillons. `replay.py` et `port.py` le passent au portage. Sans valeur mesurée, le moteur laisse ces règles éteintes et le dit (`the IOP's timing not measured`). La fenêtre où un bloc ADX retarde le lecteur n'est plus un chiffre : c'est la durée du travail elle-même. La réponse d'une recherche arrivée pendant ce travail vient à sa fin, moins le délai d'une demande.
- A729 (IOP de PCSX2 échantillonné aux vsync 149-152) : pendant les 46 700 cycles IOP que met la demande 0x81000201 fno 0 (4096 octets, mode NOWAIT, l'EE attend sa fin), l'IOP tourne surtout dans LIBSD (`Sound_Device_Library`, 34 échantillons de 512 cycles), puis dans NU_SOUND et la copie mémoire (`System_C_lib`). C'est l'initialisation des voix du SPU2 : écritures de registres et attentes de leur état. Dans le portage, LIBSD est natif, sans matériel, et ces attentes ne coûtent rien : le module compilé ne compte que 4 870 cycles. Règle à construire (globale, mesurée) : le coût en cycles IOP de chaque fonction native de LIBSD, relevé par le banc sur l'échantillonnage de PCSX2 et compté dans l'horloge des modules compilés. Un appel NOWAIT reste occupé (sceSifCheckStatRpc) tant que son serveur n'a pas fini.
- A730 (mesure sur 4 journaux, dont des parties complètes) : sur 1 525 lectures, le travail de vblank avant le lecteur vaut 83 706 cycles IOP en médiane, contre 57 638 au démarrage seul ; et 22 135 de plus avec un bloc ADX, contre 11 742. Le travail de l'IOP après chaque vblank dépend donc de la phase du jeu (sons, flux en cours) : une valeur unique, même mesurée, est fausse. Ce n'est pas une constante à mesurer, mais le travail des modules eux-mêmes : la manette, NU_SOUND et LIBSD avec leur coût mesuré sur PCSX2 (voir A729). La mesure des morceaux du chargeur de modules ne prend plus que les lectures faites sous un même appel du chargeur (les morceaux de 64 secteurs des longues lectures du jeu s'y mêlaient). `iop_timing.txt` est remis à mesurer. A731 : partie5 avec les réglages de base, référence pour la non-régression.
- A730 (comparaison complète avec toutes les règles et les valeurs mesurées) :
  - les deux passages du portage donnent 77 images sur 77 identiques au bit près (captures nommées par leur propre trame) ;
  - les écrans, les menus (−1 sur 341 trames) et le compteur 0x47689c sont inchangés ;
  - dans la passe d'événements, le THX finit à 2106 et l'intro à 14 609, mais c'est un hasard : le portage lance ses lectures du démarrage à vb+83 705 (la médiane de parties entières), PCSX2 à vb+57 600, et à +69 000 aux vsync 187 et 219.
  - Erreur du banc : la comparaison des moments ne cherchait la lecture correspondante de PCSX2 que dans les 64 suivantes. Les 4 000 lectures du démarrage de PCSX2 la cachaient (0 appariée). Corrigé.
- Durées des demandes à l'IOP dans PCSX2 (de l'envoi à la réponse reçue par l'EE, partie12) : la mise à jour du son de chaque trame (fno 1, 4096 octets, serveur 0x81000201) prend 17 777 cycles IOP en médiane (58 mesures). Le module compilé du portage compte environ 3 800 cycles pour la même demande. La lecture du disque (fno 4) prend 50 401 cycles. L'écart vient du coût de LIBSD (registres du SPU2 et attentes) et du travail de vblank, que le portage ne compte pas. Prochaine étape : compter ces coûts dans l'horloge des modules compilés, mesurés par fonction dans PCSX2, plutôt qu'une valeur par demande (ces durées varient avec la phase du jeu).
- Non-régression : il n'y a pas d'enregistrement partie5 sur le banc (seulement partie9 à partie12). A732 : partie10 avec les réglages de base, comme référence.
- Planning (29/12, matin) :
  1. Remontée des causes de moment branchée sur la remontée automatique, et non-régression automatique (partie10, partie11) : d'ici midi.
  2. Revue des chiffres encore écrits en dur (règle de fin des films, réglages du banc) : chacun déduit du code ou mesuré.
  3. Coût des modules de l'IOP (LIBSD, NU_SOUND, manette) mesuré par fonction dans PCSX2 et compté dans l'horloge des modules compilés, puis, si cela ne suffit pas, l'ordre de passage des threads de l'IOP : vers 14h.
  4. Vitesse des tests : résultats de PCSX2 gardés et réutilisés quand ni l'enregistrement ni PCSX2 n'ont changé (seul le portage relancé) ; plusieurs tests en parallèle (le processeur reste sous 20 %) ; VM Windows arrêtée après chaque compilation (fait le 29/12 : `[build] stop_vm_after`, environ 8 Go rendus) ; portage sans rendu quand le test ne prend pas de captures ; sauvegardes d'état du portage pendant les films, au passage aux menus.
- A732 (référence partie10, réglages de base) : portage déterministe (37 images sur 37 identiques entre deux passages). Écrans décalés d'une même valeur jusqu'au combat (titre 3160/3210, menus 4722/4775…). Divergence à la trame 6349 du portage : l'horloge du combat de PCSX2 est à −285 trames de celle du portage. A733 : référence partie11.
- Changement de méthode (29/12, décidé avec Harry) : PCSX2 devient la référence et passe en premier.
  - Aujourd'hui, la passe de PCSX2 se cale sur les écrans du portage : elle dépend de ce qu'on teste, et ne peut pas être gardée d'un test à l'autre.
  - Nouveau circuit : les enregistrements se font dans PCSX2, avec son propre enregistrement des manettes (« Input Recording », image par image depuis l'allumage), sur le PCSX2 du banc et avec les réglages du banc (horloge de la console, carte, réglages d'émulation). La passe de PCSX2 ne dépend alors que de l'enregistrement et de la version de PCSX2 : elle est faite une fois, gardée, et refaite seulement si l'un des deux change. Chaque test ne relance plus que le portage, qui rejoue les appuis aux mêmes moments du jeu ; tout écart pour y arriver est un écart du portage.
  - Ce circuit remplace l'idée d'une empreinte de toutes les entrées données à PCSX2.
  - Les anciens enregistrements (partie9 à partie12, faits sur le portage) restent des références de non-régression jusqu'à ce que les nouveaux existent, puis ils seront supprimés.
  - À terme, quand le portage sera aligné à la trame près, un enregistrement fait sur le portage, dans le même format, rejouera à l'identique dans PCSX2. Ce sera un test de fin.
- Le PCSX2 du banc note maintenant aussi chaque bloc de code de l'IOP exécuté (`PCSX2_BENCH_IOP_TRACE=<première>-<dernière>` vsync : adresse, `$ra`, cycle IOP), pour mesurer le temps de chaque fonction de LIBSD et de NU_SOUND. A734 : relevé aux vsync 149-152.
- Nouveau circuit, première pièce (29/12) : le PCSX2 du banc reçoit trois ordres PINE pour son propre enregistrement des manettes, sans passer par ses fenêtres : `0x37` nouvel enregistrement depuis l'allumage (la console redémarrée, chaque image des manettes notée dans le fichier .p2m2), `0x38` lecture d'un enregistrement depuis l'allumage, `0x39` arrêt (`pine.py` : `record_new`, `record_play`, `record_stop`). Prochaines pièces : la commande d'enregistrement du banc (PCSX2 lancé visible avec exactement les réglages des comparaisons, l'enregistrement démarré dès l'allumage, le fichier rangé dans `games/<jeu>/records/<nom>/`), puis la passe de référence de PCSX2 gardée et le portage qui la suit.
- A734 (chaque bloc de l'IOP exécuté par PCSX2, vsync 149-152 ; 68 099 blocs) : pendant les 46 697 cycles de la demande 0x81000201 fno 0, LIBSD prend 25 919 cycles, la copie mémoire (System_C_lib) 8 324, NU_SOUND 5 036. Dans LIBSD, une seule entrée (décalage 0x45bc dans son code, appelée par NU_SOUND) prend 21 209 cycles : c'est une boucle d'attente sur un registre du SPU2 (blocs 0x2108/0x2134 répétés 1 200 fois, environ 16 cycles le tour), soit l'attente de la fin d'un transfert vers la mémoire du son. Le LIBSD natif du portage rend la main tout de suite. Règle à écrire (déduite du code, pas mesurée à la main) : le LIBSD natif compte dans l'horloge des modules compilés la durée du transfert telle que PCSX2 la calcule (code SPU2 du fork : durée d'un transfert DMA selon sa taille), quand l'appel attend la fin du transfert.
- Commande d'enregistrement (29/12) : `replay.py NOM --pcsx2-record --pcsx2-record-pad 1 --bench-pcsx2 --port-env PS2X_CD_TIMED=1 --pcsx2-set EmuCore/Speedhacks/EECycleRate=0`. Corrections faites pendant les premiers essais :
  - les raccourcis des comparaisons (pause, avance d'une image, sauvegarde et chargement d'état) sont sur la manette SDL-1, qui est aussi la manette du joueur sur ce PC : ils sont retirés en mode enregistrement ;
  - la sortie son des comparaisons (Null) est remise sur Cubeb ;
  - la manette du joueur se choisit par son numéro SDL (`--pcsx2-record-pad`) ;
  - PCSX2 est lancé avec `-batch` : sans cette option, il revenait à sa liste de jeux quand le jeu était fermé, et la commande l'attendait sans fin.
  Premier enregistrement fait dans PCSX2 : `partie20` (`pcsx2.p2m2`, 809 Ko ; démarrage, films, menus, combats).
- À noter : de petites coupures du son pendant les enregistrements, dans PCSX2 comme dans le portage (la sortie audio qui se vide par moments). Sans effet sur les enregistrements (les manettes sont notées image par image), mais à corriger pour que le son soit juste dans le banc.
- Planning mis à jour (29/12, validé par Harry : tout faire maintenant) :
  - Méthode : règle de coût de LIBSD (l'attente du transfert vers le SPU2, durée selon le code de PCSX2) ; revue de tous les chiffres encore écrits en dur ; remontée des causes de moment enchaînée à la remontée automatique ; **une passe des causes connues lancée seule avant chaque remontée** (arrondi vers 0, temps de l'IOP, horloge de la console…, le test le moins cher d'abord) ; **des planches d'images PCSX2 / portage produites seules** à chaque écran et à chaque écart, pour que chaque verdict soit montré en images ; non-régression automatique dès qu'il y a deux ou trois enregistrements PCSX2.
  - Vitesse : tests en parallèle dans la file ; portage sans rendu quand le test ne prend pas de captures ; **comparaison arrêtée au premier écart nouveau, puis la remontée lancée seule depuis là** (au lieu de rejouer tout l'enregistrement) ; **la référence de PCSX2 garde aussi des sauvegardes d'état à intervalles réguliers**, pour qu'un test ne relance PCSX2 que sur la fenêtre utile quand il faut une trace ; sauvegardes d'état du portage pendant les films en passant aux menus.
  - Enregistrements : PCSX2 reste la référence ; à terme, un enregistrement fait sur le portage sera aussi accepté, après vérification qu'il rejoue à l'identique dans PCSX2.
- Passe de référence de PCSX2 (29/12, A736-A740) : `replay.py NOM --pcsx2-reference [--until N] [--events]`.
  - A736-A738 : échecs. La passe lançait le PCSX2 habituel de l'utilisateur, qui n'a aucun des ordres PINE du banc (tous refusés). Les passes propres à PCSX2 (référence, enregistrement) prennent maintenant toujours le PCSX2 du banc. Le message d'échec dit quel ordre a échoué et l'état de PCSX2.
  - A739 : la lecture de l'enregistrement marche (« Lecture de l'enregistrement d'entrées », `partie20` non modifié). Mais tenir PCSX2 à chaque vsync était lent (600 vsyncs en 44 s, soit 27 min pour la partie) et une vsync était parfois lue deux fois (l'état « tenu » reste vrai un instant après le pas).
  - A740 : PCSX2 tourne librement, sans limiteur ni vsync. Le compteur d'images du jeu et le mot de l'écran sont surveillés (chaque écriture notée avec sa vsync, `pcsx2_watch.txt`), et `frames.txt` en est tiré à la fin. Convention : la ligne de la vsync v donne les valeurs une fois l'image v jouée. Contrôle contre A739 : la vsync 297 de la nouvelle passe donne le compteur 151, A739 le lisait à la tenue de la vsync 298 ; même décalage d'une vsync partout, écrans identiques.
  - Une copie de l'enregistrement est jouée (`played.p2m2`) : à la dernière image d'un enregistrement, PCSX2 repasse de lui-même en mode enregistrement et écrit à la suite du fichier.
  - Sauvegardes d'état de PCSX2 toutes les 2 000 vsyncs (`states/vsync_N.p2s`, PCSX2 tenu à une vsync le temps de l'écrire) : une remontée partira de la plus proche avant son écart.
  - Vitesse mesurée : environ 60 vsyncs par seconde (la partie20, 22 467 vsyncs, en un peu plus de 6 minutes).
- Le portage qui suit la référence (29/12) : `replay.py NOM --port-follow [--until N] --port-env …`.
  - Les appuis de l'enregistrement de PCSX2 deviennent le script de manette du portage, rangés non plus par image du portage mais par valeur du compteur d'images du jeu (`PS2X_PAD_CLOCK=<adresse>` dans le moteur : le script suit ce mot, lu à la fin de chaque image). Un bouton tenu à l'image k de l'enregistrement a pour clé le compteur une fois l'image k−1 jouée (ligne k−1 de `frames.txt`) ; le portage le lit pendant l'image qui suit celle où son propre compteur avait cette valeur. Un appui sur des vsyncs où le compteur n'avance pas d'un à chaque fois n'est pas rangé au hasard : il est signalé (« press not keyed »).
  - Comparaison valeur par valeur du compteur : l'écran à chacune, et combien d'images elle a duré (vsyncs de PCSX2, images du portage). La première différence est donnée avec la vsync de PCSX2 et l'image du portage. Le journal du portage est lu pendant qu'il tourne, et le portage est arrêté dès la première différence (fichier `stop` de son dossier de passe, lu par `port.py`).
  - Cause connue possible, à garder en tête : le script de manette du portage donne les boutons seuls (pression pleine, sticks au centre ou en butée), alors que l'enregistrement de PCSX2 a les vraies valeurs analogiques et de pression.
- Vitesse (29/12) :
  - la file fait tourner deux passes du portage à la fois (`port.py` seul) ; tout ce qui utilise PCSX2 ou compile passe seul. La vérification de compilation de `port.py` se fait sous un verrou ;
  - une mise à jour des seuls outils du banc (`tools/`) ne relance plus de compilation (comparaison des commits demandée à GitHub) ; les passes propres à PCSX2 ne vérifient pas la compilation du portage ;
  - passes cachées du portage sans attente de l'écran (`PS2X_VSYNC=0`), et sans tenue de chaque image à son affichage quand la passe ne prend pas de captures (partie11 : 23 985 images en 405 s, 59 images/s, bloquées sur les 60 Hz de l'écran).
- Règle de coût de LIBSD (29/12, `PS2X_LIBSD_DMA_TIMED=1`) : un transfert de voix vers le SPU2 (`sceSdVoiceTrans`) dure, comme dans PCSX2, 24 cycles IOP par demi-mot (`pcsx2/SPU2/Dma.cpp` : `CYCLES_PER_WORD = 24`, `DMAICounter = taille × 24`). `sceSdVoiceTransStatus` en attente (drapeau 1) compte au module le reste du transfert, comme la boucle de LIBSD vue en A734 ; en simple lecture (drapeau 0), il répond « occupé » tant que le transfert n'est pas fini. La fin de transfert est gardée dans les sauvegardes d'état du portage. Test : A743 (partie20, portage qui suit, avec la règle), à comparer à A742 (sans).
- Revue des chiffres écrits en dur (29/12, règle 1) :

  | Chiffre | Où | Source | Suite |
  |---|---|---|---|
  | 768 cycles IOP par échantillon | `cd.cpp` (fin des films) | déduit : 36 864 000 / 48 000 | à garder |
  | 393 216 (bloc ADX) | `cd.cpp` | déduit : 512 échantillons × 768 | à garder |
  | 512 (avance ADX, `kLead`) | `cd.cpp` | taille d'un bloc de sortie du pilote ADX, non vérifiée dans le code | à vérifier dans le code du pilote |
  | 198 039 (origine de la grille ADX) | `cd.cpp` | relevé à la main sur PCSX2 | à mesurer par le banc |
  | 1 461 700 (`kHeardAfter`) | `cd.cpp` | relevé à la main (THX, intro) | à mesurer par le banc |
  | 3 et 6 trames (départ et préparation Sofdec) | `cd.cpp` | relevé à la main (THX, intro) | à mesurer par le banc |
  | 426 000 cycles EE (`PS2X_CD_RPC_S`) | réglage du banc | relevé à la main | à remplacer par la règle de l'IOP (`PS2X_CD_RPC_S_IOP`) puis à retirer |
  | 2 000 cycles IOP (`kTransferDelay`) | `libsd.h` | choisi à la main | à déduire du code de PCSX2 (interruption de fin de DMA) |
  | 16 cycles par demi-mot (`kSpu2DmaCyclesPerHalfword`) | `libsd.h` | valeur de PS2Recomp | PCSX2 donne 24 : à remplacer sous la règle du banc |
  | 32 × 768 (`kIrqResponse`) | `libsd.h` | choisi à la main | à déduire du code de PCSX2 |

  Les valeurs de l'IOP (`PS2X_CD_IOP_*`, `PS2X_CD_MODULE_*`) sont déjà mesurées par le banc (`iop_timing.txt`).
- Suite des pièces du nouveau circuit (29/12, fin de matinée) :
  - **Démarrage non comparé** (A742) : la première valeur du compteur dure 148 vsyncs dans PCSX2 contre 2 images dans le portage. PCSX2 démarre son BIOS (démarrage rapide) avant la première image du jeu, le portage part directement du jeu. Cette durée est donnée (« boot »), pas comparée ; tout le reste l'est.
  - **Appuis au-delà de la fin demandée** (`--until`) : non joués, au lieu d'être signalés comme non rangés.
  - **Images de PCSX2 à chaque nouvel écran** : pendant la référence, le mot de l'écran est lu en continu ; à chaque changement, PCSX2 est tenu à la vsync N et son image enregistrée (`snapshots/vsync_N.png`, image de l'image N, ligne N de `frames.txt`).
  - **Planches** (`follow/NOM/sheets/`) : PCSX2 à gauche, le portage à droite, au même moment du jeu (la première image du portage dont le compteur, une fois jouée, vaut celui de PCSX2 à cette vsync), pour chaque écran jusqu'au premier écart. Les images du portage viennent d'une seconde passe avec captures (même script, même résultat).
  - **États du portage** toutes les 4 000 images pendant le suivi (`PS2X_SAVE_STATE_EVERY`, `PS2X_SAVE_STATE_DIR` dans le moteur), rangés dans `follow/NOM/port_states/` et refaits à chaque suivi (38 Mo l'un, 5 pour une partie : rien ne s'accumule).
  - **Remontée lancée seule depuis le premier écart** : jusqu'à l'écart, chaque valeur du compteur a duré autant des deux côtés, donc l'image f du portage correspond à la vsync f + (vsync de l'écart − image de l'écart). PCSX2 repart de son état de référence le plus proche avant la fenêtre (chargé pendant la lecture de l'enregistrement, PCSX2 recale lui-même sa lecture sur le compteur de l'état), puis il est tenu vsync par vsync et sa mémoire écrite au début de chaque image du portage de la fenêtre. Le portage fait la même fenêtre (`--ram`). Le premier mot différent, à la première image où il y en a un (minuteries de `state.txt` exclues), part dans la remontée automatique des causes (`trace_cause`, la même que `--cause`). Les mémoires de la dernière remontée (environ 2 Go) sont remplacées à la suivante.
  - **Non-régression** : `replay.py X --follow-records` suit tous les enregistrements faits dans PCSX2 (`records/*/pcsx2.p2m2`) avec les mêmes réglages et donne le premier écart de chacun.
  - **Causes connues d'abord** : `replay.py NOM --known-causes` refait le suivi une fois tel quel, puis une fois par cause connue (section `[known_causes]` du jeu : chaque règle du moteur qui imite PCSX2, essayée sans elle si elle est déjà demandée, avec elle sinon), deux à la fois. La sortie dit pour chacune où tombe alors le premier écart.
  - Erreur corrigée : l'option `--follow-all` existait déjà (ancien circuit) ; la non-régression s'appelle `--follow-records`.
  - **Moment chaîné à la remontée** : quand la fenêtre de mémoire est identique des deux côtés (écart de temps seul, une image plus longue d'un côté), la remontée compare les lectures du disque de la fenêtre (PCSX2 note ses événements pendant la fenêtre, le portage fait sa passe avec `PS2X_EVENT_LOG=cd`) : appariées dans l'ordre par secteur, avec l'image de chacune et le départ du lecteur en cycles IOP après la vblank. Toutes sont listées (`follow/NOM/trace/moments.txt`) ; la première arrivée à une autre image, ou dont le lecteur est parti à un autre moment, est donnée, sans seuil.
- A744 et A745 (29/12, suivi de partie20, avec et sans la règle de LIBSD) : même résultat. Premier écart à la vsync 148 de PCSX2, image 2 du portage : le compteur d'images du jeu (0x473e08) passe de 0 à 2 dans PCSX2 et de 0 à 1 dans le portage. Le journal des écritures de PCSX2 montre deux écritures pendant la vsync 148 (1 puis 2, même instruction 0x12d040, appelée depuis 0x12cf60) : au démarrage, la boucle du jeu fait deux tours dans la même vsync sur la console, un seul dans le portage. Le démarrage n'a pas la même durée des deux côtés (148 vsyncs dans PCSX2, BIOS et chargement des modules compris, contre 2 images) : la position de ce premier tour par rapport à la vblank est à remonter.
  - Corrections du banc après ces deux tests :
    - la remontée comparait toute la mémoire et s'arrêtait sur l'adresse 0 (le noyau du BIOS, présent dans PCSX2 seulement) : elle compare maintenant la mémoire du jeu, à partir de 0x100000, comme l'ancien circuit ;
    - les minuteries de `state.txt` ne sont plus exclues de la recherche du premier mot différent : elles sont signalées comme telles ;
    - l'ancienne comparaison des lectures du disque ne signalait un écart qu'au-delà de 4 000 cycles IOP : seuil retiré, tout écart est signalé ;
    - les étapes suivantes de l'ancien circuit (« cause-when »…) étaient mises dans la file et relançaient un suivi sans leurs options : elles sont dites, plus mises dans la file, tant que le suivi ne les prend pas en charge.
- Manette rejouée à l'octet près (29/12) : le script du portage porte maintenant les 18 octets de la manette tels que PCSX2 les rejoue (entrées `RAW=` : les deux octets des boutons, les deux sticks, les 12 pressions, dans l'ordre de `pcsx2/Recording/PadData.cpp`), et plus seulement les boutons à pleine pression. Deux images de l'enregistrement sous la même valeur du compteur avec des octets différents ne peuvent pas être rangées : elles sont signalées.
- Réglage unique `PS2X_PCSX2_LIKE=1` (29/12, moteur) : allume d'un coup toutes les règles qui imitent PCSX2 (lecteur, IOP, LIBSD, manette, numéros d'interruptions, films, synchronisation à la vblank). Chacune peut encore être éteinte à part (`=0`), ce que fait la passe des causes connues. Sans lui, le jeu garde ses optimisations. Toute nouvelle règle est ajoutée à sa liste (`free_host.cpp`) à sa création. Le banc passe ce seul réglage.
- A746 (29/12) : la chaîne entière tourne (suivi, arrêt au premier écart en 15 s, fenêtre de PCSX2 depuis son état, fenêtre du portage, remontée). Deux erreurs du banc corrigées :
  - la fenêtre de remontée partait avant la fin du démarrage (vsync 146 de PCSX2, avant l'initialisation du jeu, contre l'image 1 du portage) : elle commence maintenant après la première valeur du compteur ;
  - 0x153ef0 donné comme premier mot différent : c'est le patch des sauts de PCSX2 (« jr ra; nop » écrit dans le code du jeu, le portage sautant la même fonction dans son code recompilé). Ces mots, différents par construction, sont comptés à part et jamais pris comme départ d'une remontée.
- Déterminisme dans le nouveau circuit (29/12, règle 4) : chaque suivi garde la suite de ses images (compteur, écran) par version du portage, script et réglages (`follow/NOM/passes.json`). Un suivi refait avec les mêmes trois doit suivre le même chemin sur les images communes ; sinon « NOT DETERMINISTIC », et le résultat n'est pas pris.
- Nettoyage du disque (29/12) : les dossiers du nouveau circuit étaient traités comme des passes ordinaires (supprimés avec l'âge) : ils sont mis à part. Seule la référence du PCSX2 actuel est gardée pour chaque enregistrement ; les mémoires des remontées (environ 2 Go) partent après le délai des autres mémoires ; les passes du portage du suivi suivent la règle des autres passes.
- A748 (29/12, mesure du premier écart) : trace des instructions du jeu de PCSX2 entre 0x12cf00 et 0x12d100, vsyncs 146-149. Le gestionnaire de vblank du jeu (entrée 0x12cf40, appelé sur la pile du noyau) passe au cycle EE 725 389 348, puis à 727 453 019, puis toutes les 5 898 240 (une trame PAL). Son premier passage tombe 2 063 671 cycles avant la vblank : ce n'est pas une vblank, c'est la cause activée par le jeu et prise aussitôt parce que déjà levée. PCSX2 lève le bit d'INTC_STAT à chaque vblank quel que soit le masque (`pcsx2/Hw.cpp` `hwIntcIrq`, `Counters.cpp` VBLANK_S et VBLANK_E) ; masqué, personne ne l'acquitte pendant les 148 trames du BIOS. Dans le moteur, les deux causes de vblank partaient démasquées et rien n'était en attente : le premier passage venait à la vblank suivante, d'où 0→1 au lieu de 0→2.
- Règle `PS2X_BOOT_INTC=1` (29/12, moteur, incluse dans `PS2X_PCSX2_LIKE`) : au départ du jeu, les causes de vblank (2 et 3) sont masquées et déjà levées, comme le BIOS de PCSX2 les laisse. Ajoutée aux causes connues du banc. Test : A749.
- A749-A750 (29/12) : la règle `PS2X_BOOT_INTC` ne change rien (compteur toujours 0→1 dans le portage) ; elle est retirée de `PS2X_PCSX2_LIKE` et des causes connues en attendant une mesure. Le moteur note maintenant, avec `PS2X_CYCLE_LOG`, chaque cause d'interruption prise (avec son nombre de gestionnaires) et chaque gestionnaire ajouté. Relevé du portage :
  - le gestionnaire de vblank du jeu (0x1503b0, qui appelle 0x12cf40) est ajouté au cycle EE 57 024 721, entre « intc 2 off » et « intc 2 on » ;
  - aucune vblank n'est prise entre 41 287 689 et 64 888 844 : avec `PS2X_FIELD_PER_FRAME`, une seule vblank passe par image du portage, et les images de chargement durent plusieurs trames (« a vblank held ») ;
  - l'ajout tombe 1 957 688 cycles avant la vblank attendue (58 982 409) ; dans PCSX2, le premier passage du gestionnaire tombe 2 063 534 cycles avant la vblank de la vsync 148. C'est la piste : le premier passage de PCSX2 suit l'activation, et non une vblank.
- Le PCSX2 du banc note maintenant aussi, dans ses événements, les appels du noyau pour les gestionnaires d'interruption (0x10 à 0x17, 0x1a, 0x1b), avec INTC_STAT et INTC_MASK au moment de l'appel. Prochaine mesure : où PCSX2 ajoute et active le gestionnaire, et si la cause est déjà levée.
- Chiffres en dur (29/12, suite de la revue) : sous la règle de LIBSD, `kTransferDelay` (2 000) et `kIrqResponse` (32 × 768) ne s'appliquent plus. PCSX2 lève l'interruption de l'IOP dès la fin du transfert (`spu2sys.cpp`, `CheckDMAProgress`) et dès l'adresse d'IRQ atteinte (`spu2Irq()`), sans délai ajouté. Le travail de l'IOP qui suit est compté par l'horloge des modules compilés. Restent : l'origine de la grille ADX (198 039), `kHeardAfter`, les 3 et 6 trames de Sofdec, `kLead` et `PS2X_CD_RPC_S`. Les quatre premiers concernent la fin des films : le suivi les vérifiera directement, puisqu'il compare la durée de chaque valeur du compteur. `PS2X_CD_RPC_S` sera comparé à la règle `PS2X_CD_RPC_S_IOP` dès que l'écart du démarrage sera réglé (avant, les deux donnent le même premier écart).
- Remontée des écarts de moment rendue automatique (29/12, demandé par Harry : les étapes d'A748-A750 avaient été faites à la main) : quand la remontée s'arrête sur « apart by a timing » (même valeur, pas au même moment), le suivi enchaîne seul une passe de PCSX2 (écritures du mot surveillées, instruction et appelant, avec les événements du noyau pour les gestionnaires d'interruption, INTC_STAT et INTC_MASK) et une passe du portage (`PS2X_WRITE_WATCH` du mot, `PS2X_CYCLE_LOG`, `PS2X_VBLANK_LOG`). Les deux suites d'événements de la fenêtre sont mises dans un même vocabulaire (ajout d'un gestionnaire, cause activée, désactivée, vblank, écriture du mot), rangées par image du portage (`follow/NOM/trace/timing/timing.txt`), et la première qui diffère est donnée, sans seuil.
- Ménage prévu une fois le nouveau circuit validé (29/12, noté avec Harry), pour que le banc soit simple à maintenir et à reprendre par d'autres :
  1. retirer l'ancien circuit (la passe de PCSX2 calée sur les écrans du portage, ses options et ses étapes chaînées) une fois que le suivi le remplace partout ;
  2. découper `replay.py` (près de 10 000 lignes) en modules : référence de PCSX2, suivi du portage, remontée, planches, file, nettoyage ;
  3. ajouter des tests automatiques du banc lui-même (format p2m2, script de manette, appariement compteur/vsync, comparaison des suites, nettoyage) ;
  4. une doc d'utilisation courte (installer, enregistrer dans PCSX2, lancer un suivi, lire un résultat), séparée de ce journal ;
  5. un deuxième jeu, d'un autre moteur que SC3, pour vérifier que seul son fichier de jeu change.
  6. proposer au projet PCSX2, plus tard et seulement une fois le banc validé, les ajouts du PCSX2 du banc qui servent à tout outil externe : les ordres PINE de tenue à la vsync (lockstep), de lecture et d'enregistrement des manettes, de sauvegarde et de chargement d'état par fichier, et les journaux d'événements. Chaque ajout est proposé à part, petit, testé, avec la mention de l'aide d'une IA, comme le demandent leurs consignes. Les parties propres au banc (traces sur mesure) restent dans le fork.
  7. le banc lui-même (`tools/bench`, déjà dans le dépôt du moteur) proposé aux mainteneurs de BozoEngine une fois le ménage fait, pour qu'il vive avec le moteur qu'il vérifie ; les ajouts génériques de PCSX2 proposés à PCSX2 (point 6), le fork de PCSX2 gardé seulement pour ce qu'ils refuseraient.
- À prévoir (29/12, question de Harry) : des écarts peuvent n'exister qu'en mode normal, avec les optimisations du portage (chargements à la vitesse du PC, bibliothèques natives, rendu), et pas dans le mode du banc (`PS2X_PCSX2_LIKE`). Contrôle en deux passes prévu : le même enregistrement suivi une fois en mode banc, une fois en mode normal (les appuis sont rangés par le compteur du jeu, donc rejouables malgré des durées différentes). Comparaison de ce qui ne dépend pas du temps : la suite des écrans, les valeurs du compteur à chaque écran, les mots de jeu choisis (hasard, scores, résultats des combats), plantages. En cas d'écart, chaque optimisation est essayée seule, comme la passe des causes connues, pour trouver celle qui le provoque.
- A751-A752 (29/12) : deux erreurs du banc corrigées. La référence gardait l'ancien PCSX2 (le nouveau n'était jamais récupéré) : le banc récupère maintenant la dernière version de son PCSX2 avant chaque référence. La remontée de moment suivait le premier mot différent (0x46e884) et non le compteur dont les valeurs différaient : elle suit d'abord le compteur, puis ce mot. Le contrôle de déterminisme a servi pour la première fois : même chemin que la passe précédente sur 271 images.
- A752, la remontée de moment automatique donne la cause du premier écart :
  - PCSX2, vsync 147 : `AddIntcHandler(0, 0x10e660)`, `EnableIntc(0)` (INTC_MASK 0x1802 → 0x1803, INTC_STAT 0xc) ;
  - PCSX2, vsync 148 : `AddIntcHandler(2, 0x12cf40)` appelé par libgraph (`sceGsSyncVCallback`, retour 0x425f68), puis `EnableIntc(2)` au cycle 725 386 006 (masque → 0x1807). La cause 2 (VBLANK_S) était masquée et son bit d'INTC_STAT déjà levé : le gestionnaire passe 3 342 cycles plus tard, avant la vblank, puis à chaque vblank ;
  - portage : `sceGsSyncVCallback` est une fonction native du moteur, qui appelle le rappel à chaque vblank, sans ce premier passage immédiat.
- Règle `PS2X_SYNCV_INSTALL_PENDING=1` (29/12, moteur, incluse dans `PS2X_PCSX2_LIKE` et dans les causes connues) : quand un rappel de synchronisation verticale est posé là où il n'y en avait pas, et qu'une vblank est déjà passée, il tourne aussitôt une première fois, comme sur la console. Test : A753.
- A753-A755 (29/12) :
  - A753 : la règle `PS2X_SYNCV_INSTALL_PENDING` ne jouait pas. Sa condition « une vblank est déjà passée » n'est jamais vraie dans le portage, qui pose le rappel avant sa première vblank, alors que la console a passé les 148 trames du BIOS. Condition retirée : le premier passage est immédiat à la pose ;
  - A754 : le compteur du portage vaut 1 dès sa première image ; dans PCSX2, 0 pendant 148 vsyncs puis 2 (le 1 n'y dure qu'une fraction de vsync). Le démarrage ne peut pas être identique sans BIOS. La comparaison part donc de la première valeur que les deux côtés montrent ; les valeurs montrées d'un seul côté avant elle sont données dans le résultat (« boot »), jamais tues ;
  - A755 : dans le portage, le compteur passe de 2 à 12 en une seule image (une image de chargement couvre plusieurs trames). Le portage relève maintenant ses mots surveillés à chaque début de vblank (`PS2X_WATCH_AT_VBLANK`, moteur), et non plus à la fin de ses images, pour être comparé vsync par vsync à PCSX2. La fenêtre de la remontée apparie encore les images du portage aux vsyncs : à passer sur les vblanks si l'écart tombe dans un chargement.
- A756-A758 (29/12) : avec la comparaison par vblank, PCSX2 et le portage sont identiques du compteur 2 au compteur 14. Premier écart à la vsync 161 de PCSX2 : la valeur 15 y dure 2 vsyncs, 1 seule trame dans le portage.
  - A757 (remontée de moment, événements des deux côtés sur les vsyncs de PCSX2) : à la vsync 162, le jeu appelle `DisableIntc(2)`, `AddIntcHandler(2, 0x1503b0)`, `EnableIntc(2)`, puis `AddIntcHandler(10, 0x12d120)` et `EnableIntc(9)`. Correction du banc : l'appel 0x15 du noyau est `DisableIntc`, et 0x16 est `EnableDmac` (INTC_MASK avant et après l'appel le montre).
  - A758 (trace de PCSX2 dans 0x1503b0-0x150600, vsyncs 161-163) : à la vblank de la vsync 162, les gestionnaires de vblank ne tournent que 1,72 million de cycles plus tard (0x1503b0 au cycle 811 749 666, il rend 1). Le compteur est écrit deux fois à la vsync 163 (16 puis 17) : l'interruption a été retenue, pas perdue. Dans le moteur, DI et EI ne changent que le registre d'état : les interruptions sont livrées même quand le jeu les a coupées (`Services::interruptsChanged` ne fait rien).
  - Le PCSX2 du banc note maintenant une interruption INTC retenue par le registre d'état de l'EE (DI, niveau d'exception) : où le processeur en est, depuis quand, et où elle est enfin prise. La remontée de moment lit ces lignes. Mesure suivante : A759.
- A759 (29/12) : la piste DI n'est pas la bonne. Le PCSX2 du banc ne note aucune interruption retenue entre la vblank de la vsync 162 et sa prise : elle est prise au pc 0x445ac8, Status 0x70030c11 (EIE et IE à 1), 1,7 million de cycles plus tard. PCSX2 n'a donc fait aucun test d'événement pendant ce temps, comme si une attente avançait son cycle d'un coup. A760 trace ce code. Le moteur reste inchangé tant que la cause n'est pas établie.
- Règle 5 appliquée (29/12) : le choix des zones de code à tracer dans PCSX2 se faisait encore à la main (A758, A760). La remontée de moment le fait maintenant seule : pour une vsync de la fenêtre dont PCSX2 a pris la vblank plus tard, elle trace le code autour de l'endroit où elle est enfin prise (pc − 0x200 à pc + 0x40) et donne l'instruction après laquelle le cycle de PCSX2 a le plus sauté.
- Vérification des règles (29/12, demandée par Harry) : 1, aucun chiffre réglé à la main dans les règles ajoutées aujourd'hui (tirées du code de PCSX2 ou de ses relevés) ; 2, non-régression prête (`--follow-records`), en attente d'un deuxième enregistrement PCSX2 ; 3, compilation vérifiée avant chaque test (toutes les passes d'aujourd'hui) ; 4, déterminisme contrôlé à chaque suivi refait (3 fois, toujours identique) ; 5, appliquée ci-dessus ; 6, aucune tolérance : le démarrage et les mots patchés sont dits, pas tus.
- A760 (29/12) : la trace du code du jeu autour de 0x445ac8 montre deux petites fonctions : l'enveloppe DI du jeu (0x445a68 : lecture du Status, `di`, attente que l'EIE lise 0, retour de l'ancien état) et son enveloppe EI (0x445ab8 : `ei` en 0x445ac4). À la vsync 162, le jeu appelle la première au cycle 806 899 802 et la seconde au cycle 811 745 815, 4,85 millions de cycles plus tard. La vblank de la vsync 162 tombe entre les deux : PCSX2 la retient et ne la prend qu'en 0x445ac8, juste après le `ei`. Ma lecture d'A759 (« pas de DI ») était fausse : le relevé ne note une interruption retenue qu'une fois, à la première retenue, et il l'avait déjà fait un peu plus tôt dans le gestionnaire. La remontée automatique dit maintenant « PCSX2 a quitté ce code après X et y est revenu N cycles plus tard en Y », plutôt que de parler d'un saut de cycle.
- Règle `PS2X_EE_DI=1` (29/12, moteur, incluse dans `PS2X_PCSX2_LIKE` et dans les causes connues) : les gestionnaires d'interruption en file sont retenus tant que l'EIE du contexte en cours est à 0 (après un `di`), et livrés dès le `ei` suivant, comme le fait PCSX2 (`R5900.cpp`, `cpuIntsEnabled` teste EIE, IE, EXL, ERL). Avant, `di` et `ei` ne changeaient que le registre d'état. Un nouveau contexte part avec EIE et IE à 1 (`kFreshStatus`). Test : A761.
- A761-A763 (29/12) : la règle `PS2X_EE_DI` ne bloque rien, mais l'écart de la vsync 161 reste. Le portage ne passe jamais dans la section DI du jeu (0x445a68 → 0x445ac4) autour de la vsync 162. Il a ajouté le gestionnaire 0x1503b0 vers sa trame 3, soit la vsync 150 de PCSX2, alors que PCSX2 l'ajoute à la vsync 162. Pendant ce chargement, le portage est en avance d'environ 12 vsyncs, alors que le compteur d'images, mené par les vblanks, est le même des deux côtés.
  - Limite de la comparaison du suivi : le compteur seul ne dit pas où en est le jeu pendant un chargement. La remontée de moment apparie maintenant aussi les étapes du jeu (gestionnaires d'interruption ajoutés) depuis la première valeur commune, et donne la première qui tombe à une autre vsync. À faire : mettre ces étapes dans la comparaison du suivi lui-même, pour qu'un écart d'avancée soit vu dès qu'il naît, et pas seulement quand il touche le compteur.
  - Corrections du banc : la passe du portage de la remontée s'arrêtait avant la fin de sa fenêtre (A762) ; le moteur note maintenant chaque `di` et `ei` (`PS2X_CYCLE_LOG`).
- A764 (29/12) : la remontée de moment appariait les étapes du jeu dans l'ordre, et prenait donc le gestionnaire de libgraph de PCSX2 (vsync 148) pour le 0x1503b0 du portage (le portage installe celui de libgraph en natif, sans AddIntcHandler). Désormais les étapes sont appariées par cause et par gestionnaire, et les lectures disque par secteur, dans toute la fenêtre depuis la première valeur commune. La première étape et la première lecture qui tombent à une autre vsync sont signalées.
- A765-A767 (29/12) : A765 a tourné avec l'ancien `replay.py`, parce que la demande était dans la file avant le script. Règle de travail : déposer les outils avant la demande. A766 montre deux choses.
  1. PCSX2 lit le secteur 259, celui de la recherche du fichier, à la vsync 151, puis le secteur 299615 à la vsync 156. Le portage lit 299615 à la vsync 149, soit 7 vsyncs d'avance.
  2. Le journal du portage disait que le temps de l'IOP n'était pas mesuré et que ses règles étaient coupées. Sous `PS2X_PCSX2_LIKE`, le nouveau circuit ne donnait pas au portage les valeurs mesurées des règles de l'IOP. C'est un défaut du banc, corrigé : ces valeurs sont maintenant données dans tous les circuits.
- A767-A768 (29/12) : même corrigées, les règles de l'IOP restaient coupées, avec le message « nothing measured yet ». Le fichier des valeurs était marqué « à remesurer », et le banc ne gardait plus aucun journal de PCSX2 pour les mesurer : les anciens dossiers avaient été nettoyés et la référence n'enregistrait pas ce journal. Désormais, la référence garde toujours son journal d'événements (lectures du disque, requêtes à l'IOP). Les valeurs de l'IOP sont mesurées dessus avant que le portage suive. La remontée de moment note aussi les recherches de fichier du portage.
- A768 (29/12) : les règles de l'IOP sont enfin actives, avec leurs valeurs mesurées sur la référence de partie20 : WORK 85301, ADX 15912, CALL 4433, PIECE 8, GAP 12964. La recherche de fichier du portage coûte maintenant 5,01 trames, comme dans PCSX2. Le chargement, de l'ajout de 0x10e660 à celui de 0x1503b0, dure 73,4 M cycles EE dans le portage contre 83,4 M dans PCSX2 : 1,7 trame de moins, contre 12 vsyncs d'avance avant. La première différence est maintenant au démarrage : à la vsync 148, le compteur vaut 2 dans PCSX2 et 1 dans le portage.
  - Remontée automatique (règle 5) : le journal de PCSX2 donne maintenant le cycle EE de chaque lecture et de chaque vsync (fork `ed0b6a0`). La remontée compare les étapes du jeu (gestionnaires ajoutés, lectures du disque) à partir de la première étape commune, en cycles EE. Elle écrit la dérive à chaque étape (`steps.txt`) et indique entre quelles étapes cette dérive grandit le plus. Raison : le portage n'a pas de BIOS, donc le compteur d'images est un mauvais repère pendant le démarrage et les chargements.
- Règle 5 appliquée au réglage coupé d'A766, trouvé à la main dans le journal du portage : le banc lit maintenant le journal de chaque passe. Si le portage dit avoir coupé un réglage demandé (« rules off », « not measured »), la passe est déclarée « NOT VALID » et la remontée ne se lance pas.
- Application de la règle 5, précisée le 29/12. Chaque entrée de ce journal qui raconte une recherche se termine par une ligne « Règle 5 : ». Elle liste chaque chose regardée à la main, par exemple un journal lu ou un fichier ouvert, et dit ce qui a été ajouté à la remontée pour qu'elle la regarde seule. Si rien n'a été regardé à la main, elle dit « rien ». Une entrée sans cette ligne n'est pas terminée.
- A769 (29/12) : la référence a été refaite avec le PCSX2 `ed0b6a0`, qui donne le cycle EE de chaque lecture. Aucune passe n'est « NOT VALID ». Mais la comparaison des étapes n'en avait qu'une seule avant la différence : le portage ne notait que les lectures du jeu, pas celles du démarrage (morceaux du chargeur de modules, lectures de répertoire). Le moteur note maintenant chacune avec le cycle EE où le lecteur reçoit sa commande (`event cdpiece`), comme les lignes `cdread` de PCSX2. La comparaison part ainsi des premières lectures du démarrage (A770).
  - Règle 5 : rien n'a été regardé à la main. Le manque est venu de la ligne `STEPS` elle-même.
- À faire, compilation sans VM (décidé le 29/12) : compiler le portage directement sur le Linux hôte avec mingw-w64, compilation croisée vers Windows, au lieu du g++ UCRT64 de MSYS2 dans la VM Windows. Proton n'est pas retenu : faire tourner le compilateur Windows sous Wine serait plus lent et plus fragile qu'une compilation native.
  - Gains : plus de VM à démarrer (environ 8 Go de mémoire rendus), des compilations plus rapides, une étape de moins qui peut échouer. Surtout, le banc devient bien plus simple à installer pour d'autres utilisateurs sous Linux.
  - À vérifier avant : une version de GCC assez récente (sinon llvm-mingw, téléchargé dans le dossier du banc, sans rien installer sur le système) et les bibliothèques prises chez MSYS2 (SDL, etc.), fournies au compilateur croisé.
  - Quand : dès que le suivi de partie20 passe le démarrage et le premier film sans aucune différence, et avant d'attaquer les menus. On ne change pas de compilateur en plein diagnostic : un nouvel exécutable fausserait la comparaison avec les résultats d'avant.
  - Après le passage : refaire la vérification de déterminisme et la non-régression sur tous les enregistrements. Le banc n'utilise ensuite qu'une seule chaîne de compilation.
  - Proposé le 29/12 : mettre le compilateur croisé dans une image Docker, avec les outils du banc (voir l'idée du 12/12 : le banc dans Docker, versions fixées). L'exécutable produit est un .exe Windows, donc la base de l'image ne change rien au résultat. Une image fixée garantit la chaîne unique de compilation, pour tous les utilisateurs. Base conseillée : Debian slim ou llvm-mingw plutôt qu'Alpine. Les chaînes mingw d'Alpine sont moins suivies, et llvm-mingw publie déjà des images prêtes.
- A770 (29/12) : le portage est environ 2,3 trames plus rapide que PCSX2 sur le chargement des modules du démarrage (13,6 M cycles EE, de la lecture 1768242 à l'ajout du gestionnaire 0x10e660). Les plus gros écarts : entre les morceaux 1768194 et 1768201 (−4,2 M), juste avant l'ajout de 0x10e660 (−3,0 M), entre 1768148 et 1768154 (−1,9 M).
  - Défauts du banc, corrigés : la lecture 259 faite par le BIOS de PCSX2 était appariée à celle du jeu dans le portage (dérive fausse de −91 trames). Les lectures sont maintenant appariées secteur par secteur, en partant de la dernière avant la différence. Le journal de la référence pesait 3,5 Go ; il est réduit aux lignes que le banc lit.
  - Règle 5 : la liste des étapes a été lue à la main. L'appariement corrigé et la réduction du journal sont dans le banc (A771).
- A771-A772 (29/12) : le journal de la référence est réduit de 3,5 Go à 230 Mo. La lecture 259 n'a lieu qu'une fois dans PCSX2, par son BIOS à la vsync 12 : c'est le cache de répertoire de cdvdman, différent par construction (règle 6). Les lectures de répertoire du portage (`event cdpiece … dir`) sont donc mises à part dans la comparaison des étapes, et ne servent plus jamais de point de départ.
  - Depuis la première lecture de module (1768242), le portage est plus rapide entre deux modules. De 1768194 à 1768201, il y a 5,0 M cycles EE dans PCSX2 contre 0,79 M dans le portage. C'est le temps que l'IOP de PCSX2 passe à démarrer chaque module (sa routine de démarrage) ; le portage, qui lance ses modules en natif, ne le compte pas.
  - Règle (moteur, `PS2X_CD_MODULE_START`) : le démarrage de chaque module est mesuré par le banc sur le journal de la référence (`measure_module_start`), identifié par son premier secteur. C'est la durée entre la fin de son dernier morceau (`cdreaddone`, convertie en cycles EE par la vsync qui la précède) et la lecture suivante du chargeur. Elle est ajoutée à la fin du chargement de ce module. Aucune valeur n'est réglée à la main (règle 1). Le dernier module, CRI_ADXI, n'est suivi d'aucune lecture du chargeur : son démarrage reste à mesurer autrement.
  - Règle 5 : la liste `steps.txt` a été lue à la main pour situer les sauts. Le banc donne déjà les deux étapes où la dérive grandit le plus ; la mesure du démarrage des modules est automatique.
- A772 (29/12) : la mesure du démarrage des modules prenait aussi les lectures du jeu et le dernier module avant le jeu (CRI_ADXI, 26,5 M cycles : l'initialisation du jeu, pas le démarrage du module). Le portage avait alors 4 trames de retard avant l'ajout de 0x10e660. La mesure ne prend plus que les fichiers du chargeur, lus en morceaux de 8 secteurs et suivis d'une autre lecture du chargeur. Elle est refaite à chaque passe au lieu d'être gardée dans `iop_timing.txt`, pour qu'une valeur ancienne ne survive pas à une correction de sa mesure (A773). Hors de ce défaut, la dérive restait sous 0,16 trame jusqu'au morceau 1768194, que PCSX2 met 0,7 trame de plus à lire.
  - Règle 5 : la durée d'une lecture et les chiffres de sa recherche sur le disque ont été lus à la main. Ils sont maintenant dans le banc. Le moteur note sa recherche aux mêmes points que PCSX2 (`event cdseek`) et la fin de chaque morceau. La référence garde les lignes `cdseek` de PCSX2. La comparaison des étapes donne la durée de chaque lecture des deux côtés, puis la première et la plus différente, avec les chiffres de recherche de chaque côté (A774).
- A773-A774 (29/12) : avec la mesure corrigée, il ne reste qu'un module dans la table (1768205). Le portage arrive 2,14 trames plus tôt à l'ajout de 0x10e660. Deux familles d'écarts apparaissent :
  1. La durée des lectures. Les morceaux de module durent 916 768 cycles EE dans le portage, toujours la même valeur. Dans PCSX2, ils durent entre 829 000 et 888 000 cycles. Le premier morceau d'un module dure 9,79 M dans le portage, contre 9,94 M dans PCSX2. C'est le modèle du lecteur ; une règle globale est à tirer du code de PCSX2.
  2. Le temps du chargeur de l'IOP entre deux lectures : 4,2 M cycles de plus dans PCSX2 avant la lecture d'un secteur (1768201), et environ 1,9 M entre deux modules. C'est le code du chargeur et du démarrage des modules, que l'IOP de PCSX2 exécute et que le portage n'exécute pas. Question ouverte : un temps mesuré module par module serait un réglage fichier par fichier (règle 11). Une règle globale voudrait un modèle du coût du chargeur, ou faire tourner ces modules.
  - Règle 5 : la liste a été lue à la main pour classer les écarts. Le banc écrit maintenant les chiffres de recherche de chaque lecture des deux côtés (A775).
- A775 (29/12) : la comparaison des étapes donne les chiffres de recherche de chaque lecture. Pour les lectures contiguës servies par la lecture anticipée (delta 0, secteurs déjà en mémoire), PCSX2 sortait de `cdvdStartSeek` avant d'écrire sa ligne `cdseek`. Le portage les note (buffered 1, recherche 6192 cycles IOP), mais il manquait le côté PCSX2 pour comparer. Durées : un morceau de 8 secteurs prend 916 768 cycles EE dans le portage, contre 829 000 à 888 000 dans PCSX2 ; la lecture de 1768201 prend 508 248 contre 197 398.
  - Règle 5 : la ligne manquante de PCSX2 a été remarquée à la main. Le fork de PCSX2 note maintenant aussi ce cas (`f1d484b`, ligne `cdseek … served`), et la comparaison des étapes le reprend sans changement (A776).
- A776 (29/12) : à chaque morceau contigu d'un module, PCSX2 a 2 secteurs d'avance (lecture anticipée) quand la commande arrive, contre 1 dans le portage. Un morceau de 8 secteurs dure donc 103 600 à 111 000 cycles IOP dans PCSX2, contre 114 600 dans le portage. La cause : l'attente du chargeur entre deux morceaux d'un même fichier dure 15 600 à 16 300 cycles IOP au démarrage dans PCSX2. La valeur mesurée `PS2X_CD_MODULE_GAP`, 12 964, était une médiane mise en commun qui mêlait d'autres lectures. Corrigé : l'écart est mesuré sur les seuls fichiers du chargeur de la référence la plus récente, à chaque passe (`measure_loader_gap`, A777).
  - Ce qui reste entre deux fichiers, c'est le travail du chargeur et le démarrage des modules sur l'IOP : de 75 000 à 524 000 cycles IOP selon le fichier dans PCSX2, presque rien dans le portage. Après 524 000 cycles d'attente, PCSX2 a 16 secteurs d'avance devant 1768201. La question sur la manière de modéliser ce temps (règle 11) est posée.
  - Règle 5 : les écarts entre morceaux ont été calculés à la main à partir de `steps.txt`. La mesure de l'écart du chargeur est maintenant dans le banc.
- A777-A778 (29/12) : les mesures du chargeur ne changeaient rien, pour deux raisons.
  1. Elles s'arrêtaient aux 400 premières lectures, toutes faites par le BIOS. Elles couvrent maintenant les 600 premières vsyncs.
  2. Le chargeur du BIOS de PCSX2 attend 12 964 cycles IOP entre deux morceaux, celui du jeu (après la remise à zéro de l'IOP) 15 625. De plus, des secteurs qui se suivent ne délimitent pas un fichier : MCMAN occupe 1768154 à 1768200, puis MCSERV commence à 1768201.
  - Correction : les mesures portent sur les fichiers que le chargeur du portage lit, avec leurs secteurs tirés de ses lignes `cdmodule`. Valeurs mesurées sur la référence : écart entre morceaux 15 625 cycles IOP ; démarrage en cycles EE de SIO2MAN 598 080, PADMAN 1 862 167, MCMAN 4 192 314, MCSERV 763 912, LIBSD 1 097 246, SDRDRV 706 788, NUSOUND 968 880. CRI_ADXI n'est pas mesurable de cette façon, car c'est une lecture du jeu qui le suit.
  - Règle 5 : la référence de PCSX2 a été lue à la main pour comprendre la mesure. Les bornes des fichiers viennent maintenant du portage lui-même.
- A779 (29/12) : avec l'écart du chargeur à 15 625 et le démarrage de 7 modules mesurés sur les fichiers du portage, la dérive du démarrage n'est plus que de −0,11 trame jusqu'à la fin de CRI_ADXI (contre −2,14). Il restait −0,52 trame avant l'ajout de 0x10e660 : le démarrage de CRI_ADXI, le dernier module, que le jeu ne fait pas suivre d'une lecture. Son démarrage est maintenant mesuré jusqu'à l'étape suivante du jeu, le gestionnaire ajouté : 3 076 564 cycles EE (A780).
  - Règle 5 : `steps.txt` a été lu à la main ; la mesure du dernier module est maintenant dans le banc.
- A780 (29/12) : avec CRI_ADXI mesuré, la dérive du démarrage n'est plus que de −0,11 trame à l'ajout de 0x10e660. Mais cet ajout tombe à la vsync 147 dans PCSX2 et à la 148 dans le portage : c'est la grille des vblanks du portage qui est décalée par rapport au jeu. Une cause est tirée du code de PCSX2 : avant que le jeu appelle SetGsCrt, PCSX2 tourne à 60,00 Hz exactement (`GetVerticalFrequency`, mode `Uninitialized` ; vsyncs espacées de 4 915 200 cycles EE). Le moteur, lui, tournait à 59,94 Hz (4 920 115). Règle (moteur, `PS2X_FIELD_UNSET_60`, dans `PS2X_PCSX2_LIKE`) : 60,00 Hz tant que le jeu n'a pas fixé sa fréquence (A781).
  - Règle 5 : l'espacement des vsyncs a été lu à la main dans le journal de PCSX2. À ajouter à la remontée : comparer l'espacement des vblanks des deux côtés au démarrage, et la phase de la grille à la première étape commune.
- A781-A782 (29/12) : avec `PS2X_FIELD_UNSET_60`, les vblanks du démarrage sont espacées de 4 915 200 cycles EE des deux côtés. Reste le décalage de la grille : le portage n'a pas de BIOS, donc son jeu commence au cycle 0, alors que celui de PCSX2 commence à un autre endroit de sa trame. À la lecture 1768242, la vblank suivante vient 1 658 856 cycles plus tard dans PCSX2 et 3 540 392 dans le portage.
  - Règle (moteur, `PS2X_BOOT_VBLANK_PHASE`) : le cycle de la première vblank du portage. Le banc le mesure à chaque passe (`follow_steps`, fichier `runs/<jeu>/boot_phase.txt`) et le donne à la passe suivante : 3 033 664 (A783).
  - Règle 5 : la phase et l'espacement des vblanks sont maintenant dans la ligne `STEPS` de la remontée.
- A783 (29/12) : avec `PS2X_BOOT_VBLANK_PHASE=3033664`, le portage s'est bloqué au démarrage. Sa première vblank tombait avant une trame entière, et la recherche de « la vblank d'avant » passait sous le cycle 0 puis bouclait sans fin (cd.cpp, trois boucles). Le passage a été arrêté par le fichier `stop`. Correction du moteur : la vblank d'avant ne descend jamais sous le cycle 0.
  - Règle 5 : le blocage a été vu à la main, la sortie restant immobile pendant 10 minutes. Le banc arrête maintenant seul un portage dont le journal ne bouge plus pendant 120 s, et déclare la passe « NOT VALID: the port HUNG ».
- A784 (29/12) : la phase de la première vblank a convergé. À la lecture 1768242, la vblank suivante vient 1 658 856 cycles plus tard des deux côtés, et la dérive jusqu'à l'ajout de 0x10e660 est de −0,11 trame. Défaut du banc trouvé en lisant le journal de la passe de moment : cette passe tournait avec `--field-per-frame`, l'option par défaut de l'ancien circuit, qui retient une vblank tant que le thread du jeu tourne, ce que PCSX2 ne fait jamais. La passe de suivi, elle, tournait sans cette option. Dans la passe de moment, la vblank 26 du portage arrivait donc une trame trop tard (130,86 M cycles au lieu de 125,91 M). Corrigé : l'option est coupée pour toutes les passes du suivi (A785).
  - Règle 5 : le journal a été lu à la main. À ajouter : la remontée compare les réglages de la passe de moment avec ceux de la passe de suivi, et signale toute différence.
- A785-A786 (29/12) : avec toutes les passes aux mêmes réglages, la première différence reste à la vsync 148. L'installation native de `sceGsSyncVCallback` est maintenant notée comme l'étape « add 2 0x12cf40 » (A786), et la comparaison des étapes la retrouve seule : la dérive grandit le plus entre « add 0 0x10e660 » et « add 2 0x12cf40 », de −2,70 M cycles EE (−0,46 trame, le portage plus rapide). Dans PCSX2, entre ces deux étapes, le jeu se lie à padman (0x80000100 et 0x80000101) puis lui envoie 10 requêtes, de 270 000 à 357 000 cycles EE chacune jusqu'à la réponse, sauf les deux premières, d'environ 14 000. Le portage, avec libpad natif, n'en envoie aucune. Le moteur note maintenant chaque appel natif de libpad (`event padcall`, A787).
  - Règle 5 : les requêtes RPC ont été lues à la main dans le journal de la fenêtre de PCSX2. À ajouter aux étapes : les requêtes RPC des deux côtés.
- A787 (29/12) : entre les deux étapes, le portage appelle `scePadInit` puis 8 fois `scePadPortOpen` (2 ports × 4 emplacements), le tout dans le même instant. Dans PCSX2, chaque appel attend la réponse de padman : 10 requêtes, `scePadInit` en envoyant 2.
  - Règle (moteur, `PS2X_PAD_RPC_TIMES`, option 1, mesurée) : `scePadInit` et `scePadPortOpen` bloquent leur thread le temps mesuré sur la référence. Ce temps va de l'envoi de la requête (paquet SIF1 `8000000a` vers un client lié à 0x80000100 ou 0x80000101) jusqu'au transfert SIF0 de la réponse. Les requêtes sont appariées aux appels du portage en partant de la fin, et la première fonction prend les requêtes en trop. Valeurs mesurées sur la fenêtre : `scePadInit` 284 037 cycles EE, `scePadPortOpen` 366 744. La référence garde maintenant les liaisons SIF (`80000009`) et les transferts SIF0 (A788).
  - Règle 5 : les appels de libpad et les requêtes ont été appariés à la main. Le banc fait maintenant cet appariement et cette mesure seul.
- Décision du 29/12 : faire tourner le vrai IOP dans le moteur, réservé au banc, au lieu d'empiler des temps mesurés. L'option 1 (temps de l'IOP mesurés sur PCSX2) imite sans expliquer, et ses valeurs varient déjà d'un cas à l'autre : les 8 `scePadPortOpen` attendent de 270 000 à 367 000 cycles, alors qu'une médiane est donnée. Le risque est le même que celui des tolérances : une valeur fausse qui passe inaperçue.
  - Méthode (licence) : PCSX2 est sous GPL v3, BozoEngine sous MIT. Le code de l'IOP s'écrit à partir de la documentation du matériel (le processeur de l'IOP est celui de la PS1, documenté publiquement) ; PCSX2 sert seulement de référence pour vérifier les comportements et les temps, sans reprendre la structure de son code. Le banc vérifie le résultat : les temps mesurés par l'option 1 deviennent les valeurs attendues.
  - Étapes : le processeur de l'IOP et son décompte de temps ; le démarrage de son noyau à partir du BIOS (le banc en a déjà un pour PCSX2) ; le SIF, l'échange avec l'EE ; puis, une par une, la coupure des bibliothèques natives du portage (manette, disque, son), pour que les bibliothèques du jeu parlent au vrai IOP ; enfin le matériel autour (lecteur, SIO2 et manette, puce son), avec ses temps. Le portage normal ne change pas et ne demande pas de BIOS.
  - À revoir avant toute proposition aux mainteneurs : les parties du moteur qui suivent déjà de près le code de PCSX2 (le modèle du lecteur, `pcsx2Read`), à réécrire de la même façon, à partir de la documentation.
- A788 (29/12) : avec `PS2X_PAD_RPC_TIMES`, la dérive entre l'ajout de 0x10e660 et celui de 0x12cf40 passe de −2,70 M à −0,47 M cycles EE ; elle vaut −0,19 trame à « add 2 0x12cf40 ». La première différence reste à la vsync 148. Mesure de `scePadInit` sur la référence entière : 2 082 597 cycles, contre 284 037 sur la fenêtre. L'appariement depuis la fin donne à `scePadInit` toutes les requêtes à padman qui la précèdent. C'est le signe que cette mesure est une imitation, pas une règle expliquée.
  - Décision révisée le même jour : la charte de BozoEngine (`docs/PLAN.md`, `docs/native-irx.md`) exclut tout modèle du matériel, tout interpréteur et tout firmware : « BozoEngine does not take emulation back ». Le vrai IOP n'entre donc pas dans le moteur, même réservé au banc. Voie proposée : des temps expliqués au niveau de l'appel de bibliothèque, tirés du comportement des pilotes (par exemple padman qui répond à chaque passage de sa tâche), plus la détection par le banc de toute valeur mesurée qui varie sans explication. En attente de validation.
  - Règle 5 : `steps.txt` lu à la main ; la dérive et l'étape où elle grandit sont déjà données par la ligne `STEPS`.
- IOP émulé pour le banc (29/12, lancé) : la question de la forme (compilé de base et allumé par une variable, composant séparé ou branche dédiée) est posée aux mainteneurs dans une issue (suite de #318). Règle de construction, pour que les trois formes restent possibles : tout le code de l'IOP vit dans `runtime/bench_iop`, et le moteur ne le touche que par des points de branchement identifiés, jamais par des morceaux dispersés.
  - Fait : le processeur R3000A (`iop_cpu`), écrit à partir de la documentation du matériel, avec ses délais de chargement et de branchement et ses exceptions ; la carte mémoire de l'IOP (`iop_bus` : 2 Mo de RAM, la ROM du BIOS, le scratchpad, les registres non encore servis notés au premier accès) ; un test du processeur (boucle, délai de branchement, délai de chargement, exception BREAK : bons). Prochaine étape : démarrer le BIOS de l'IOP seul (`boot_test`) pour voir quels périphériques son code demande, puis les écrire un par un.
  - Premier démarrage (29/12) : le processeur de l'IOP exécute le code de démarrage du BIOS PAL (SCPH-70004 v12). Il règle le contrôleur mémoire, les canaux DMA, les compteurs et le lecteur (0x1f402005), copie le noyau de l'IOP en RAM et y tourne. Au bout de 20 millions de cycles, il attend en 0x00016c3c, sur les registres du SIF (0x1d000020, 0x1d000060) : l'échange avec l'EE. 77 registres matériels sont touchés et non encore servis. Prochaine étape : les périphériques dans l'ordre où le démarrage les demande (contrôleur d'interruptions, compteurs, DMA, puis le SIF branché sur l'EE du portage).
- Mises à jour des forks (29/12) : le moteur fusionne BozoEngine 0.7.118 (20 commits). Le correctif `texture_replace` du portage est refait sur la nouvelle version : la restauration de l'alpha des remplacements se fait avant les niveaux DDS. Le portage fusionne les 184 commits de TheBozos/SoulCaliburIII_Recomp (`162b21e`). Les conflits sont résolus en gardant la nouvelle organisation (`memory::*`, emplacements de films) et les ajouts du banc : `clockNow` et la dérive d'horloge, le journal des scènes « ended », le film THX du banc, la préparation Sofdec par emplacement, avec son état écrit à l'adresse de l'emplacement. A790 (avant fusion) et A791 (après fusion) donnent exactement le même résultat qu'A788 : première différence à la vsync 148, dérive de −0,19 trame à « add 2 0x12cf40 ». Pas de régression. PCSX2 et le portage ouvrent leurs fenêtres malgré le pilote NVIDIA mis à jour sans redémarrage.
  - Démarrage complet de l'IOP (29/12) : avec le contrôleur d'interruptions, les six compteurs et les registres du SIF, le code du BIOS attend le drapeau d'initialisation de l'EE (MSFLG 0x10000), comme sur la console. Une fois ce drapeau donné, il démarre son noyau et ses modules. Il annonce sa fin de démarrage à l'EE (SMFLG 0x70000 : SIF prêt, commandes prêtes, démarrage terminé ; tampon de commandes à 0x19600), puis se met dans sa tâche d'attente (0x3a68). Prochaine étape : le DMA du SIF (canaux 9 et 10) et son raccordement au côté EE du moteur, pour que les demandes du jeu (RPC) arrivent au vrai IOP. Les vblanks sont aussi à envoyer à l'IOP.
  - DMA du SIF et premier échange avec l'IOP (29/12) : le contrôleur DMA de l'IOP est écrit (`iop_dma` : les 14 canaux, DPCR/DICR et DPCR2/DICR2, avec les interruptions de fin de canal ; SIF0 et SIF1 ne peuvent pas être masqués). SIF0 (canal 9) lit sa chaîne d'étiquettes dans la RAM de l'IOP et remet chaque envoi au côté EE ; SIF1 (canal 10) lit la sienne dans la file que remplit l'EE. Les autres canaux (lecteur, SPU2, SIO2, DEV9) sont notés au premier départ, pas encore modélisés. Les transferts sont instantanés pour l'instant ; leur durée sera mesurée contre PCSX2.
    - Correction de l'entrée précédente : 0x3a68 n'était pas la tâche d'attente, mais la boucle où le noyau s'arrête après une panique (« panic ! Thread DORMANT ! », exception BREAK à 0xbce0, cycle 76 millions). Cause : une interruption prise entre un saut et son créneau de retard enregistrait le créneau comme adresse de retour au lieu du saut. Au retour, le saut était perdu : la tâche d'attente (`j .` en 0xae94) tombait dans la fonction suivante, puis le noyau ne trouvait plus de tâche prête. Corrigé ; nouveau test du processeur (`irq_delay_test` : échoue sur l'ancien code, passe sur le nouveau). L'IOP tourne maintenant 300 millions de cycles dans sa vraie tâche d'attente (0xae94), sans panique.
    - Échange complet (`boot_test`, IOP_SIFTEST=1) : le côté EE est joué comme le font les bibliothèques de l'EE. Il envoie l'initialisation des commandes (SIF_CMD_INIT_CMD, opt 0), puis celle des RPC (opt 1, que les serveurs de l'IOP attendent), puis une demande de liaison RPC. L'IOP répond par SIF0 (SIF_CMD_RPC_END) avec l'adresse du serveur : LOADFILE (0x80000006) en 0x1ca68, FILEIO (0x80000001) en 0x41330, IOPHEAP (0x80000003) en 0x417e8.
    - Point de temps relevé : deux paquets envoyés coup sur coup, sans laisser tourner l'IOP entre les deux, cassent l'échange (le second écrase le premier dans le tampon avant son traitement). Sur la console, la durée du transfert les sépare. La durée des transferts SIF est donc à modéliser, et à vérifier contre PCSX2.
    - Prochaine étape : la classe `Iop` (processeur, mémoire, périphériques, avancés au rythme des cycles de l'EE), les vblanks envoyés à l'IOP, puis le point de branchement côté EE du moteur : les appels système SIF de l'EE (sceSifSetDma, sceSifDmaStat, sceSifSetDChain, sceSifGetReg/SetReg) et l'interruption DMAC du canal SIF0, sous la variable du banc.
    - Règle 5 : les exceptions inattendues de l'IOP (ni interruption ni appel système) sont maintenant écrites dans le journal avec leur adresse, leur cycle et ra. Le relevé « où est le processeur » (IOP_TIMELINE) et la trace par instruction (IOP_TRACE) sont dans `boot_test`. Une panique du noyau de l'IOP se voit donc sans lecture à la main.
  - Classe `Iop` et branchement sur le moteur (29/12) : `iop` regroupe le processeur, la mémoire et les périphériques, avancés au rythme de l'EE (cycles EE / 8). Elle offre côté EE les services du noyau de l'EE pour le SIF : sceSifSetDma (chaque transfert devient une étiquette de l'IOP suivie des données ; INT_O et ERT terminent la chaîne de l'IOP), sceSifDmaStat, sceSifSetDChain (le canal SIF0 de l'EE armé), sceSifGetReg/SetReg (registres du SIF et registres propres au noyau). Le canal SIF0 de l'EE écrit dans la mémoire de l'EE ce que l'IOP envoie et lève l'interruption DMAC 5 ; quand il n'est pas armé, le canal 9 de l'IOP attend. Test `iop_sif_test` par ces seuls services : liaison à LOADFILE répondue (serveur en 0x1ca68).
    - Le moteur ne touche l'IOP que par `bench_iop/engine_link` (PS2X_BENCH_IOP=<image du BIOS> ; sans elle, rien ne change). Points de branchement : les appels système du SIF (0x6b, ±0x76 à ±0x78, 0x79, 0x7a) avant ceux du noyau et des bibliothèques ; les registres 0x1000f200 à 0x1000f260 ; l'interruption DMAC (bit de D_STAT puis interruption) ; une échéance du noyau qui fait tourner l'IOP tous les 2048 cycles EE ; les débuts et fins de vblank envoyés à l'IOP (nouveau crochet de fin de vblank dans le noyau). Les bibliothèques qui parlent à l'IOP sont laissées au code du jeu (PS2X_NO_NATIVE avec sif, pad, cd, mc, snd).
    - A792 lancé : premier passage du portage avec l'IOP émulé, pour voir où le jeu s'arrête. Le prochain périphérique attendu est le lecteur CDVD de l'IOP : la réinitialisation de l'IOP par le jeu charge ses modules depuis le disque.
    - Règle 5 : les appels système et registres que l'IOP du banc ne sert pas encore sont écrits dans le journal (« not modelled »), ainsi que les envois SIF0 hors de la mémoire de l'EE.
  - Lecteur CDVD de l'IOP (29/12, `iop_cdvd`) : les registres 0x1f402004 à 0x1f40203f, réécrits d'après le comportement de PCSX2 (CDVD.cpp). N-commandes : nop, reset, standby, stop, pause, seek, lectures CD, CDDA et DVD, table des matières, clé du disque (zéros, noté), vitesse. Leur fin lève la ligne 2 de l'IOP, avec la raison dans 0x08 ; une raison déjà en attente ne relève rien, comme dans PCSX2. S-commandes : version du mécanisme, horloge, NVM, paramètres de région, blocs de configuration (bit 0x80 du deuxième bloc mis en démarrage rapide, comme PCSX2 avec -fastboot), étapes d'authentification (répondues comme faites, notées). Temps du lecteur, en cycles de l'IOP : démarrage de la rotation, recherches longues et courtes, latence de rotation, temps d'un secteur selon le réglage du moteur (CLV ou CAV), lecture anticipée de 16 secteurs, remise de chaque secteur au canal DMA 3 (12 cycles par mot), en attente si le canal n'est pas prêt. Les secteurs DVD sont remis en 2064 octets (identifiant, numéro + 0x30000, puis les données).
    - Le disque est celui du moteur (l'image du jeu), ouvert par `engine_link`. La NVM vient de PS2X_BENCH_IOP_NVM (le .nvm que PCSX2 garde à côté de son BIOS) ; sans elle, la configuration se lit comme des zéros (noté dans le journal). Question pour Harry : où est le .nvm du PCSX2 du banc.
    - Vérifié : démarrage du BIOS et liaison RPC inchangés avec le lecteur présent. Le démarrage atteint l'initialisation des commandes plus tôt (1,2 million de cycles au lieu de 2,5) : le BIOS n'attend plus un lecteur qui ne répondait pas. A793 lancé (lecteur présent, lectures notées par PS2X_BENCH_IOP_CDLOG).
    - Règle 5 : chaque commande, sous-commande ou registre du lecteur non servi est noté une fois dans le journal (« CDVD … not modelled ») ; chaque lecture du disque l'est aussi avec son secteur et son cycle (PS2X_BENCH_IOP_CDLOG).
  - A792 à A794 (29/12) : premiers passages du portage avec l'IOP émulé (natifs sif, pad, cd, mc, snd coupés : les bibliothèques du jeu parlent à l'IOP). A792, sans lecteur : l'IOP démarre, puis le jeu attend une réponse RPC qui ne vient pas. A793 n'a pas tourné (la VM ne répondait pas en SSH), A794 le refait. A794, avec le lecteur : le jeu redémarre l'IOP, qui charge ses modules depuis le disque (46 lectures : 16, 257, 260, puis la zone des modules vers 1 768 000). Le jeu atteint 4 images, puis attend : le pilote son de l'IOP écrit dans les registres du SPU2 (0x1f900000 à 0x1f9007ca) et lance les DMA 4 et 7 (cœurs 0 et 1), qui ne finissent jamais faute de SPU2 émulé. Prochaine étape : le SPU2 (registres, mémoire, DMA, ADMA, interruptions, avancée des voix sans mixage).
    - Fichiers du BIOS : le PCSX2 du banc garde à côté de son BIOS (~/.config/PCSX2/bios) la NVM, la version du mécanisme (.mec), ROM1 et ROM2 (et EROM). Ils sont copiés dans sc3-bench/bios, à côté du BIOS du banc, et l'IOP émulé les charge comme PCSX2 : même nom, autre extension. ROM1 et ROM2 sont à 0x1E000000 et 0x1E400000 ; le BIOS y cherche des modules. Une première version lisait ROM1 comme des zéros : corrigé.
  - SPU2 de l'IOP (29/12, `iop_spu2`), réécrit d'après le comportement de PCSX2 (pcsx2/SPU2). Registres des deux cœurs (voix, mixage, zone d'effets, transferts), volumes et bloc S/PDIF, mémoire son de 2 Mo (avec les blocs que le BIOS y laisse en 0x2800 et 0xe870). Tick à 48 kHz (768 cycles de l'IOP) : clés on et off, décodage ADPCM de chaque voix avec ses drapeaux de boucle (ENDX), hauteur (et sa modulation PMON), enveloppe ADSR, interpolation gaussienne, volumes, mixage des cœurs, effets (réverbération et sa zone de travail, filtres de rééchantillonnage calculés comme l'AVX2 de PCSX2). Les sorties des cœurs sont écrites en mémoire son, et les zones d'entrée sont remplies par l'AutoDMA. Interruption (ligne 9 de l'IOP) quand IRQA est touché par une voix, un transfert, les effets, une sortie ou une entrée. DMA 4 et 7 : 24 cycles par demi-mot, par blocs de 256, avec la progression de MADR et la fin du canal ; AutoDMA des films. Le son est calculé mais pas joué.
    - Table d'interpolation : reconstruite par la formule publiée (noyau gaussien), identique valeur pour valeur à celle de PCSX2 (somme de contrôle vérifiée par le test).
    - Test `spu2_test` : table, voix jouée jusqu'à sa fin (ENDX, enveloppe arrêtée), interruption à IRQA, DMA 4 de 512 demi-mots finie à 512 × 24 cycles exactement, données en mémoire son : bons.
    - Différence connue avec PCSX2, à traiter par le banc : PCSX2 a fait tourner le SPU2 pendant tout le démarrage de son BIOS, son compteur de ticks (qui place la zone d'effets) ne part donc pas de zéro au début du jeu.
    - A796 lancé : même passage qu'A794, avec le SPU2.
    - Règle 5 : les clés on et off et les transferts AutoDMA sont notés dans le journal avec PS2X_BENCH_IOP_SPULOG (cœur, voix, adresse, hauteur, tick), comme les notent les événements du PCSX2 du banc ; tout registre ou mode du SPU2 non servi est noté une fois.
  - A796 (29/12, moteur f42ff3c) : avec le SPU2, le pilote son de l'IOP s'initialise (clés off puis on des 48 voix sur le bloc de silence en 0x5000) et les échanges RPC continuent bien plus loin. Le jeu lit SYSTEM.CNF, la racine et ses fichiers par le lecteur émulé, et 794 paquets SIF sont échangés. Il s'arrête ensuite sur une RPC sans réponse : le serveur 0x90000200, fonction 0x40c, appelé juste après ses fonctions 2 et 0x403. Le serveur attend le SIO2 (0x1f808200 à 0x1f808268, encore simple mémoire), c'est-à-dire la manette et la carte mémoire. Prochaine étape : le SIO2, avec la manette et la carte mémoire. La carte doit être la même image que celle du PCSX2 du banc.
    - Règle 5 : la RPC sans réponse se lit dans le journal (dernier paquet EE->IOP sans IOP->EE correspondant, avec son serveur et sa fonction) ; les registres du SIO2 touchés sont notés au premier accès.
  - SIO2 de l'IOP (29/12, `iop_sio2`), réécrit d'après le comportement de PCSX2 (pcsx2/SIO). Registres 0x1f808200 à 0x1f808280 : file de commandes, réglages des ports, octets entrants et sortants, état, interruption ligne 17 au départ du transfert. DMA 11 et 12, avec leur fin après un mot par cycle, comme PCSX2. Port 1 : une DualShock 2 (numérique, puis analogique et pressions selon ce que demande le jeu, commandes 0x40 à 0x4F). Port 2 : rien, comme le PCSX2 du banc (Pad2 : None). Carte mémoire du port 1 : image de 8 Mo avec ECC, lue et écrite en place (écriture flash : seuls des bits passent à zéro ; effacement par blocs de 16 pages). Port 2 sans carte. Pas de multitap.
    - La manette du port 1 est alimentée à chaque début de vblank par l'entrée du banc (le script de manette, à la même clé que la bibliothèque native), convertie au mot de boutons et aux pressions de PCSX2.
    - La carte est la même que celle du PCSX2 du banc : replay.py la construit à partir des sauvegardes du jeu (comme son Mcd001.ps2), une par passage, et la donne au portage (PS2X_BENCH_IOP_CARD).
    - Test `sio2_test` : interrogation de la manette en mode numérique (0x41, 0x5a, boutons), port 2 vide (0xff, port 2 absent dans l'état), géométrie de la carte (pages de 512 octets, blocs de 16, 16 384 pages et leur XOR), interruption au départ : bons.
    - A797 lancé.
    - Règle 5 : toute commande de carte non servie est notée dans le journal ; la carte utilisée (ou son absence) est écrite au démarrage.
    - Règle 5 : chaque paquet de commande SIF est noté dans les deux sens avec PS2X_BENCH_IOP_SIFLOG (identifiant, premiers mots, cycle de l'IOP) : une RPC sans réponse se voit dans le journal.
  - A797 à A801 (29/12) : même arrêt avec le SIO2 (3 images, RPC 0x40c au serveur 0x90000200 sans réponse). Suivi de l'IOP ajouté : PS2X_BENCH_IOP_TIMELINE=<n> écrit tous les n vblanks où en est l'IOP (pc, ra, sp, EPC, SR, I_STAT, I_MASK, interruptions prises, DICR et DICR2, transferts DMA finis par canal), et PS2X_BENCH_IOP_DUMP=<fichier> y écrit sa mémoire. Résultat : l'IOP reste dans son gestionnaire d'interruptions DMA (SR montre les interruptions coupées, aucune interruption prise ensuite). Le module son du jeu (nuSound, par libsd) relance un transfert d'AutoDMA sur le canal 4 à chaque fin, et chaque transfert finit en ~318 cycles : environ 2 300 par vblank, la boucle ne sort jamais. Les départs DMA du SPU2 notés (A801) montrent BCR = 0x00000010 : 16 mots par bloc, mais 0 bloc. libsd écrit le nombre de blocs seul, par un demi-mot en 0x1f8010c6 ; les registres DMA de l'IOP du banc ne prenaient que des mots entiers, ce demi-mot tombait dans TADR. Corrigé : accès par octet et demi-mot aux registres DMA (l'octet ou le demi-mot remis à sa place dans le mot ; une écriture partielle de DICR n'acquitte pas les drapeaux qu'elle ne couvre pas). Test `dma_test` : bon ; les autres tests de l'IOP restent bons. A802 lancé.
    - Règle 5 : les départs DMA du SPU2 (canal, CHCR, BCR, MADR, ADMAS, TSA, cycle) sont notés avec PS2X_BENCH_IOP_SPULOG (les 40 premiers, puis un sur 2 000) ; la position de l'IOP et ses compteurs d'interruptions et de transferts avec PS2X_BENCH_IOP_TIMELINE.
  - A802 (29/12, moteur 256fa26) : avec les accès par demi-mot, le jeu ne bloque plus : 600 images (fin demandée), AutoDMA des deux cœurs suivie, l'IOP prend ses interruptions normalement. La comparaison n'a vu aucune image : le crochet de début de vblank de l'IOP remplaçait celui qui écrit les mots surveillés (PS2X_WATCH_AT_VBLANK). Corrigé (51bb706) : le crochet déjà posé est gardé et passe en premier. Vitesse notée : 11,6 images/s avec l'IOP émulé et ses journaux. A803 lancé (suivi de partie20, première comparaison avec PCSX2 par l'IOP émulé).
    - Règle 5 : une passe de suivi qui ne trouve aucune ligne « [bench] vblank » dans le journal du portage le dit (« 0 frames ») ; c'est ce qui a montré le crochet remplacé.
  - A803 (29/12, moteur 51bb706) : première comparaison avec PCSX2 par l'IOP émulé. 78 images suivies ; première différence à la vsync 148 de PCSX2 (image 70 du portage) : compteur 2 chez PCSX2, 1 dans le portage. Le premier gestionnaire ajouté par le jeu (0x10e660) arrive à la vsync 147 chez PCSX2, 148 dans le portage : le portage a une vsync de retard pendant le démarrage. Pistes, dans l'ordre : l'IOP de PCSX2 a déjà fait tourner son BIOS avant le jeu, pas celui du banc ; les transferts SIF instantanés ; le rythme de l'IOP calé sur les cycles EE du portage. Le processeur de l'IOP compte 1 cycle par instruction, comme le recompilateur de PCSX2 (aucune pénalité ajoutée), mais PCSX2 ne teste les interruptions qu'en fin de bloc.
    - Règle 5 : la différence et son contexte (vsyncs, gestionnaires, pas de temps) sont écrits par la passe de suivi elle-même (trace/timing_473e08).
  - Lectures du disque comparées (29/12) : chez PCSX2, à partir du premier redémarrage de l'IOP par le jeu, les lectures sont les mêmes que dans le portage, dans le même ordre (16, 257, 260, 1 768 005…). Avant, PCSX2 lit l'ELF du jeu par son BIOS (secteurs 1 588 648 à 1 591 107) ; le portage le charge lui-même. Écarts de temps entre lectures, en cycles de l'IOP :
    - Première lecture : chez PCSX2, la tête part de 1 591 108, juste après l'ELF (recherche longue, 3,69 M) ; dans le banc, elle partait de 0 (1,11 M). Corrigé (1751f7c) : le lecteur commence après l'ELF de démarrage, trouvé par BOOT2 dans SYSTEM.CNF, disque en rotation. A804 : départ à 1 591 108, la première lecture prend le même temps que chez PCSX2.
    - Entre la lecture 1 768 139 et la suivante (16) : +3,16 M dans le portage. Cause trouvée : le jeu se lie au serveur 0x80000592 et, tant que le module n'est pas prêt, attend par une boucle de 0x100000 tours (7 instructions, en 0x429cf8) avant de réessayer. Chez PCSX2, cette attente prend 8,39 M cycles EE (8 par tour, le coût de ses instructions) ; dans le portage, 33,7 M (32 par tour : le coût forfaitaire d'un saut arrière du modèle de temps habituel). Le coût par instruction de PCSX2 existe déjà (`PS2X_CONSOLE_TIMING`, 24/12), avec le facteur 1 : PCSX2 double le coût quand le bit DIE de COP0 Config est à 0, et la mesure (8 par tour) montre qu'il est à 1. A805 lancé avec `PS2X_CONSOLE_TIMING=1` et `PS2X_CONSOLE_TIMING_DIE=1`.
    - Règle 5 : `boot ELF … (the drive starts after it)` est écrit au démarrage ; les lectures du portage (PS2X_BENCH_IOP_CDLOG) et celles de PCSX2 (cdread de son journal d'événements) se comparent lecture par lecture, avec leur cycle de l'IOP.
  - A805 (29/12, moteur 1751f7c, `PS2X_CONSOLE_TIMING=1`, `PS2X_CONSOLE_TIMING_DIE=1`) : l'écart de +3,16 M de la boucle d'attente disparaît. Sur les 46 lectures communes, le portage est maintenant plus rapide de 0,60 M cycles de l'IOP au total, dont −0,51 M avant la lecture 259 (travail de l'EE entre deux fichiers) ; les autres écarts restent sous 22 000 cycles (lectures suivies : −19 500 par paquet de 8 secteurs à vérifier côté lecteur). La première différence reste à la vsync 148 (image 64 du portage) : l'ajout de 0x10e660 arrive une vsync après PCSX2 ; dérive entre les deux premières étapes −0,03 trame.
    - À faire : le facteur 1 vient d'une mesure ; PCSX2 le tire du bit 18 de COP0 Config (DIE), que le BIOS met à 1. Le moteur doit le prendre de la même source plutôt que d'une variable.
    - Règle 5 : la comparaison des lectures est maintenant faite par la passe de suivi elle-même quand PS2X_BENCH_IOP_CDLOG est donné (« disc reads: … », les plus grands écarts entre lectures, en cycles de l'IOP).
  - Facteur DIE (29/12, moteur 557b079) : sans `PS2X_CONSOLE_TIMING_DIE`, le moteur lit maintenant la valeur de COP0 Config que le BIOS du banc pose au démarrage (son premier `mtc0 rt, $16`, en 0x808 du BIOS SCPH-70004 : 0x73003, DIE à 1), comme PCSX2 la reçoit. Sans BIOS donné : la valeur de démarrage de PCSX2 (0x440, DIE à 0). Variable gardée pour forcer. A806 : même passage qu'A805 sans la variable, doit donner le même résultat (recompilation complète, recomp.h touché).
  - Écart de 148 repris : entre la lecture 1 768 000 et l'ajout de 0x10e660, les échanges SIF du portage tombent aux mêmes intervalles que chez PCSX2 (première réponse 0,432 M contre 0,429 M cycles de l'IOP ; requêtes à padman espacées de 34 000 à 50 700 cycles des deux côtés, à moins de 2 000 près). L'ajout de 0x10e660 vient donc au même moment, compté depuis la lecture. Ce qui diffère, c'est la grille des vblanks : chez PCSX2, 4 915 200 cycles avant SetGsCrt (60 Hz exactement), dans le portage 4 920 115. La règle `PS2X_FIELD_UNSET_60` et la phase de la première vblank (`PS2X_BOOT_VBLANK_PHASE`) existent, mais les passes avec l'IOP émulé tournaient sans `PS2X_PCSX2_LIKE`. A807 : A806 avec `PS2X_PCSX2_LIKE=1` (les règles du noyau de l'EE ; celles des bibliothèques natives coupées n'agissent plus).
    - Règle 5 : les intervalles SIF ont été comparés à la main. À ajouter à la remontée : les paquets SIF des deux côtés, appariés dans l'ordre, avec leurs écarts, comme les lectures du disque.
  - Paquets SIF comparés (29/12, A805) : sur 45 paquets de l'EE vers l'IOP appariés dans l'ordre, le portage est en avance de 0,60 M cycles de l'IOP, dont 0,51 M avant la liaison au serveur 0x80000001. Puis les deux côtés divergent au paquet 46 : PCSX2 se lie au serveur 0x80000595 de libcdvd (commandes N) et l'appelle (fonction 1), puis lit 2 secteurs en 299 615 ; le portage appelle directement le serveur 0x80000597 (recherche de fichier). Cause : l'override de `sceCdRead` du portage (sc3_loads.cpp) appelle la bibliothèque par `callLibrary`, qui lançait la version native du moteur même quand PS2X_NO_NATIVE laisse cette bibliothèque au code du jeu. La lecture ne passait donc pas par l'IOP. Correction du moteur (496e6c5) : un override qui appelle une bibliothèque laissée au code du jeu par PS2X_NO_NATIVE lance le code du jeu à cette adresse. Cela s'applique aussi aux passes sans IOP émulé qui coupent libc et libm : un override qui les appelle passe par le code du jeu, comme dans PCSX2.
    - Règle 5 : la remontée compare maintenant seule les paquets SIF des deux côtés (PS2X_BENCH_IOP_SIFLOG) : nombre de paquets identiques dans l'ordre, premier paquet différent, plus grands écarts entre paquets en cycles de l'IOP.
    - A806 (DIE tiré du BIOS) en cours ; A807 (A806 avec `PS2X_PCSX2_LIKE=1`) prendra aussi cette correction.
  - Vitesse de l'IOP émulé (29/12, demandée par Harry : plus le banc est lent, plus les résultats tardent). Mesures (A809-A810, 600 images de partie20) : portage natif 835 images en 15 s ; avec l'IOP émulé 877 images en 83 s. Outils de mesure ajoutés : `--follow-run-on` (la passe de suivi va jusqu'au bout au lieu de s'arrêter à la première différence) et `PS2X_BENCH_IOP_PROFILE=1` (toutes les 50 vblanks : temps réel, temps dans l'IOP et dans ses ticks son, instructions exécutées, cycles d'attente sautés, endroits de l'IOP, temps par registre). Changements, chacun vérifié sans effet sur le résultat :
    - Périphériques avancés seulement à leur prochain événement (interruption, fin de transfert, tick son) et à chaque accès à un registre, au lieu de chaque instruction ; mémoire et ROM lues sans appel. Sorties du démarrage du BIOS (`boot_test`, trois réglages) identiques octet pour octet ; tous les tests de l'IOP bons.
    - Boucle d'attente du noyau de l'IOP (`j .` suivi d'un nop) comptée d'un coup jusqu'au prochain événement. Test `idle_skip_test` : 150 trames du BIOS avec et sans, même cycle, même pc, mêmes interruptions, mémoire identique ; 5 fois plus rapide.
    - La vraie cause, trouvée par le temps par registre : l'écriture de CHCR du canal SIF0 (0x1f801528) prenait 95 % du temps de l'IOP. Ce n'était pas le transfert mais le journal : sous Wine, chaque écriture sur stderr (un tube vers le banc) est un appel système, et une ligne SIF en faisait 8. Le journal de l'IOP passe par son propre tampon (le descripteur de stderr), écrit d'un coup à chaque vblank, avant les lignes de la vblank ; une ligne SIF est formée en une seule écriture.
    - Résultat (A817) : après le démarrage, 50 trames prennent 0,6 s au lieu de 3,3 à 6,6 s, plus vite que le temps réel ; l'IOP en prend 0,25 s. Comparaison inchangée (même première différence, mêmes lectures et paquets SIF).
    - Défaut connu : si le portage s'arrête net, les lignes de l'IOP de la dernière trame peuvent manquer au journal.
    - Règle 5 : la répartition du temps est écrite par le profil lui-même (PS2X_BENCH_IOP_PROFILE), sans lecture à la main.
  - Vitesse, suite (29/12) : A818 (IOP émulé, 600 images demandées) 877 images en 23 s ; A819 (sans IOP) 835 en 15 s ; A820 (IOP sans ses journaux) 19 s. L'appareil n'est plus avancé à la fin de chaque passage de l'IOP (tous les 2048 cycles EE) : il reste à son dernier événement et rattrapé quand le côté EE l'appelle (vblank, SIF) ; même état au bit près (test de démarrage, même empreinte de mémoire). Le journal de l'IOP n'est plus écrit qu'une fois toutes les 50 vblanks (sans gain mesurable, A822 : 25 s). Écart restant avec le portage sans IOP : environ 4 s sur 877 images, dont une partie vient des journaux de l'IOP.
  - IOP émulé dans les sauvegardes d'état du portage (29/12, Harry : les tests doivent pouvoir repartir près de la différence) : processeur, mémoire, DMA et file SIF, lecteur, SPU2 et sa mémoire son, SIO2 avec la manette et le contenu de la carte mémoire, côté SIF, et l'échéance qui fait tourner l'IOP (reconstruite au chargement par son type). Le BIOS, ROM1/ROM2 et le disque ne sont pas sauvés (ce sont les fichiers du passage). Une sauvegarde faite sans IOP est refusée par un passage avec IOP, et l'inverse aussi. Test `state_test` : 60 trames du BIOS, sauvegarde, 60 de plus ; un IOP neuf chargé de la sauvegarde finit au même cycle, même pc, mêmes interruptions, même mémoire. Sauvegarde de 4,2 Mo.
    - Nouvelle option du banc `--port-state-check F` (avec `--port-follow`) : une sauvegarde du portage à l'image F, puis la passe reprise depuis elle comparée à la passe depuis le démarrage (mémoire de l'EE 30 et 120 images plus loin). A824 lancé sans `--until` : la référence PCSX2 a été refaite en entier (22 467 vsyncs, journal d'événements de 3,5 Go), puis PCSX2 s'est arrêté de répondre à la fin ; passage arrêté par le fichier `stop` de la file. A825 le refait avec `--until 3000`.
    - Règle 5 : la vérification d'une sauvegarde est faite par le banc lui-même (`--port-state-check`).
  - A825 (29/12) : sauvegarde du portage avec l'IOP émulé à l'image 200, passe reprise depuis elle : même mémoire de l'EE que la passe depuis le démarrage aux images 230 et 320. Les tests avec IOP peuvent donc repartir d'une sauvegarde, comme avant.
  - Écart de la vsync 148, avec l'IOP émulé (29/12, A826-A831). La phase des vblanks est maintenant exacte (797 060 cycles de l'ajout de 0x10e660 à la vblank suivante, des deux côtés). Trois causes trouvées en suivant les cycles des vblanks (PS2X_CYCLE_LOG) :
    - Changement de cadence (passage en PAL, au moment de l'ajout du gestionnaire 0x12cf40) : PCSX2 garde l'heure de la vblank déjà en route et n'applique la nouvelle durée qu'à la trame suivante (Counters.cpp UpdateVSyncRate). Le moteur allongeait la trame en cours. Règle `PS2X_FIELD_RATE_KEEP` (dans `PS2X_PCSX2_LIKE`) ; chaque changement est écrit dans le journal (« field rate … next vblank … »). A828 : vblank suivante à 320 817 742, comme chez PCSX2 (4 915 200 après la précédente).
    - Remplissage d'image : l'hôte remplissait chaque image jusqu'à une trame NTSC (`framePeriodCycles`). L'image 2 (91 cycles) a sauté 4,92 M cycles d'un coup, par-dessus la vblank, prise en retard de 2,8 M cycles. La console n'a pas de remplissage : le jeu attend sa vblank lui-même. Règle `PS2X_NO_FRAME_PAD` (dans `PS2X_PCSX2_LIKE`). A830 : vblanks 66, 67, 68 aux mêmes intervalles que PCSX2 (4 915 200 puis 5 898 240). Reste dans le portage (pas encore coupé, il faut d'abord fusionner les 121 commits du dépôt d'origine du portage) : le complément PAL de sc3_frame.cpp, qui remplit une image jusqu'à une trame PAL.
    - Instant de la mesure : PCSX2 compte ses images à la fin de la vblank (VSyncEnd) ; son image 148 se termine après le gestionnaire de la vblank, qui fait passer le compteur 0x473e08 à 2. Le banc relevait les mots surveillés au début de la vblank, avant ce gestionnaire (valeur 1). Corrigé : relevé à la fin de chaque vblank. A831 lancé.
    - Console PAL : le moteur répondait le mode NTSC à `sceGsResetGraph` mode 0 (le mode par défaut de la console), faute de connaître la console. Avec le BIOS du banc, la région est lue dans son ROMVER (« 0200EC20040614 », E : Europe) et la console est PAL.
    - Règle 5 : les cycles des vblanks, les changements de cadence et le ROMVER sont écrits dans le journal du portage.
  - A831 (29/12, moteur 69c30fb) : la différence de la vsync 148 est réglée. La première différence passe à la vsync 158 : le compteur 12 dure 1 vsync chez PCSX2, 2 images dans le portage.
  - Portage : fusion des 121 commits du dépôt d'origine (TheBozos/SoulCaliburIII_Recomp, sans conflit), puis `PS2X_NO_FRAME_PAD` coupe aussi le complément PAL de fin d'image (sc3_frame.cpp). A832 lancé (recompilation complète attendue).
  - A832-A833 (29/12) : la première différence reste à la vsync 158 avec le complément PAL coupé. Cause lue dans les cycles (PS2X_CYCLE_LOG) : la section DI du jeu (4,84 M cycles, connue depuis A760, chez PCSX2 sur la vblank de la vsync 162) tombe dans le portage sur la vblank 77 (vsync 158), dont le gestionnaire passe donc après le relevé : le portage était 2,4 trames en avance. La comparaison des paquets SIF situe l'avance : avant la liaison au serveur 0x80000001, PCSX2 met 1,82 M cycles de l'IOP, le portage 0,08 M. SC3 appelle 3 fois `sceGsSyncV` au démarrage (A237) : la bibliothèque du jeu attend la vblank suivante à chaque appel ; la version native du moteur répondait tout de suite, et le remplissage des images (coupé depuis A830) masquait ce manque. Règle `PS2X_SYNCV_WAIT` (dans `PS2X_PCSX2_LIKE`) : la version native attend la vblank suivante (la bascule de trame du moteur `syncVWaitsForVblank` existait déjà, jamais allumée).
  - A834 (29/12, moteur 26c7a84) : la première différence passe de la vsync 158 à la vsync 434 (compteur 288 : PCSX2 montre l'écran 1, le portage encore l'écran 0). Sur les 112 lectures du disque communes, le portage n'a plus que 0,15 M cycles de l'IOP d'avance (2,29 M avant) ; sur les 100 paquets SIF, 0,12 M.
    - Règle 5 : la comparaison des paquets SIF (remontée automatique) a montré seule où l'avance se faisait.
  - Vsync 434 (29/12) : PCSX2 passe à l'écran 1 au compteur 288, le portage au compteur 289. Dans le journal des écritures de PCSX2, le compteur passe à 0x120 (gestionnaire de vblank) puis l'écran à 1 (fonction 0x18e9f8) dans la même image 434, donc avant la fin de sa vblank. Dans le portage, l'écran passe à 1 après la fin de la vblank 352. Longueur de la vblank : le moteur la fixait à 147 456 cycles ; PCSX2 la calcule par mode (Counters.cpp vSyncInfoCalc : 24,5 lignes en PAL, 22,5 sinon, en flottants) : 462 422 cycles en PAL, 421 724 en NTSC, 421 302 avant SetGsCrt. Règle `PS2X_VBLANK_PCSX2` (dans `PS2X_PCSX2_LIKE`) ; au changement de cadence, la vblank à venir prend la longueur du nouveau mode. A835 lancé (recompilation complète : kernel.h touché).
  - A835 (30/12, moteur 447eac3) : aucune différence. Les 1 166 valeurs du compteur comparées (1 314 vsyncs de PCSX2, film d'introduction compris) sont les mêmes des deux côtés, écran et durée de chaque valeur. Lectures du disque : 152 identiques dans l'ordre, le portage 0,14 M cycles de l'IOP en avance au total ; paquets SIF : 100 identiques, 0,12 M. C'est la première passe sans différence depuis le début du banc avec l'IOP émulé et les règles du noyau (cadence, remplissage, sceGsSyncV, longueur de la vblank, relevé à la fin de la vblank). Vitesse pendant le film : 37 à 39 images/s (décodage du film natif).
  - A836 lancé : la même passe jusqu'à la vsync 20 000 (référence PCSX2 refaite à cette longueur).
  - A836 (30/12, jusqu'à la vsync 20 000) : référence PCSX2 refaite (journal d'événements réduit de 3,2 Go à 241 Mo). Première différence à la vsync 1 453 (compteur 1 307) : PCSX2 encore sur l'écran 0x1e (logo Sofdec/ADX puis film d'introduction, jusqu'au compteur 3 210), le portage déjà sur l'écran 0x31. Pendant le film, le portage fait environ 10 images du jeu par trame (journal : image 4 546, 4 556, 4 567 aux vblanks 1 360-1 362) : le lecteur Sofdec est remplacé par celui du portage (sc3_movies.cpp), ses attentes d'images n'existent plus, et le remplissage d'image qui cadençait la boucle (coupé depuis A830) ne le fait plus. Le décompte d'images du jeu pour cet écran s'épuise 10 fois trop vite. Correction (portage d761b81, `PS2X_NO_FRAME_PAD`) : pendant qu'un film joue, la fin d'image va jusqu'au début de la vblank suivante (prise à son heure). A837 lancé (jusqu'à la vsync 3 700).
    - La phase de la première vblank mesurée par le banc passe de 1 329 742 à 1 307 210 (avec la longueur de vblank de PCSX2, l'ajout de 0x10e660 arrive 22 532 cycles plus tôt) ; reprise par la passe suivante.
    - Règle 5 : le rythme des images du jeu par trame se lit dans les lignes « [bench] vblank N frame F » ; à ajouter à la remontée : un rythme de plus d'une image par trame signalé.
  - A837 (30/12, portage d761b81) : pendant un film, la fin d'image du portage attend la vblank suivante (une image du jeu par trame, comme PCSX2). Première différence à la vsync 3 356 (compteur 3 210) : PCSX2 passe à l'écran 0x31, le portage au compteur 3 219, 9 trames plus tard. Les changements d'écran précédents (288, 343, 346, 587, 738, 987) tombent tous au même compteur. Lectures du disque : 152 identiques ; paquets SIF : 100 identiques.
  - A838 (30/12, moteur ef29ea5) : avec l'IOP émulé, la grille des blocs du pilote ADX (fin des films, `sofdecEndTicks`) est prise sur l'IOP lui-même : troisième transfert AutoDMA du cœur 1 du SPU2 (le relevé à la main de 198 039 cycles après la demande 0x40c ne sert plus dans ce mode). Sur 4 450 blocs, l'espacement vaut 393 216 cycles de l'IOP ; la grille extrapolée tombe à 249 cycles du vrai bloc de fin. Même première différence (vsync 3 356).
  - A839 (30/12, portage 7deac7e) : la première image et la fin du film sont écrites dans le journal du portage. Le film finit à sa 2 106e image, comme PCSX2 (2 106 trames après l'état « en lecture »), au compteur 3 211 ; le jeu passe à l'écran 0x31 8 trames après, au compteur 3 219. L'écart vient donc du début du film : la préparation de Sofdec dure 53,37 trames dans le portage contre environ 43 dans PCSX2 (vsync 1 199 à 1 242). Cause : la lecture modélisée de la préparation (`sofdecReadyAt`) part de l'état du lecteur du moteur, qui n'avance plus quand le jeu lit par l'IOP émulé (secteur courant faux, donc recherche trop longue).
  - A840 lancé (moteur d7273f8) : la préparation lit à partir de l'état du lecteur de l'IOP émulé (secteur, rotation, consigne de vitesse, lecture anticipée), recopié juste avant.
    - Règle 5 : la durée de la préparation, la première image et la fin de chaque film sont dans le journal du portage ; à ajouter à la remontée : comparer la durée de préparation des films à celle de PCSX2 (état 1 à état 2 de Sofdec).
  - A840 (30/12, moteur d7273f8) : avec l'état du lecteur de l'IOP émulé (secteur 599 540, 16 secteurs en lecture anticipée), la préparation du THX dure 43,45 trames, comme les 43 de PCSX2 (A577). La première différence passe à la vsync 3 354 : le portage montre l'écran 0x31 au compteur 3 208, 2 trames avant PCSX2. Le film finit à sa 2 105e image au lieu de 2 106 : l'état « en lecture » tombe 703 668 352 cycles de l'IOP après l'origine de la grille ADX, contre 704 591 451 dans PCSX2 (environ 1,25 trame plus tôt). C'est le même écart de démarrage qu'en A692-A700.
  - Banc (moteur bc4f686) : mots du jeu en plus des deux ancres, comparés à chaque changement au compteur du jeu des deux côtés (`[anchors] extra` du fichier du jeu, `compare_extra_words`). Pour SC3 : l'état du lecteur Sofdec (0x54E718 : 1 en préparation, 2 en lecture, 3 fini, 0 arrêté), soit le début et la fin de chaque film. La référence PCSX2 est refaite une fois pour ce mot, en gardant sa longueur (20 000 vsyncs).
    - Règle 5 : la durée de préparation et la fin des films, lues jusqu'ici dans le journal du portage, sont maintenant dans la remontée (ligne « word 0x54e718 »).
  - A841 lancé : la même passe (jusqu'au compteur 3 700) avec ce mot comparé.
  - A841 (30/12, référence refaite avec 0x54E718 en 452 s) : PCSX2 écrit l'état de Sofdec 1 à la vsync 1 199 (compteur 1 053), 2 à 1 242 (1 096), 3 à 3 348 (3 202), 0 à 3 354 (3 208) ; intro : 1 à 3 632, 2 à 3 675, 3 à 18 284, 0 à 18 290. Le portage : 1 au compteur 1 052, 2 à 1 096, 3 à 3 201, 0 à 3 207. La comparaison du mot a compté au départ le 0 initial du portage comme un changement : corrigé (les deux côtés partent de 0).
    - Fin du THX : à partir des vsyncs de la référence, la vblank de lecture prise une trame en arrière donne le bloc vu 2 104 trames après (fin à 2 105). Prise à la vblank même où l'état passe à 2 (vsync 1 242 de PCSX2), la règle donne 2 105 (fin à 2 106) des deux côtés, comme PCSX2. Le portage prend donc la vblank de la première image du film elle-même (portage 69a3322). Le décalage de 1,25 trame vu en A840 venait de cette convention, pas du démarrage : la vblank où l'état passe à 2 est à 84 000 cycles de l'IOP de celle de PCSX2, comptée depuis l'origine de la grille ADX.
  - A842 (30/12) : l'état 2, la fin (3 au compteur 3 202) et l'arrêt (0 à 3 208) tombent maintenant au même compteur que PCSX2. Restent :
    - l'état 1 au compteur 1 054 au lieu de 1 053 (écrit à partir du début de la vblank suivante). Corrigé : il est écrit à partir de la fin de la vblank en cours, donc vu à la vblank d'après ;
    - l'écran 0x31 au compteur 3 209 au lieu de 3 210. Dans PCSX2, l'arrêt (vsync 3 354), puis la destruction du lecteur (vsync 3 355 : effacement du handle par 0x3b02fc et RPC 0x409 au pilote ADX, client 0x5646d0), puis l'écran 0x31 (3 356). Le portage remplace Sofdec : il n'envoie à l'IOP ni le 0x408 du début de film (PCSX2 vsync 1 199 et 3 632) ni le 0x409 de la fin. A843 écrit l'arrêt et la destruction avec le compteur.
    - Règle 5 : les RPC du pilote ADX par film (0x408, 0x409) ont été relevées à la main dans le journal d'événements ; à ajouter à la remontée : la liste des RPC de PCSX2 absentes du portage.
  - A843 (30/12, portage 0a302a7) : l'état 1 tombe au compteur 1 053 comme PCSX2. Les quatre changements de l'état de Sofdec (1, 2, 3, 0) du THX sont maintenant au même compteur des deux côtés. Reste l'écran 0x31, au compteur 3 209 au lieu de 3 210. Le portage n'appelle pas MwPlyStop : le jeu appelle MwPlyDestroy au compteur 3 208. Dans PCSX2, le même appel (même compteur) commence par l'arrêt interne de Sofdec (état 0 écrit par 0x3b2d58, vsync 3 354), puis envoie la RPC 0x409 au pilote ADX de l'IOP (client 0x5646d0) et attend sa fin. L'effacement du handle n'a lieu qu'après la vsync suivante (3 355) : l'image du jeu déborde d'une trame, et l'écran 0x31 arrive à 3 356. La destruction native du portage est immédiate.
  - Banc (moteur 01ec95b) : comptage des RPC de l'EE vers l'IOP par client et par fonction des deux côtés (`compare_rpc_calls`, avec `PS2X_BENCH_IOP_SIFLOG`). Sur A842, jusqu'à la vsync 3 355 :
    - le pilote ADX (serveur 0x90000200) : 0x408 cinq fois dans PCSX2 (quatre au démarrage, une au début du THX, vsync 1 199), quatre dans le portage ; 0x409 une fois (fin du THX), jamais dans le portage ;
    - les serveurs de libcdvd 0x80000595 (client 0x579090, fonction 1 : 131 contre 35) et 0x80000593 (client 0x579a40, fonction 4 : 1 857 contre 688). Les écarts commencent tous au THX (vsync 1 200) : ce sont les lectures du film par Sofdec (284 lectures de 1 à 64 secteurs entre les vsyncs 1 202 et 3 355, par le système de fichiers ADXF de CRI), que le portage fait sur l'hôte.
    - Règle 5 : ce comptage remplace le relevé à la main des RPC 0x408/0x409.
  - Bilan des films avec l'IOP émulé : les temps du jeu (préparation, lecture, fin) sont justes. En revanche, tout ce que Sofdec fait faire à l'IOP manque : le son du film (0x408 ; le pilote ADX de l'IOP joue le son, donc la grille des blocs vient bien du vrai pilote), ses lectures du disque (le lecteur de l'IOP reste sur le dernier secteur lu avant le film) et l'arrêt bloquant (0x409). Pour aller plus loin, deux voies :
    - faire envoyer par le lecteur de films du portage les mêmes demandes à l'IOP, au même moment que Sofdec. Il faut lire dans le code du jeu la logique de lecture de Sofdec (quand et combien il lit, ADXF) et le contenu des RPC 0x408/0x409 ;
    - faire tourner le vrai Sofdec du jeu. Le moteur n'émule pas l'IPU (décodeur MPEG du PS2), dont Sofdec a besoin ; le code de PCSX2 pour l'IPU est sous GPL, donc pas copiable dans le moteur (MIT).
    - La première voie est en cours.
  - A844 (30/12, portage a6e50e9, `SC3_BENCH_REAL_SOFDEC=1` : aucune fonction de Sofdec remplacée) : le vrai Sofdec reste en préparation (état 1 au compteur 1 053, comme PCSX2), sans aucune lecture du film. La boucle du film du jeu finit son image dans le portage sans dormir jusqu'à la vsync (`adxmVsyncSleep` de sc3_frame.cpp) : 30 images du jeu par trame, et le serveur de Sofdec, qui tourne à la vsync, ne passe jamais.
  - A845 (portage 0c484d2 : avec le vrai Sofdec, son propre sommeil jusqu'à la vsync) : aucune différence sur 1 500 vsyncs. Le vrai Sofdec passe en préparation au compteur 1 053 et en lecture au compteur 1 096, comme PCSX2. Ses lectures du disque par l'IOP émulé sont celles de PCSX2 : 4 secteurs depuis 542 396, puis 64 × 7 et 60, aux mêmes trames. Il envoie aussi le 0x408 au pilote ADX. Ensuite, plus aucune lecture : sans IPU (décodeur MPEG du PS2, non émulé : 20 accès « acquittés »), le décodage ne consomme rien.
    - Règle 5 : les lectures du film et la RPC 0x408 se lisent dans la remontée (comptage des RPC, `cdread` du journal de l'IOP).
  - A846 lancé : la même passe jusqu'au compteur 3 700, pour voir où le vrai Sofdec s'arrête sans IPU.
  - Voie retenue pour la suite : garder le vrai Sofdec (lecture du disque, son par l'IOP, temps, arrêt bloquant, tout comme PCSX2) et ne fournir que le décodage des images. Deux façons :
    - une IPU dans le moteur, écrite d'après la documentation du PS2 : décodage MPEG par macrobloc (BDEC, IDEC, VDEC, FDEC), conversion de couleur (CSC), FIFO et DMA 3/4. Le code de PCSX2 est sous GPL et ne peut pas être copié ;
    - remplacer seulement le décodeur d'images de Sofdec (couche MPV, 0x3c7a98-0x3c82a0 au-dessus des fonctions IPU 0x3e6000-0x3edc00) par FFmpeg.
  - A846 (vrai Sofdec, jusqu'à 3 700) : aucune différence sur 1 799 vsyncs. Ensuite, la boucle principale du jeu reste bloquée dans le film : plus aucune image de jeu pendant 600 trames, arrêt du portage. Sofdec attend le décodage de l'IPU.
  - IPU du banc (moteur 39b4840, `PS2X_BENCH_IPU=1`) : l'IPU de PCSX2 et ses deux canaux DMA (3 depuis l'IPU, 4 vers l'IPU), repris tels quels des fichiers de la version de PCSX2 du banc (`runtime/bench_ipu/pcsx2/`, licence GPL de PCSX2 conservée, réservés au banc, jamais proposés tels quels).
    - **Remplacé depuis** (moteur 596bbdd puis ac082fd) : l'IPU du banc est réécrite à partir de la description du matériel et des tables de la norme MPEG-2 (`runtime/bench_ipu/ipu_device.cpp`, `ipu_vlc.cpp`), sans aucun passage de PCSX2 ; résultats vérifiés identiques. Le commit 39b4840 reste dans l'historique de la branche bench du moteur. Une couche de liaison (`ipu_device.cpp`, `pcsx2_compat.h`) branche ces fichiers sur le moteur :
    - registres de l'IPU 0x10002000-0x10002030, registres des canaux 3 et 4 ;
    - départ et arrêt des canaux comme le `DmaExec` de PCSX2 ;
    - événements de l'EE de PCSX2 (`CPU_INT`) sur les échéances natives du noyau ;
    - interruptions DMAC et INTC (IPU = 8) ;
    - mémoire de l'EE.
    - Le vrai Sofdec du jeu décode ainsi ses images comme PCSX2, à son rythme. Son et lectures du disque passent par l'IOP émulé ; seul l'affichage du film n'est pas fait (le portage ne dessine pas encore les textures que le jeu envoie au GS pendant le film).
    - Pas encore dans les sauvegardes d'état : une sauvegarde prise pendant un film ne repart pas.
    - (30/12) Cette première version contenait du code GPL copié de PCSX2 : elle a été remplacée (voir A867-A870) et retirée de l'historique de la branche bench du moteur.
  - A847 lancé : vrai Sofdec et IPU du banc, jusqu'au compteur 3 700.
  - A847 (IPU du banc) : même blocage qu'A846. A848, avec le journal de l'IPU (`PS2X_BENCH_IPU_LOG=1`) : le thread de Sofdec attend dans la bibliothèque MPEG du SDK (`sceMpeg*`, `sceIpuInit`), que le moteur remplace (attente « mpeg » du noyau). Le CRI de SC3 décode par la libmpeg de Sony.
  - A849 (`PS2X_NO_NATIVE` avec `mpeg` et `io`) : la libdma du jeu écrit des registres que le moteur ne connaît pas (0x10008080, `sceDmaReset`), arrêt au démarrage. libdma reste native : ses appels sur les canaux 3 et 4 vont maintenant à l'IPU du banc (moteur 1ecda7b).
  - A850 (`mpeg` seul hors natif) : la vraie `sceIpuInit` écrit la FIFO d'entrée de l'IPU par quadword (0x10007010), accès non pris. Ajouté (moteur 734352e) : lecture et écriture des FIFO (0x10007000, 0x10007010) par quadword, prises par l'IPU du banc.
  - A851 : le vrai Sofdec passe en lecture (état 2) au compteur 1 096, comme PCSX2, et l'IPU décode. Mais le portage n'avance plus qu'à environ une demi-trame par seconde (vblank 1 402 au bout de 8 minutes). Passe arrêtée.
    - A852 et A853 (même passe, jusqu'au compteur 1 150, journal de l'IPU) n'ont pas lancé le portage : aucun dossier de passe, arrêt « STALL » après 600 s. Le jeu d'A851 tourne probablement encore sous Wine.
    - Règle 5 : la vitesse du portage (trames par seconde) se lit dans les lignes « [window] » du journal ; à ajouter à la remontée : une passe dont le portage tombe sous une trame par seconde est signalée (et arrêtée), au lieu d'être découverte à la main.
  - A854 : commande `kill-port` de la file. A855 (journal de l'IPU) : l'IPU décode. Il y a 1 120 transferts du canal 3 par image (640 × 448 = 1 120 macroblocs), un macrobloc toutes les 1 300 cycles de l'EE, soit environ 0,3 trame par image : le décodage va à la bonne vitesse dans le temps de l'EE.
    - Le détecteur de lenteur (moteur 2d06876) a arrêté la passe : « SLOW, 39 fields in 60 s ».
  - A856 (profil de l'IOP) : de 2,2 à 2,4 s pour 50 trames jusqu'à la vblank 1 150 ; l'IOP n'y prend que 0,22 s.
  - A857 (portage a97838c : l'image du film encore présentée pendant le sommeil de Sofdec) :
    - les lectures du film et toutes les RPC de l'EE vers l'IOP sont maintenant les mêmes que dans PCSX2 jusqu'à la vsync 1 273 (cdvd 0x579090 et 0x579a40 au même compte, à une près) ;
    - aucune différence de compteur sur 1 273 vsyncs ;
    - mais à partir de la vblank 1 155 (60 trames après le début de la lecture, première image affichée), le portage tombe à environ 0,7 trame par seconde (1,5 à 3 s par image présentée). Cause côté hôte à trouver : le dessin par le jeu des images du film (ses propres envois au GS, que le moteur traite) est probable.
  - A858 lancé : même passe avec le profileur de l'hôte sur les secondes 62 à 92 (`PS2X_PROFILE_SECONDS`, ajouté au moteur en 59d7f32 : les images du jeu restent figées pendant un film, la plage par images ne s'y prête pas).
  - A859 (moteur 54862b0, stderr tamponné) : plus de lenteur, 1 716 vblanks en 55 s. Le moteur arrête le portage à la vblank 1 716 : « no game frame ended for 600 fields ». Pendant un film du vrai Sofdec, le portage ne termine aucune image de jeu. Ajouté (moteur 18987a7) : `PS2X_STALL_FIELDS=<n>` règle cette garde (0 : jamais).
  - A860 et A862 : passes arrêtées à la main. Leur journal du portage montait à 1,35 Go : 1 160 paires `di`/`ei` et 514 interruptions masquées de l'IPU par trame, écrites sous `PS2X_CYCLE_LOG`. Rien dans le banc ne lit ces lignes : elles ne s'écrivent plus qu'avec `PS2X_CYCLE_LOG_DI=1` (moteur c8bbb64).
  - **A863 (30/12, moteur c8bbb64, portage a97838c) : les deux films sont exacts.** Passe complète en 306 s (20 796 vblanks), avec le vrai Sofdec du jeu, l'IPU du banc, `PS2X_NO_NATIVE=…,mpeg` et `PS2X_STALL_FIELDS=0` :
    - aucune différence de compteur ni d'écran sur 3 700 vsyncs (3 552 valeurs du compteur), écran 0x31 au compteur 3 210 comme PCSX2 ;
    - l'état de Sofdec change au même compteur que dans PCSX2 à chaque fois : THX 1 à 1 053, 2 à 1 096, 3 à 3 202, 0 à 3 208 ; intro 1 à 3 486, 2 à 3 529, 3 à 18 138, 0 à 18 144 ;
    - les RPC de l'EE vers l'IOP sont les mêmes jusqu'à la vsync 18 400. Seules restent les attentes d'état du cdvd (0x579a40 fonction 4 : 15 358 contre 15 228) et les écarts du démarrage déjà connus ;
    - première différence du mot de Sofdec : le troisième film (après l'écran titre) commence au compteur 18 566 dans le portage, 18 544 dans PCSX2.
    - Le comptage des RPC prenait tout le portage contre PCSX2 jusqu'à la limite. Il s'arrête maintenant au compteur de PCSX2 à cette vsync (moteur 83ff35e).
    - Règle 5 : la fin et le début de chaque film, ainsi que l'écran 0x31, sont dans la remontée (mot 0x54e718, première différence).
  - A864 lancé : la même passe jusqu'à la vsync 20 000, pour la première différence après l'intro.
  - A864 (jusqu'à la vsync 20 000) : première différence à la vsync 18 461 (compteur 18 315). PCSX2 passe à l'écran 7 (fin du chargement de l'écran titre), le portage 21 trames plus tard.
    - Lectures du disque appariées par secteur sur toute la passe (analyse à la main, script à ajouter au banc) : elles restent à une ou deux trames de PCSX2 pendant les deux films (lectures du flux par Sofdec), puis à 0 avant l'écran titre.
    - L'écart vient d'une lecture d'un autre fichier. À la vsync 18 410, PCSX2 lit 33 secteurs à 1 762 103, le portage 33 secteurs à 1 763 896, 1 793 secteurs plus loin. Ensuite PCSX2 lit 14 secteurs à 1 762 136 (vsync 18 497), le portage 13 à 1 763 929 (vsync 18 466), puis 1 à 1 763 942. Même taille, autre place : sans doute le même fichier dans une autre langue.
    - La langue : le portage donne celle de `SC3_LANGUAGE=fr` (le réglage console de l'OSD, 2). PCSX2 la prend de la NVM du BIOS du banc (`ReadOSDConfigParames` : config1 + 0xF, octet 2). Les octets 0x28F-0x291 de cette NVM valent 50 00 00, soit la langue 0 (japonais), que le jeu européen remplace sans doute par l'anglais.
    - Règle 5 : à ajouter à la remontée : la langue de l'OSD des deux côtés (PCSX2 : sa NVM ; le portage : son réglage) et les lectures du disque appariées par secteur après le premier écart (aujourd'hui arrêtées au premier).
  - A865 lancé : la même passe avec `SC3_LANGUAGE=en`, jusqu'à 18 600.
  - A865 (`SC3_LANGUAGE=en`) : même lecture à 1 763 896, même première différence.
  - A866 (moteur 82802fd : réglages de l'OSD lus dans la NVM de la console, comme PCSX2 ; `SC3_LANGUAGE=console`) : le portage prend bien la langue 0 de la NVM (`0x00000a00`), mais lit toujours 1 763 896 et la première différence reste à la vsync 18 461.
    - La langue n'est donc pas la cause : en français, en anglais et avec la langue de la NVM, le portage lit le même secteur.
    - Le premier écart des lectures est plus tôt, à la vsync 436 : PCSX2 lit 37 secteurs à 595 325, le portage 34 à 595 290, juste avant (595 290 + 34 = 595 324). C'est une lecture en flux (RPC 0x579a40 fonction 4), découpée autrement : la taille d'un morceau dépend de la place libre dans le tampon au moment de la lecture, donc du temps de l'IOP. L'écart de la vsync 18 410 est sans doute de même nature (même fichier, morceau suivant ou précédent).
    - Piste suivante : le temps de l'IOP pendant ces lectures en flux (les écarts de cycles avant les lectures 74 à 97 sont dans la remontée).
    - `SC3_LANGUAGE` reste à `fr` dans la file : sans effet sur cet écart.
    - Règle 5 : la langue lue dans la NVM est dans le journal du portage (« [bench] the OSD settings from the console's NVM ») ; les lectures présentes d'un seul côté sont dans la remontée (ligne « disc sectors »).

- Licence (30/12) : du code GPL de PCSX2 avait été copié dans la branche bench du moteur (MIT) : `runtime/bench_ipu/pcsx2/` et sa couche de liaison. Nettoyage :
  - l'IPU du banc est réécrite (`runtime/bench_ipu/ipu_device.cpp`, `ipu_vlc.cpp`) : tables de la norme MPEG-2 (annexe B), code de PCSX2 lu comme documentation pour le comportement et les temps, aucun passage recopié. Comparée à l'ancienne sur environ 1 600 scénarios aléatoires (commandes, DMA, FIFO, réinitialisations) : registres, événements, interruptions et images décodées identiques ;
  - les parties de l'IOP trop proches de PCSX2 sont réécrites de la même façon : temps du lecteur (`iop_cdvd`), manette et authentification de la carte mémoire (`iop_sio2`), processeur de son (`iop_spu2`). Résultats identiques (tests différentiels) ;
  - comparaison de code avec les sources de PCSX2 (séquences de 14 éléments) : plus rien en commun, hormis des constantes (tables de la norme, coefficients du matériel) et des tournures banales ;
  - l'ancien code GPL est retiré de tout l'historique de la branche bench du moteur (push forcé). Les numéros de commits du moteur cités dans cette doc entre 39b4840 et 286e267 ne correspondent plus.
- Composant séparé (30/12, demande du mainteneur) : l'IOP et l'IPU du banc ne sont compilés qu'avec l'option CMake `BOZO_BENCH` (désactivée par défaut). Le script de build du portage a l'option `--bench`, que la build du banc utilise (`scripts/bench_build.sh`).
- Mises à jour d'origine (30/12) : moteur 0.7.120 (20 commits) et portage (64 commits) fusionnés dans les branches bench. Les patchs du portage sur `panel.cpp` et `texture_replace.cpp` sont réalignés sur 0.7.120, et les sources du moteur recopiées par le portage trouvent les en-têtes voisins de leur original (`panel_layout.h`).
  - A867 et A868 : build du jeu en échec (patchs du portage, puis `panel_layout.h` introuvable). A869 : récupération du journal de compilation du VM (`build.py --get`).
  - A870 lancé : la passe des films (jusqu'à 18 600) avec la nouvelle IPU, pour vérifier que les films restent exacts (première différence attendue à la vsync 18 461, comme A866).
  - Règle 5 : les échecs de build sont dans la remontée de la file ; le journal complet du VM se récupère par `build.py --get`.
  - A870 : le portage s'arrête à la trame 0 (« syscall 120 … sceSifSetDChain »). La commande de la file n'avait pas `PS2X_BENCH_IOP` ni les autres variables du banc : l'IOP émulé n'était pas lancé. Règle 5 : une passe dont le portage ne fait aucune trame est maintenant marquée NOT VALID, avec la ligne d'arrêt du portage (moteur a7ff467).
  - **A871 (nouvelle IPU, toutes les variables du banc) : mêmes résultats qu'A866.** Première différence à la vsync 18 461 (compteur 18 315), états de Sofdec identiques (THX 1 à 1 053, 2 à 1 096, 3 à 3 202, 0 à 3 208 ; intro 1 à 3 486, 2 à 3 529, 3 à 18 138, 0 à 18 144), mêmes lectures du disque à part. La réécriture de l'IPU ne change rien aux films.
    - Commande complète de la passe (à reprendre telle quelle) : `replay.py partie20 --port-follow --until 18600 --port-env PS2X_NO_NATIVE=libc,libm,sif,pad,cd,mc,snd,mpeg --port-env PS2X_BENCH_IOP=Z:/home/harry/sc3-bench/bios/SCPH-70004_BIOS_V12_PAL_200.BIN --port-env PS2X_BENCH_IOP_CDLOG=1 --port-env PS2X_BENCH_IOP_SIFLOG=1 --port-env PS2X_BENCH_IOP_SPULOG=1 --port-env PS2X_BENCH_IOP_DUMP=Z:/home/harry/sc3-bench/runs/sc3_pal/bench_iop/iopram.bin --port-env PS2X_CONSOLE_TIMING=1 --port-env PS2X_PCSX2_LIKE=1 --port-env PS2X_CYCLE_LOG=1 --port-env SC3_NO_LOGO_SKIP=1 --port-env SC3_BENCH_REAL_SOFDEC=1 --port-env PS2X_BENCH_IPU=1 --port-env PS2X_STALL_FIELDS=0 --port-env SC3_LANGUAGE=console`.
    - La phase de la première vblank proposée par STEPS alterne d'une passe à l'autre (1 315 406, puis 1 307 214, puis 1 315 406) sans changer la première différence : à regarder avant de la prendre comme réglage.
    - Règle 5 : le mot 0x54e718 et la première différence sont dans la remontée.
- Réponse au mainteneur (suite de l'issue #318, 30/12) : points à lui dire, arrêtés avec Harry avant de l'écrire :
  1. option 2 retenue et faite : composant séparé, option CMake `BOZO_BENCH` désactivée par défaut, dossiers et cibles à part ;
  2. le point d'accroche sur `iopClock()` : lui expliquer qu'avec le modèle actif ce n'est pas seulement le temps qui change, les services IOP natifs (`sif`, `pad`, `cd`, `mc`, `snd`) laissent la place aux modules de Sony exécutés par le modèle ; la forme du point d'accroche est décrite dans la spec, à coder après sa relecture ;
  3. la vérification CI (build du banc, modèle désactivé = mêmes résultats qu'une build normale) : faite avant de répondre (job `bench-models`) ;
  4. la variante en plugin : pas nécessaire ;
  5. exécution du code de l'IOP : la défendre pour la précision, avec les chiffres (règles mesurées : 0,2 trame près ; modèle : films exacts) ; le BIOS est de toute façon requis pour PCSX2 et fourni par l'utilisateur du banc, rien n'est redistribué ;
  6. la spécification `docs/specs/bench-models.md` : écrite avant de répondre, jointe pour relecture ;
  7. origine : doc du matériel, code de PCSX2 lu comme documentation et utilisé pour les comparaisons, sans en reprendre le code ; la première version de travail de l'IPU contenait des fichiers de PCSX2 copiés, remplacée et retirée de l'historique avant toute PR ;
  8. annoncer l'IPU du banc (décodeur MPEG côté EE), sous la même option.
- Feuille de route vers la bêta du banc (30/12, arrêtée avec Harry) :
  1. finir le banc sur ce portage (SC3) : écart de la vsync 18 461, puis menus, puis combats ;
  2. installation simple, même pour quelqu'un qui n'a pas l'habitude de Linux : un script de bootstrap (provisioning) qui déploie toute la pile (conteneurs ou non, à trancher : la manette virtuelle uinput, l'affichage et le GPU, le son et Proton doivent rester accessibles) et les outils (PCSX2 AppImage, Proton, dépendances) ;
  3. lancement guidé : le banc demande lui-même l'ISO, le portage et le BIOS (aujourd'hui dans le TOML du jeu et les options de la ligne de commande) ;
  4. essai sur un deuxième jeu, pour montrer que le banc n'est pas propre à SC3 ;
  5. PR vers le moteur en plusieurs parties (point d'accroche sur `iopClock()`, modèle de l'IOP, modèle de l'IPU, banc) une fois la bêta prête ;
  6. présentation au mainteneur : vidéos courtes (installation, lancement avec choix de l'ISO, du portage et du BIOS, puis remontée d'un écart avec les planches PCSX2 / portage), avec les liens vers la PR et la doc.
- Vitesse des tests (30/12, passe de profilage A872, films jusqu'à la vsync 3 700, `PS2X_PROFILE_SECONDS=15:75` et `PS2X_BENCH_IOP_PROFILE=1`) :
  - fil du jeu : IOP environ 34 % (dont `Iop::advanceTo` 24,5 %, gonflé par la mesure elle-même : avec `PS2X_BENCH_IOP_PROFILE`, trois lectures du compteur TSC par instruction de l'IOP), moteur EE (ordonnanceur, événements) 17 %, code du jeu 14 %, journaux et allocations 13 %, IPU 8 % ; fil de la fenêtre : 99 % en attente (le rendu ne coûte rien) ;
  - par 50 trames : environ 1 s, dont 0,31 s dans l'IOP ; 5,5 millions d'instructions de l'IOP, 25 millions de cycles d'attente sautés, 120 000 passages EE → IOP (le pas de l'IOP, réglage de fidélité, non touché) ;
  - le journal du portage : 78 Mo, dont 64 Mo de lignes `sif IOP->EE`, à 90 % des paquets de données qu'aucune comparaison ne lit ;
  - le portage a tourné jusqu'à sa trame 20 796 (404 s) malgré `--until 3700` (`--quit-after` compte les trames du jeu, pas les vblanks : pendant les films, le jeu en finit peu), puis la passe des planches est allée jusqu'à l'image de PCSX2 de la vsync 18 600 (plus de 6 min) ;
  - corrections (moteur de65f5d, `replay.py`) : le portage s'arrête une fois la référence comparée jusqu'à `--until` (plus 100 trames pour les comparaisons des journaux) ; les planches se limitent à la fenêtre comparée ; `PS2X_BENCH_IOP_SIFLOG=1` n'écrit plus que les paquets de commandes (`=2` : tout, comme avant). Rien ne change dans l'exécution de l'IOP ;
  - les sauvegardes d'état : déjà utilisées pour la remontée (états du portage toutes les 4 000 trames, états de PCSX2) ; une passe complète repart du boot, car chaque build change le code ;
  - A873 lancé : la passe d'A872 sans profilage, pour mesurer le gain et vérifier que les résultats restent identiques (lectures du disque, paquets SIF, appels RPC jusqu'à 3 700).
  - Règle 5 : l'arrêt à `--until` et la vblank où le portage s'arrête sont dans la remontée (« the port stopped at its vblank … »).
  - **A873 : environ 1 min 40 au lieu d'environ 13 min** (portage arrêté à sa vblank 3 875, 49 s ; planches comprises), résultats identiques à A872 (mêmes valeurs sur 3 700 vsyncs, mêmes lectures du disque, paquets SIF et appels RPC).
  - Planches : les images du portage pendant les films étaient noires (déjà le cas avant ces changements, passe de 6 h 47). Cause : pendant un film, le compteur de trames du portage ne bouge pas ; les captures par trame tombaient après le film. De plus, avec le Sofdec du jeu, la fenêtre n'affichait plus qu'une image par seconde pendant les films : elle attendait, jusqu'à une seconde, une fin de trame qui ne vient pas.
    - A874 (moteur 7a84a09) : captures par nombre d'images publiées. Mieux (« Produced by NAMCO » correct), mais encore des images en retard, à cause de la fenêtre à une image par seconde.
    - Correction (moteur 295bf97) : la fenêtre n'attend plus la fin de trame quand le jeu a déjà publié une nouvelle image ; les images du portage sont prises pendant la passe de suivi elle-même (`PS2X_CAPTURE_AT_WORD` : à la première fin de vblank où le compteur du jeu vaut celui de l'image de PCSX2, le jeu est retenu le temps que la fenêtre écrive l'image ; c'est une attente de l'hôte, le temps de la console ne bouge pas). La deuxième passe n'est plus faite que pour les images manquantes (par exemple l'image de l'écart). A875 lancé pour vérifier.
    - Règle 5 : la remontée dit combien d'images viennent de la passe de suivi et combien d'une deuxième passe ; le journal du portage dit chaque image prise (« [bench] capture: counter … taken »), ou NOT TAKEN.
  - Compilation dans la VM : déjà incrémentale ; une build complète (en-tête inclus par le code généré, comme `ops_mem.h`) prend environ 5 min, une build partielle moins d'une minute. Pas de gain simple à aller chercher.
  - Pistes gardées pour plus tard (vitesse trame par trame, mêmes résultats au bit près, à vérifier par tests différentiels) :
    - interpréteur de l'IOP (décodage des instructions mis en cache, `Cpu::step`) ;
    - ordonnanceur du moteur EE : environ 120 000 passages EE → IOP par seconde, chacun programmé comme un événement (allocations, parcours de `std::map`) ; un événement réutilisé au lieu d'être recréé ;
    - IPU : conversion de couleurs (`runCsc`, environ 4 %) ;
    - gain attendu : 10 à 30 %. Le pas de l'IOP (`kStepCycles`) est un réglage de fidélité : on n'y touche pas.
  - A875 : test complet en 54 s, les 8 images prises dans la passe de suivi elle-même, résultats identiques. Les planches montrent un vrai écart d'image pendant les logos et les films (portage noir au logo namco, vsync 885, et au logo Sofdec, vsync 1 134 ; « Produced by NAMCO » déjà affiché à la vsync 3 357 quand PCSX2 est noir) ; mêmes images par deux méthodes de capture (A874, A875). Le banc ne compare pas encore les images entre elles : écart à reprendre.
- Vitesse de la remontée (30/12) :
  - A876 (jusqu'à 18 600, référence avant les changements) : 21 min. Suivi 5 min 16 s jusqu'à l'écart de la vsync 18 461 ; passe du temps (remontée par les événements) 10 min, du boot ; deuxième passe des planches pour la seule image de l'écart, 5 min, du boot.
  - Cause : les états du portage enregistrés par le suivi (toutes les 4 000 trames) ne servaient à rien : aucun avant l'écart (trame ~1 400 du portage, son compteur de trames arrêté pendant les films) et aucune passe ne les chargeait.
  - Corrections (`replay.py`) : états du suivi toutes les 100 trames, les 3 derniers gardés (règle du disque) ; la passe de la remontée par la mémoire, celle du temps et la deuxième passe des planches partent du dernier état avant leur fenêtre (`--trace-from-boot` pour repartir du boot) ; les étapes du boot (STEPS) lues dans le journal du suivi, qui part du boot (`PS2X_EVENT_LOG=cd` ajouté au suivi).
  - A877 puis A878 (même phase de la première vblank qu'A876, 1 315 406, pour comparer) : **6 min 30 au lieu de 21 min**, dont 1 min 15 pour la remontée et les planches. Résultats identiques à A876 : première différence, lectures du disque, paquets SIF, appels RPC, STEPS (4 étapes, dérive −160 206 cycles), TIMING (premier événement à la vsync 18 455).
  - La planche de l'écart manquait quand la remontée passe par le temps (pas d'image de PCSX2 à la vsync de l'écart, déjà le cas avant) : la fenêtre de PCSX2 de la passe du temps la prend aussi maintenant. A879 lancé pour vérifier.
  - Règle 5 : la remontée dit de quel état chaque passe du portage est partie (« the port's pass from the follow's state at its frame … ») ; les planches disent combien d'images viennent du suivi, combien d'une deuxième passe, et celles qui manquent (NOT TAKEN).
  - A879 : le portage s'arrête à sa vblank 3 415 sans ligne de fin ni arrêt du banc, et la passe était donnée comme « the same over 3350 values ». Cause non trouvée (journal coupé net), passe refaite (A880) sans souci. Règle 5 : un portage qui finit avant `--until` sans écart et sans arrêt du banc est maintenant marqué NOT VALID, avec la dernière ligne de son journal.
  - A880, A881 : l'image de PCSX2 à la vsync de l'écart n'est jamais écrite dans la fenêtre de la remontée (`pine.snapshot`), même en laissant PCSX2 tourner 15 s. A882 : la planche de l'écart prend alors l'image de la référence à la vsync suivante, indiquée dans son nom (`009_difference_vsync_18461_pcsx2_18462_port_1484.png`). Résultats toujours identiques à A876.
  - La planche de l'écart montre PCSX2 sur l'écran titre (écran 7) et le portage encore sur le texte qui le précède (écran 6). Le portage affiche ce texte en anglais (« PRESS START BUTTON ») quand PCSX2 est en français : à vérifier avec l'écart.
  - Règle 5 : une image de PCSX2 non écrite est dite dans la remontée (« NOT WRITTEN »).
- Vitesse de la remontée par la mémoire et de la chaîne des causes (30/12) :
  - Constat : dans une passe de suivi (sans `--resume-at`), les passes de la chaîne des causes (`-cause-m`, `-cause-w`, `-cause-r`, `-cause-c`) repartaient toutes du boot. Correction : elles partent du dernier état du suivi avant leur première trame utile (ses mémoires, ou la trame qu'elles surveillent) ; s'il n'y en a pas assez tôt (les 3 derniers seulement sont gardés), du boot comme avant.
  - Option `--trace-memory` (test de la remontée) : la remontée par la mémoire même quand trames et champs ne s'alignent pas, pour la mesurer sur partie20 (seule partie enregistrée dans PCSX2).
  - A883 (`--trace-memory --cause-depth 2`) : la passe `-cause-m` est partie de l'état de la trame 1 300… pris avant le film d'intro : les états étaient comptés en trames du jeu, et pendant un film le jeu n'en finit aucune. Elle a retraversé tout le film : 12 min pour cette passe.
  - Correction (moteur b056e2d, `PS2X_SAVE_STATE_EVERY_VBLANKS`) : les états du suivi sont demandés toutes les 300 vblanks (pris au point sûr suivant, films compris), nommés `frame_F_v_V.bin`, les 3 derniers gardés.
  - A884 (même commande) : `-cause-m` part de l'état `frame_1315_v_18000` : **remontée entière en environ 2 min 40 au lieu d'environ 12 min**, même résultat qu'A883 (0x46cc88 pas différent dans la fenêtre : écart de temps seulement).
  - A883 et A884 se sont arrêtés à la fin, sur une image de PCSX2 écrite vide (0 octet) par la fenêtre de la remontée : une image vide est maintenant prise pour absente (et effacée), une planche impossible à faire est dite sans arrêter la passe. A885 lancé pour vérifier le tout (route du temps, états par vblanks).
  - Remarque : la commande d'A884 a été remplacée avant son lancement (son nom dit « boot », elle part des états).
  - Règle 5 : chaque passe de la chaîne dit de quel état elle part (« from the follow's state frame_F_v_V.bin ») ; une planche non faite est dite (« sheets: vsync … not made »).
  - A885 (route du temps, états par vblanks) : passe du temps partie de l'état de la trame 1 405 (vblank 18 300), résultats identiques à A876 (STEPS, TIMING, lectures, SIF). La planche de l'écart n'était pas faite : image de PCSX2 coupée (écrite en partie) et paire de l'écart en double. Corrigé : l'image de PCSX2 est attendue jusqu'à pouvoir être lue en entier (10 s au plus), sinon effacée et remplacée par celle de la vsync suivante ; la paire de l'écart une seule fois.
  - A886 : 6 min 30 au total, les 10 planches faites, toutes prises dans la passe de suivi, résultats identiques.
  - Bilan de la remontée : route du temps environ 15 min → 1 min 15 ; route de la mémoire avec la chaîne des causes environ 12 min (première passe seule) → environ 2 min 40 pour la remontée entière (A884). Les passes plus anciennes que les 3 derniers états (environ 900 vblanks) repartent encore du boot.
- Remontée autonome (30/12, arrêté avec Harry) : que le banc trouve lui-même, sans qu'on lui apprenne chaque nouvelle comparaison (règle 5 faite à la main jusqu'ici) :
  1. comparer l'état complet de la machine autour de l'écart, des deux côtés, à chaque vsync : mémoire de l'EE (déjà), mémoire de l'IOP (commencé : A887, A888), mémoire du son, registres des périphériques, minuteurs ; le premier élément différent ressort tout seul ;
  2. un seul journal d'événements au même format des deux côtés ; le premier événement différent ressort quel que soit son type ;
  3. les causes retenues : chaque vraie cause trouvée est gardée avec sa signature et le chemin qui y a mené ; un écart semblable va droit à ce chemin (« causes connues d'abord ») ;
  4. commande `replay.py --learned` : ce que le banc a appris (causes retenues, améliorations et régressions d'une passe à l'autre, ce qui reste à valider), dans un fichier lisible que l'interface affichera ;
  5. alerte d'amélioration (pour les développeurs qui ont un fork, et les mainteneurs) : quand une passe va plus loin que la dernière valide sur la même partie, ligne « AMÉLIORATION » avec la commande git et un résumé pour la PR proposés ; jamais d'envoi automatique ; une régression signalée de la même façon ;
  6. ensuite : recherche automatique du commit fautif d'une régression (par moitiés, comme `git bisect`) ; passes PCSX2 et portage de la remontée lancées en même temps ; autotest du banc par écarts provoqués (réponse connue) ; plusieurs parties passées à la suite (la nuit) avec un bilan.
  - A887 : la mémoire de l'IOP de PCSX2 lue par PINE à 0x1c000000 vaut 0 partout (non lisible à cette adresse) ; la comparaison était donc fausse (« 470 140 mots différents »). La mémoire de l'IOP du portage à la vblank 18 373 et celle de l'état de PCSX2 à la vsync 18 000 ont déjà 95,5 % de mots identiques. A888 : lecture essayée à 0xbc000000, 0x9c000000 puis 0x1c000000 (la première qui n'est pas que des zéros).
  - Règle 5 : la remontée dit à quelle adresse la mémoire de l'IOP de PCSX2 a été lue, ou qu'elle n'est pas lisible.
  - PCSX2 du banc (pcsx2-bench 81609ef) : deux commandes PINE ajoutées, `MsgBenchDumpIop` (0x3A, mémoire de l'IOP, 2 Mo) et `MsgBenchDumpSpu` (0x3B, mémoire du son, 2 Mo), sur le fil du processeur comme `DumpRam`. Le portage (moteur aadb06e) écrit les deux à chaque début de vblank de la fenêtre (`PS2X_BENCH_IOP_DUMP_AT`).
  - A889 (nouveau PCSX2, donc nouvelle référence : 18 600 vsyncs en 448 s) : même première différence (vsync 18 461), mêmes STEPS et TIMING. **Comparaison de l'état complet** à la vsync 18 455 : mémoire de l'IOP, 23 595 mots différents en 333 plages (la première à 0x400) ; mémoire du son, une seule plage de 512 mots à 0x4800-0x5000 (zéros dans PCSX2, des valeurs dans le portage).
  - Ces différences sont accumulées depuis plus tôt : il faut maintenant trouver **quand** l'état de l'IOP commence à différer (prochaine étape : comparer la mémoire de l'IOP et du son aux états de PCSX2, toutes les 2 000 vsyncs, qui la contiennent, puis resserrer).
  - Mémoire du banc (`learned.json`, `--learned`) : en place ; A889 est la première passe gardée pour partie20.
  - Règle 5 : la remontée dit les plages différentes de la mémoire de l'IOP et du son (« STATE: … »).
- Remontée autonome, suite (30/12) :
  - **Point 1, quand l'état commence à différer.** Le suivi demande au portage sa mémoire de l'IOP, du son et ses registres de l'IOP aux mêmes moments que les états de la référence de PCSX2 (toutes les 2 000 vsyncs : `PS2X_STATE_DUMP_AT_WORD`, à la vblank qui suit la valeur du compteur et sa place dans la suite des vsyncs qui l'ont), et les compare aux fichiers de ces états (`iopMemory.bin`, `SPU2.bin` à partir de l'octet 65 540, `iopHwRegs.bin`). Avec `--state-search`, la remontée resserre : toutes les 100 vsyncs, puis à chaque vsync (fenêtre de PCSX2 tenue, passe du portage à part).
    - A890 : mémoire de l'IOP déjà différente à la vsync 2 001 (3 074 mots, 294 plages), mémoire du son aussi (512 mots à 0x4800). A891 (`--state-search`) : différente dès la première vsync comparable, la 149 (210 mots) : une base différente dès le démarrage (PCSX2 démarre l'OSD de son BIOS, le portage le jeu).
    - D'où la règle : les mots différents à la première vsync comparée sont la base ; on cherche le premier moment où des mots **au-delà de cette base** diffèrent (A892 lancé).
  - **Point 2, registres.** Les registres du contrôleur d'interruptions et du DMA de l'IOP sont comparés aussi, nommés (I_STAT, I_MASK, DMAn MADR/BCR/CHCR/TADR, DPCR, DICR et leurs seconds) : page des registres de PCSX2 (`iopHwRegs.bin`, nouvelle commande `MsgBenchDumpIopHw`, pcsx2-bench 1b4470d), le portage les écrit aux mêmes adresses.
  - **Point 3, journal commun.** Un seul comparateur pour toutes les sortes d'événements (lectures du disque, paquets SIF, et toute ligne « event SORTE VALEURS » d'un côté comme de l'autre, sans code nouveau) ; le premier événement différent de toutes sortes est dit (« JOURNAL: »). Sur partie20 : le premier est un paquet SIF à la vsync 163 (appel RPC : client 0x647400 dans PCSX2, 0x579090 dans le portage), avant la première lecture du disque différente (vsync 436).
  - **Point 4, écart provoqué.** `PS2X_POKE=<adresse>:<valeur>@<vblank>` écrit un mot du jeu à la fin d'une vblank du portage ; une passe qui l'utilise n'est pas apprise. A893 (depuis les états) et A894 (depuis le boot) : le compteur 0x473e08 mis à 0x5000 à la vblank 1 000, la remontée doit retrouver ce mot à ce moment.
  - Règle 5 : « STATE: » (mémoires et registres, base et au-delà), « STATE SEARCH: », « JOURNAL: » dans la remontée.
  - Résultats (30/12, fin d'après-midi) :
    - A895 (depuis les états) et A896 (depuis le boot), remontée par la mémoire forcée : **résultats identiques**, la reprise depuis les états est donc fidèle. Mais sur partie20 la remontée par la mémoire n'a pas de sens (pendant les films, les trames du jeu et les champs ne s'alignent pas) : 98 367 mots différents dès la première trame de la fenêtre, le « premier mot différent » n'est que du bruit. À vérifier sur une partie enregistrée dans les menus ou les combats.
    - A893 et A898, écart provoqué (compteur mis à 0x5000 à la vblank 1 000) : la comparaison du suivi le trouve **à la vblank exacte** (vsync 1 083). La comparaison de l'état complet dans la fenêtre (mémoire de l'EE ajoutée, moteur e5f59f7) ne le désigne pas : des mots changent à chaque vsync (tampons, temps), « au-delà de la base » se déclenche dès la vsync suivante (1 078).
    - A897 (`--state-search`) : même chose sur la mémoire de l'IOP, « au-delà de la base » dès la vsync 2 001. La recherche dans le temps marche (états, 100 vsyncs, chaque vsync), le critère pas encore : il faut séparer les mots qui bougent sans cesse des mots qui divergent pour de bon (à étudier).
    - Règle 5 : les deux constats ci-dessus sont dans la remontée (« STATE: … beyond … »).
- Écart de la vsync 18 461, par la remontée (30/12, soir) :
  - Journal commun enrichi : paquets de l'IOP vers la mémoire de l'EE, par destination, avec leurs premiers mots (PCSX2 du banc 671da0c : premiers mots des transferts dans ses événements ; le portage : ligne `sif0 to`), événements du son (voix allumées et éteintes, blocs AutoDMA), à partir du démarrage du jeu (première valeur du compteur autre que 0), moments (événements identiques arrivés dans un autre champ), commandes de l'IOP envoyées d'un seul côté.
  - A899 : premier événement différent à la vsync 162, la réponse de padman (client RPC 0x647400, tampon 0x647640) : PCSX2 `0x18 1 1 1`, le portage `0x6 0 0 1` ; « ONE SIDE ONLY : la commande 0x80000019 envoyée 539 fois dans PCSX2, jamais dans le portage ».
  - Remontée (IOP et EE de PCSX2 lus dans un de ses états) : 0x80000019 est envoyée par padman (IOP 0x4d96c) à chaque vblank quand son mot 0x5648c vaut 1 (dans PCSX2 1, dans le portage 0) ; ce mot est mis par la requête 0x18 de padman (fonction 24 de sa table, IOP 0x54a58), que le jeu envoie dans sa fonction `PadSetCallback` (EE 0x428410, appelée à l'initialisation en 0x12d658). Le portage remplaçait cette fonction (sc3_frame.cpp) : il gardait le rappel sans rien demander à padman.
  - Correction (portage 1fbe13d) : `PadSetCallback` laissée au jeu quand sa bibliothèque de manette l'est (`PS2X_NO_NATIVE` avec `pad`).
  - A900 : la commande 0x80000019 est maintenant envoyée des deux côtés ; le premier événement différent recule à la vsync 167 (ordre des appels RPC : PCSX2 appelle 0x6422e0 fonction 1, le portage 0x579a40 fonction 4 : ordre des fils de l'EE).
  - A901 (jusqu'à 18 600) : première différence toujours à la vsync 18 461 ; le banc la reconnaît (« CAUSE CONNUE (not resolved yet) »).
  - Restent signalés par le journal : l'ordre des appels RPC à la vsync 167 ; la manette, un octet de stick 0x7c dans PCSX2 et 0x7f dans le portage à la vsync 488 ; trois commandes de l'IOP vues une seule fois dans PCSX2 (0x80000000, 0x80000002, 0x8000003f, sans doute des données prises pour des commandes).
  - Règle 5 : « JOURNAL: », « ONE SIDE ONLY: », « moment: » dans la remontée.
- **Écart de la vsync 18 461 corrigé (30/12, A903).** Cause : le script de manette du portage était décalé de 4 à 6 images. Les images de l'enregistrement de PCSX2 (p2m2) ont de l'avance sur ses vsyncs : un mouvement du stick de l'image 492 est lu par le jeu à la vsync 488, celui de l'image 524 à la vsync 518. Le banc supposait que l'image n de l'enregistrement est lue à la vsync n.
  - Mesure qui a écarté la minuterie de l'IOP : envois de padman au cycle près (`sif0 to … (iop cycle …)`), toutes les 2 vsyncs des deux côtés, 200 000 à 330 000 cycles EE après le début de la vsync ; les intervalles de 1 ou 3 venaient de l'attribution aux lignes de fin de vblank.
  - Correction : PCSX2 du banc 5560f1f, chaque lecture de la manette (commande 0x42) écrit ses boutons et ses sticks dans les événements (`padcmd … buttons … sticks …`) ; le banc construit le script de manette à partir de ces lectures (les pressions reprises de l'image de l'enregistrement qui a les mêmes six premiers octets), clé : le compteur une fois la trame d'avant jouée (`pad_polls`, `follow_script`). Les événements gardent ces lignes après réduction.
  - A903 : **identique sur 18 452 valeurs du compteur (18 600 vsyncs)** ; le banc l'a signalé lui-même (« AMÉLIORATION: partie20: no difference up to vsync 18600 (before: vsync 18461) »). A904 lancé jusqu'à 22 400 (fin de partie20 : menus, combat).
  - Règle 5 : la remontée dit d'où vient le script de manette (« pad: from PCSX2's own polls »).
- Remontée autonome, niveau 2 (30/12, demandé par Harry, après le niveau 1) : quand le banc est bloqué, il lance de lui-même Claude en mode non interactif (`claude -p`) avec son rapport ; Claude propose et écrit une nouvelle vérification, le banc la teste sur l'écart provoqué et la garde si elle marche, après relecture humaine (règles, dont l'interdiction de reprendre le code de PCSX2). Sans IA, ou avec un petit modèle local, ce n'est pas assez fiable pour écrire des vérifications d'émulation.
  - A904 (jusqu'à 22 400) : premier écart suivant à la vsync 19 334 (PCSX2 écran 0xb, le portage 0x8, dans les menus), au même compteur 19 188. Remontée par le temps (trames et champs non alignés). Le banc l'avait pris pour la même cause que la 18 461 (« CAUSE CONNUE … a regression? ») : la signature ne gardait que le premier événement de la remontée (« write » contre « vblank »), le même aux deux écarts. Corrigé : la signature contient aussi les écrans de la première différence.
  - Planches : le portage du banc affiche l'écran titre et le menu des arènes en anglais (« PRESS START BUTTON », « Quick Play ») quand PCSX2 est en français, et sans les fonds (logo, livre, décor). Le banc ne compare pas encore les images entre elles : à reprendre (langue de la console, rendu du banc).
- **Langue de la console (30/12, A905).** Le portage du banc lisait la langue au mauvais endroit de la NVM : 0x280 + 0xF, une zone vide de ce fichier, d'où la langue 0. Le deuxième bloc de configuration est à 0x2B0 sur les BIOS 1.70 et suivants (0x300 avant), le même bloc que celui déjà donné par les lectures de configuration du lecteur (`iop_cdvd.cpp`). La NVM du banc y porte la langue 2 (français), celle que PCSX2 donne au jeu. Les lectures du disque à la vsync 436 (secteur 595 325 dans PCSX2, 595 290 dans le portage) venaient de là : les textes d'une autre langue.
  - Correction (moteur e93a010) : `osdConfigFromNvm` prend le bloc selon la version du BIOS (ROMVER). Moteur mis à jour avec les 22 derniers commits du projet d'origine avant la modification.
  - Règle 5 : le rapport compare la langue des deux côtés (« console language: … » ; « LANGUAGE APART » sinon) : celle de la NVM de PCSX2 (PCSX2.ini, `[Folders] Bios` et `[Filenames] BIOS`) et celle de la ligne « the OSD settings from the console's NVM » du portage (`console_language_check`).
  - A905 (jusqu'à 22 400) : langue 2 des deux côtés ; écran titre et menus en français ; les lectures de la vsync 436 sont maintenant les mêmes. Premier écart toujours à la vsync 19 334.
- **Planches déformées (30/12, A905).** Les planches cadraient chaque image en coupant les « bandes noires » trouvées par leur luminosité (seuil fixé à la main) : sur l'écran titre du portage, presque noir, tout le haut était pris pour une bande et le reste agrandi. Les images brutes du portage (640x480) et de PCSX2 (825x619) sont toutes deux en 4:3 sans bandes. Correction : coupe en 4:3 d'après la taille seule, centrée (`shots.crop_bars`). Les fonds manquent bien dans le portage (le texte est à la même place que dans PCSX2).
  - Comparaison automatique des images : chaque planche reçoit une mesure (« PICTURES: sheet … X % apart », moyenne de l'écart de luminance sur toute l'image, et la case d'une grille 8x6 la plus différente, avec la luminance de chaque côté), les planches les plus différentes en premier. Aucune tolérance : la mesure dit de combien, pas « bon » ou « mauvais ».
  - Règle 5 : les lignes « PICTURES: » du rapport.
  - A906 : même passe jusqu'à 18 500 sans l'IPU du banc, pour savoir si les fonds manquants (écran titre, livre des menus) viennent de lui.
  - A906 non valable : sans l'IPU du banc, le portage s'arrête au premier film (vblank 1 115). Les logos fixes (namco, Sofdec/ADX) y manquent aussi. A907 (journal de l'IPU, jusqu'à 1 200) : l'IPU ne travaille qu'à partir de la vblank 1 115 ; les logos ne passent donc pas par lui.
  - Cause trouvée : le portage dessine la 2D (logos, fonds, livre) depuis son paquet `sc3_2d.pack`, en reconnaissant ce que le jeu lit sur le disque (`sc3_loads.cpp`, `noteReadAfter` juste après `sceCdRead`). Avec `PS2X_NO_NATIVE=cd`, `sceCdRead` est celui du jeu, sur l'IOP du banc : la lecture n'est finie que plus tard, et le portage regardait un tampon où les secteurs n'étaient pas encore arrivés. Rien n'était reconnu, rien n'était dessiné.
  - Correction (portage add9ee9) : quand la lecture finit après le retour de `sceCdRead` (`PS2X_NO_NATIVE` avec `cd`, ou `PS2X_CD_TIMED`), elle est notée quand `sceCdSync` dit le lecteur libre (adresse `CdSync` ajoutée), ou au plus tard à la lecture ou à la demande de fichier suivante. Le portage était déjà à jour avec le projet d'origine.
  - A908 : jusqu'à 1 200, pour voir les logos.
  - A908 et A910 (avec `SC3_STATS=1` et `SC3_TRACE_CD=1`) : toujours aucun logo ; ROOT.OLK est bien trouvé, mais aucune feuille du paquet 2D n'est reconnue (« leaves bound 0 »), et les sprites des logos sont perdus (« screen sprites 0x110258: 181 lost (no block 181) »).
  - Correction déplacée dans le moteur (règle 24) : les deux commits du portage (add9ee9 et la trace) annulés. Le moteur fournit `bozo/fills.h` : un portage demande à être prévenu quand un tampon de la RAM de l'EE a été entièrement écrit par un périphérique ; l'IOP du banc signale chaque transfert SIF0 (`fills::wrote`). Le portage n'en fait qu'un usage : dans `sc3_loads.cpp`, la lecture est notée quand le moteur dit que son tampon est rempli, au lieu de juste après `sceCdRead` (moteur 03b33ea, portage 9e4d8ec).
  - A911 : jusqu'à 1 200, avec les statistiques de la 2D.
  - A911 : **logos namco, Sofdec et ADX de retour** dans le portage, à la même place que dans PCSX2 (planches 004 et 005 : écart 1,9 % et 6,3 %, contre 2,3 % et 7,8 % sans eux). Restent : le fond noir du portage un peu plus clair (luminance 6 contre 2 chez PCSX2) et un léger décalage des logos. A912 : passe complète jusqu'à 22 400 (fonds de l'écran titre et du livre).
  - A912 : **fonds de l'écran titre et du livre des menus de retour.** Restent visibles sur les planches : l'image du portage plus claire (écart déjà noté le 11/12 : courbe de luminosité, à creuser) et, dans le livre des arènes, l'illustration de la page de droite absente du portage (planche 010, 20,1 %). Premier écart toujours à la vsync 19 334 (cause connue, non résolue).
- **Comparaison du son (30/12).** Les deux côtés écrivent leur mixage final, échantillon par échantillon (48 kHz, 16 bits signés, gauche puis droite) :
  - PCSX2 du banc (d32cbb0) : `BENCH_SOUND_FILE`, la sortie du cœur 1 après son volume général, avant le filtre et le volume de PCSX2 ; le nombre d'échantillons faits est ajouté à chaque ligne de vsync du journal d'événements (« snd N »). Le banc le demande pour la référence (`sound.raw` dans son dossier).
  - IOP du banc (moteur e79d7fd) : `PS2X_BENCH_IOP_SOUND`, la même sortie (cœur 1 après son volume général) ; une ligne « [bench-iop] vblank V snd N » par vblank. Le suivi l'écrit dans `follow/<partie>/port_sound.raw`.
  - Comparaison (`compare_sound`) : trame par trame, chaque trame prise à la première vsync où le compteur du jeu montre une valeur, des deux côtés. Aucune tolérance : une trame est la même seulement si chaque échantillon l'est. Le rapport donne le nombre de trames identiques, la première trame différente et celle dont le volume diffère le plus (échantillons différents, plus grand écart, volume RMS de chaque côté). La première trame différente est dessinée (`sound_first_apart.png` : PCSX2 en haut, le portage en bas).
  - Règle 5 : les lignes « SOUND » du rapport.
  - A913 (jusqu'à 22 400, nouvelle référence PCSX2 d32cbb0) : 861 trames sur 19 185 identiques à l'échantillon près. La « première trame différente » n'avait que sa longueur de différente (959 échantillons dans PCSX2, 960 dans le portage) ; le fichier du portage a ensuite été réécrit par une passe suivante (depuis un état). Corrigé : longueurs comptées à part, son du suivi gardé (`port_sound_follow.raw`).
  - A914 (jusqu'à 4 000) : les trames « différentes » dessinées étaient le même son, décalé (le portage 1 à 110 échantillons en avance). Le banc cherche maintenant, pour chaque trame, le décalage où tous ses échantillons se retrouvent dans le flux du portage (jusqu'à 4 800 échantillons, 0,1 s, de chaque côté) ; seules les trames introuvables comptent comme différences de son.
  - A915 (jusqu'à 4 000) : **le son est identique à l'échantillon près sur les 3 851 trames comparées** (347 sans décalage, dont 344 silencieuses ; 3 504 décalées). Le flux du portage est en avance de -112 à +3 échantillons (le plus souvent -110, environ 2,3 ms, un dixième de trame). Les trames ne commencent pas au même échantillon des deux côtés (959 à 961 dans PCSX2, 960 ou 800/801 dans le portage). C'est un écart de temps (la place des vsyncs par rapport à l'horloge du son), pas de contenu : à remonter avec le reste du temps.
  - A916 : passe complète jusqu'à 22 400.
  - A916 : son identique à l'échantillon près (décalé) jusqu'à la vsync 18 423 ; ensuite, sur l'écran titre et les menus, 699 trames introuvables (la première quasi silencieuse : volume 1 contre 11, la plus proche à -102 échantillons avec un écart moyen de 0) et des décalages jusqu'à +928 échantillons. Probablement un son lancé à un autre moment, à remonter avec le temps des menus.
- **Écart de la vsync 19 334 (30/12, en cours).** Les lectures du disque montrent qu'à la vsync 19 186 PCSX2 lit le fichier `/4/258` de ROOT.OLK et le portage `/4/368` (trouvés par les feuilles des paquets du portage) : l'adversaire du Jeu rapide n'est pas le même, alors que le compteur du jeu est identique. Le hasard du jeu est la piste.
  - Banc : l'état du hasard (lignes `random` et `decided` de `games/sc3_pal/state.txt`) comparé à chaque état de référence de PCSX2 (`eeMemory.bin`) avec la mémoire de l'EE du portage au même moment (`PS2X_STATE_DUMP_EE=1`, `ee_v<N>.bin`, effacée une fois comparée) : lignes « RANDOM: » (moteur et banc).
  - Règle 5 : les lectures « only in PCSX2 / only in the port » du rapport portent maintenant le nom du fichier du disque et, dans ROOT.OLK, celui de sa feuille (`disc_namer` ; section `[disc]` de `games/sc3_pal.toml` : l'archive et les listes de feuilles du portage).
  - A917 : jusqu'à 19 400.
  - A917/A918 : l'état du hasard diffère dès le premier état de PCSX2 (vsync 2 000) : générateur de la bibliothèque C, twister et TT800. Ce n'est pas un simple décalage de pas (aucun nombre de pas du générateur de la bibliothèque C ne mène de l'un à l'autre).
- **Brique « temps de l'EE » (30/12, demandée par Harry : la dernière grosse brique).** Le code du jeu reste recompilé ; il s'agit de compter son temps comme la console : les instructions (déjà par le modèle de PCSX2, `PS2X_CONSOLE_TIMING`), les transferts graphiques, les minuteries et les compteurs de performance, et le temps du démarrage de la console avant le jeu.
  - Première étape, la graine du hasard : le jeu la fait au démarrage (0x12d5dc-0x12d604) avec PCR0 + PCR1 + le compteur de T3, gardés sur 12 bits.
  - PCSX2 du banc (1f1dbf9) : trace d'instructions possible dès le lancement (`BENCH_TRACE=<lo>-<hi>@<f0>-<f1>:<fichier>`) ; la référence trace les instructions de la graine (`seed_trace.txt`). Moteur : `PS2X_CLOCK_READ_LOG=<n>`, les n premières lectures des horloges (Count, PCR0, PCR1, chaque minuterie) avec leur moment. Rapport : ligne « SEED » (la graine des deux côtés).
  - A919/A920 : graine 0x8a9 dans PCSX2, 0x32e dans le portage. PCSX2 : PCR0 0x117d9ac, PCR1 0, T3 0x8efd. Le portage : PCR0 0x117f837, PCR1 0x117f837, T3 0x52bf.
  - Causes : (1) PCR1 comptait alors que son événement (16) le désactive ; le moteur ne compte plus qu'avec un événement qui suit l'horloge (1-3, 12-15, comme la référence) et un bit de mode. (2) T3 compte les lignes depuis le démarrage du BIOS : le portage commence au jeu, il lui manquait 0x3c3e lignes. Le banc mesure maintenant ce compte de départ sur PCSX2 (`boot_clock.txt`, `PS2X_BOOT_T3`), comme la phase de la première vblank. (3) PCR0 : 7 819 cycles de plus dans le portage sur l'intervalle où le jeu le fait compter (environ 3 trames) : écart de temps de l'EE, à remonter.
  - Règle 5 : « SEED », « SEED T3 » dans le rapport.
  - A921 (mesure) puis A922 (avec le compte mesuré) : jusqu'à 2 100.
  - A921/A922 : T3 non relevé dans le portage : il ne lit pas la minuterie, ses lectures de T3 sont remplacées par sa propre horloge (`sc3_clock.cpp`, « lines », patch du jeu à 0x12d5e4-0x12d5f0), qui prend déjà le décalage d'horloge du moteur (`clockDrift`, le même que `PS2X_CLOCK_DRIFT`). Correction dans le moteur, sans toucher au portage : `PS2X_BOOT_CLOCK=<cycles>`, le temps de la console avant le jeu, ajouté dès le départ à ce que le jeu lit des horloges (minuteries, Count, l'horloge du portage). Mesuré par le banc à partir de T3 au moment de la graine (`boot_clock.txt`) ; `PS2X_BOOT_T3` retiré.
  - A923 (mesure : 291 055 954 cycles, environ 49,3 trames) puis A924 : **T3 identique à la graine (0x8efd des deux côtés).** La graine diffère encore (0x8a9 contre 0x734) par PCR0 seul : 7 819 cycles de plus dans le portage. PCR0 mesure le temps entre la dernière remise à zéro des compteurs par le jeu (0x42c910) et leur arrêt (0x42c988) au démarrage.
  - Banc : le PCSX2 du banc (1acb06d) accepte une deuxième plage dans `BENCH_TRACE` ; la référence trace aussi ces deux routines (ligne `trace` de `state.txt`) ; le moteur journalise les écritures de PCCR, PCR0 et PCR1 avec leur moment (`PS2X_CLOCK_READ_LOG`). A925 : jusqu'à 2 100.
  - A924 : une trame de son introuvable à la vsync 558 (logos), apparue avec l'horloge de démarrage : à regarder avec le hasard.
  - A925 : remise à zéro des compteurs (0x42c910) et arrêt (0x42c988), placés dans leur trame : remise à zéro à la vsync 146 +4 115 729 cycles dans PCSX2, à la vsync 64 +4 110 025 dans le portage (5 704 cycles plus tôt) ; arrêt à la vsync 150 +829 110 contre la vsync 68 +831 232 (2 122 plus tard). Rapport : ligne « SEED counters » (règle 5).
  - Cause probable : la remise à zéro suit le changement d'une ligne de T3 (le calibrage du démarrage, 0x12d6c0). Les lignes du portage étaient une simple division de l'horloge, de longueur NTSC 18 724 cycles puis PAL, recomptées depuis le cycle 0 à chaque changement de mode ; la console (et la référence) les compte en continu depuis l'allumage, chaque ligne coupée en partie dessinée (83,68 %) et partie blanche, avec les fractions perdues ajoutées une fois par trame, au début de la vblank.
  - Moteur : `PS2X_HSYNC_PCSX2=1` (dans `PS2X_PCSX2_LIKE`), une chronologie des lignes comme la référence, depuis l'allumage (`runtime/ee/hsync.cpp`, écrit d'après ce que fait PCSX2, sans son code) : le temps du BIOS avant le jeu (`PS2X_BOOT_CLOCK`, désormais le temps depuis l'allumage, mesuré par l'écart entre les vsyncs des deux côtés avant la graine), parcouru au mode du démarrage (30 images/s, 525 lignes) avec ses vblanks ; les changements de mode du jeu ; T3 sur l'horloge des lignes compté par elle, depuis la ligne où le BIOS l'a lancé (`PS2X_BOOT_T3_LINES`, mesuré par le banc). Service pour les portages : `bozo::port::hsyncLines`, `lineTimer`, `cyclesToNextHblank`. Portage : `sc3_clock.cpp` (lignes du jeu) les prend quand le moteur les tient (usage minimal, règle 24).
  - A926 à A928 : jusqu'à 2 100 (mesure du temps depuis l'allumage, puis de la ligne de départ de T3, puis vérification).
  - A926-A928 : compilation réussie ; aucune régression (identique sur 1 952 valeurs du compteur). Mesures : `PS2X_BOOT_CLOCK=406646193` (allumage → cycle 0 du portage), `PS2X_BOOT_T3_LINES=6432`. A928 : T3 identique à la graine. Mais la remise à zéro et l'arrêt des compteurs n'ont pas bougé (-5 704 / +2 122 cycles) : ils ne dépendent pas des lignes. L'écart de PCR0 vient donc du temps du travail du jeu dans la trame 146 (et 150) : à remonter avec la chronologie des événements de la trame.
  - Son : avec l'horloge de démarrage, une trame des logos (vsync 558) n'est plus retrouvée (écart moyen 688) ; sans elle (A926, ancienne horloge), le premier écart de son était à la vsync 1 243 (trame quasi silencieuse). Le jeu semble lire T3 aussi pour son son : à regarder avec le reste du temps.
- **Compilation sans VM (31/12, décidée le 29/12, laissée de côté depuis A903 : oubli signalé à Harry).** `build.py --host-check` (A929) : le Linux hôte a déjà GCC 15, Clang 21, CMake 4.2, Ninja 1.13, Python 3.14, Docker 29, et un MinGW-w64 GCC 13 (modèle de threads win32) ; 16 processeurs, 154,8 Go libres. Le compilateur croisé retenu est dans une image Docker (`mstorsjo/llvm-mingw`), rien installé sur le système, tous les processeurs utilisés. Le nouvel exécutable devra donner exactement les mêmes résultats que celui de la VM avant d'être adopté.
  - Mise en place (31/12, validée par Harry) : `build.py` compile dans le conteneur quand `[build] docker = true` (`games/sc3_pal.toml` ; `build.py --vm` pour la VM). Image `mstorsjo/llvm-mingw`, épinglée par son empreinte à la première récupération (`runs/<jeu>/cross_image.txt` : `sha256:2fc94d9f…`). Tout se passe dans `<banc>/cross` : les deux arbres (branches bench du portage et du moteur, mis à jour par git sur l'hôte), un FFmpeg 9.0.2 statique pour Windows compilé une fois avec la configuration du kit (LGPL, mêmes décodeurs), le recompilateur et l'écrivain d'externes compilés pour Linux (`SC3_HOST_TOOLS`, déjà prévu par le CMake du portage pour une compilation croisée), les fichiers du disque extraits de l'ISO, puis le jeu compilé en croisé (même configuration que `sc3_build.py` en mode banc) avec tous les processeurs. L'installation copie les fichiers qui diffèrent dans le dossier du jeu, comme celle de la VM (`cross_build.sh`, `docker_build`).
  - A930 : première compilation (FFmpeg, outils, disque, jeu).
  - A930 : compilation réussie en 21,7 min (première fois : FFmpeg, et tous les paquets refaits) ; `sc3.exe` de 105 Mo (130 Mo dans la VM). Paquets 2D et modèles de même taille que ceux de la VM (listes de feuilles en fins de ligne LF au lieu de CRLF). A931 : installé.
  - A932 (même test qu'A928) : **pas identique.** Premier écart à la vsync 415 ; dès la première vsync, 2 cycles plus tard ; une lecture du disque 4,2 M cycles de l'IOP plus tard. Cause : les outils de compilation (l'écrivain d'externes) étaient compilés sans FFmpeg, si bien que les fonctions de libmpeg (sceMpegCreate…) manquaient à la liste des externes : le code généré appelait le code du jeu là où celui de la VM appelle le moteur (journal : les lignes « sceMpeg… left to the game's own code » absentes). Correction : un FFmpeg pour Linux aussi, pour les outils. A933 : nouvelle compilation, A934 : même test.
  - Règle 5 : la comparaison des deux journaux du portage (VM contre Docker), faite à la main, est à ajouter au banc (`build.py` : une passe de vérification après un changement de compilateur).
  - A933/A934 : FFmpeg pour Linux ajouté aux outils ; les lignes sceMpeg sont là, mais toujours pas identique : la première vsync prise au cycle 1 315 414 au lieu de 1 315 412 (la VM : 1 315 412 à chaque passe, quelle que soit l'horloge de démarrage), la première commande SIF 7 cycles de l'IOP plus tard. La liste des externes et le code généré (`sc3_000.cpp`, copié de la VM par `build.py --get`) sont identiques octet pour octet : l'écart vient du moteur ou du portage compilés par Clang/libc++ (Docker) au lieu de GCC/libstdc++ (MSYS2).
  - Incident : A932/A934, partis sur une autre route, ont réécrit `boot_clock.txt` avec une horloge de démarrage fausse (337 833 387). Remis à la valeur mesurée sur A926-A928 ; le banc ne garde plus une mesure qui s'écarte de plus d'une trame de la précédente (les vsyncs appariées ne sont alors pas les mêmes).
  - En attendant, la VM reste la compilation du banc (`[build] docker = false`, `build.py --docker` pour l'essayer ; exécutable de la VM réinstallé, A935/A941). A939/A940 : l'exécutable Docker essayé de nouveau avec la bonne horloge de démarrage.
  - A940 : l'exécutable Docker de nouveau à part dès la vsync 1 (1 315 414), le jeu parti autrement (premier écart à la vsync 415). Le banc écrivait alors les lignes T3 d'une horloge de démarrage refusée (6432 -> 10233) : corrigé, une horloge refusée ne mesure plus rien.
  - A942 (`build.py --compare-gen`, règle 5 : toutes les sources générées et les options des deux caches comparées d'un coup) : 45 fichiers sur 47 identiques, les 2 autres la liste des externes (chemin d'en-tête et fins de ligne seulement) ; options les mêmes (`-O3 -DNDEBUG`). La cause : le compilateur, GCC 16.2 (MSYS2 UCRT64, le kit `C:/sc3/kit2`) dans la VM, Clang 23 dans Docker.
  - La compilation sur l'hôte sous Wine avec le kit même de la VM (`build.py --fetch-kit /c/sc3/kit2`, une fois : 0,45 Go dans `cross/kit2` ; puis `build.py --wine`) : le `sc3_build.py --bench` de la VM, ses GCC, CMake, Ninja et Python, tous les processeurs ; un préfixe Wine à lui dans `cross/wine`, rien d'installé sur le système. A944 : 32 min la première fois (textures et modèles 25 min, gardés ensuite ; compilation 4,4 min sur 16 processeurs).
  - A946 : l'exécutable Wine identique à celui de la VM (A928) ligne pour ligne sur les 2100 vsyncs (cycles des vsyncs, SIF, graine, compteurs). Adopté : `[build] wine = true` (`build.py --vm` pour la VM, `--docker` pour l'essai Docker).
- Brique du temps de l'EE, les compteurs de la graine (A946-A951) :
  - Entre la pose des compteurs (0x42c910) et leur arrêt (0x42c988), le jeu fait une vingtaine d'appels RPC à l'IOP ; après chaque réponse, le portage envoie sa demande suivante 500 à 1 100 cycles plus tôt que PCSX2. Piste : le noyau de la console exécute chaque appel système en code, celui du moteur répond sans rien compter.
  - PCSX2 du banc (`BENCH_KERNEL_TIMES`) : chaque appel système, chaque interruption et chaque retour (ERET) avec son cycle de l'EE. Le banc mesure le temps de chaque appel (médiane des retours au même endroit) avant de réduire le journal (`kernel_times.txt` de la référence) et le donne au portage (`PS2X_KERNEL_CYCLES`) ; il garde les lignes du noyau des vsyncs 100-199.
  - Moteur : `PS2X_KERNEL_TIMED` compte ce temps à chaque appel (par `syscall` et par la fonction remplacée), `PS2X_KERNEL_LOG=<de>-<à>` note chaque appel dans une plage de cycles.
  - A950 : de la vsync 146 à la pose, 111 appels dans PCSX2, 5 seulement passés par le compte du portage (les autres atteints par leur fonction) ; corrigé (A951).
  - A949/A951 : pire. La pose 41 449 puis 64 656 cycles plus tard que PCSX2 (5 704 plus tôt sans), et A951 un premier écart à la vsync 433 (aucun sur 2100 sans). Retiré de `PS2X_PCSX2_LIKE` (non-régression) ; la règle reste dans le moteur, éteinte. À vérifier avant de la rallumer : si le cycle de PCSX2 à l'entrée d'un appel compte déjà le bloc du jeu qui le précède (compté deux fois dans le portage).
  - `boot_clock.txt` remis à 406 646 193 / 6432 après ces essais.
  - Appel par appel (A951 contre la référence) : avec le temps du noyau compté, le temps du jeu entre deux appels est le même des deux côtés à 4 cycles près, et l'attente entre une réponse de l'IOP et la demande suivante aussi (à ±300 cycles, contre -600 à -2 000 sans) : la mesure est juste. Ce qui reste : l'IOP répond plus vite dans le portage (1 100 à 1 600 cycles de l'EE de moins sur une petite commande, 60 000 sur une lecture de disque) ; compter le noyau sans corriger l'IOP déplace la pose, d'où la régression.
  - IOP du banc : les canaux SIF finissaient à l'instant de leurs données. `PS2X_SIF_DMA_TIMED` (dans `PS2X_PCSX2_LIKE`) : la fin de SIF0 un cycle de l'IOP par mot (deux au-delà de 1 000 mots), celle de SIF1 un cycle par quatre mots, le canal occupé jusque-là (écrit d'après le fonctionnement documenté, sans code de PCSX2). A953 : aucun écart sur 2100 vsyncs, les paquets SIF dans le même ordre sur 111 au lieu de 8 ; PCR0 6 515 cycles de moins (7 821 de plus avant), la pose 8 632 plus tard, l'arrêt +2 122. Gardée. Les petites commandes restent environ 150 cycles de l'IOP plus rapides : la suite de la brique (le temps de l'IOP lui-même).
  - A954 (avec le noyau compté en plus) : pose +66 704, encore pire tant que l'IOP n'est pas réglé.
  - `replay.py --trial` : un essai de règle n'écrit plus les fichiers mesurés (`boot_clock.txt`, `boot_phase.txt`), qu'A949-A954 avaient réécrits ; `boot_clock.txt` mis à la mesure d'A953 (406 646 193 / 6433).
  - IOP du banc, deux façons de PCSX2 (sa documentation : un multiple 7 cycles de plus, une division 40 ; une interruption prise seulement à la fin d'un bloc de code) : `PS2X_IOP_MULDIV_CYCLES` et `PS2X_IOP_BLOCK_INTERRUPTS`, éteintes. Essais (`--trial`) : A955 (multiples) PCR0 123 251 cycles de moins, la pose +127 416 ; A956 (interruptions) 12 659 de moins, la pose +14 776 ; A957 (les deux) comme A955. Tous plus loin que A953 (6 515) : pas gardées. Suite : le cycle de l'IOP sur les lignes SIF des deux côtés, pour mesurer le temps de l'IOP entre une commande reçue et sa réponse.
  - A958 : PCSX2 du banc note le cycle de l'IOP sur ses lignes SIF ; la référence refaite (aucune régression : comme A953). Temps de l'IOP entre une commande reçue et sa réponse, commande par commande (cycles de l'IOP) : les petites commandes à quelques dizaines de cycles près (-31 à -63 pour 0x12-0x15 ; les écarts calculés avant en cycles de l'EE, ×8, étaient grossis) ; celles qui attendent le disque s'écartent de milliers de cycles dans les deux sens (0x0b-0x11 : -5 500 à -22 000 ; 0x1f : -7 288 ; 0x21 : +3 187 ; 0x2e : +6 944). La part qui reste de la brique du temps de l'EE est donc surtout le temps du lecteur (le modèle du disque de l'IOP du banc), pas l'IOP lui-même.
  - A959-A962 : l'IOP du banc note ses recherches (`cdseek`) et chaque secteur remis (`cdsector`), PCSX2 aussi (lignes gardées dans la référence réduite). Sur les secteurs 1768010-1768029 : PCSX2 les remet par paquets (6 145 cycles quand il a de l'avance, 30 000 à 37 000 quand il n'en a plus), avec 1 à 2 secteurs lus d'avance ; le banc un à un, tous les 15 847 cycles, sans jamais d'avance. A960 (`PS2X_CD_SECTOR_RESTART`, le secteur suivant compté de nouveau à chaque remise) : écart à la vsync 434, pas gardé. Les deux côtés notent aussi les attentes du DMA du lecteur (`cdwaitdma`, `cddmastart`).
  - Règle 5 : `trace_seed_time` (replay.py) fait seul ce qui a été suivi à la main de A946 à A962, à chaque test, après les lignes SEED : `RPC TIMES` (chaque commande de l'envoi à la réponse, en cycles de l'IOP, les écarts triés), `KERNEL CALLS` (les appels au noyau par numéro, PCSX2 contre le portage, qui les note maintenant à chaque suivi), `DRIVE seeks` (les recherches appariées par secteur, la première dont l'état diffère, les temps par secteur des deux côtés) et `DRIVE sectors` (les écarts entre secteurs et la lecture d'avance des deux côtés, le premier secteur qui diffère). Premier résultat : PCSX2 lit souvent à 16 749-16 757 cycles par secteur (des lectures que le banc ne note pas : 581 recherches contre 161), et sa lecture d'avance est en moyenne de 0,69 secteur contre 0,13.
  - A963-A968 : le lecteur du banc et celui de PCSX2 lisent chaque secteur d'avance au même cycle ; la différence était le moment où un secteur est remis au jeu quand rien n'est d'avance : PCSX2 compte l'attente comme le temps écoulé depuis la dernière mise en route du secteur suivant plus sa durée entière (sa documentation), et traite le secteur lu d'avance avant l'étape de lecture tombant au même cycle. `PS2X_CD_WAIT_PCSX2` (IOP du banc) fait de même : A967, les remises au cycle près de PCSX2, la lecture d'avance 0,68 contre 0,69 (0,13 avant), aucun écart sur 2100 vsyncs, gardée dans `PS2X_PCSX2_LIKE`. La pose des compteurs de la graine tombe pourtant 565 688 cycles plus tard que dans PCSX2 : un autre écart du même chargement, suivi par `RPC TIMES in the seed's window`.
  - La graine donnée d'un côté à l'autre (décidé le 31/12) : dans les deux sens, selon où l'enregistrement a été fait (fait dans PCSX2 : la graine de PCSX2, lue dans la trace de sa référence, donnée au portage ; fait dans le portage : la sienne donnée à PCSX2 au démarrage, comme depuis le 26/12). Le moteur fournit `seedHook` (la graine du jeu notée, celle du banc posée, `PS2X_ARG_SET`) ; un portage n'en garde qu'une ligne, l'adresse de sa fonction de graine pour la liste des fonctions remplacées à la compilation. `--own-seed` garde la graine du portage (la brique du temps mesurée seule).
  - `autostate.py` : les lignes de `state.txt` trouvées par le banc, pour tout portage du moteur, vérifiées contre le fichier à chaque suivi (`AUTO STATE`), écrites quand il n'en a pas. Faites : `seed` (les lectures des horloges faites une fois, suivies dans le code jusqu'à l'appel qu'elles nourrissent) et `trace` (les routines qui écrivent PCCR), identiques aux lignes écrites à la main. Restent : random, decided, timer, clock, vblank, pad et ses variantes, check, observe, resync, skip, phase, phasestate, loaded.
  - Le banc imprime `RULES.txt` (ses règles et celles du travail) en tête de chaque résultat ; une règle encore à l'essai donnée à un test en fait un essai de lui-même (aucun fichier mesuré écrit).
  - A969-A970 : la graine de PCSX2 donnée au portage (graine identique des deux côtés), le crochet de la graine dans le moteur (`seedHook`, règle 25). A971 : mots de temps (premier essai, carte trame → vblank fausse, corrigée).
  - A972-A976 (jusqu'à 3 500) : premier écart à la vsync 3 356 (PCSX2 sort du film d'intro, écran 0x31 ; le portage reste à l'écran 0x1e). Le film n'avait en fait jamais démarré dans le portage : sa lecture en flux s'arrête au secteur 542 907 (MOVIE.AFS), ses trames sont figées dès la vblank 1 116, et le jeu ne redemande jamais la suite du flux (appel RPC 0x579090 fonction 1, fait par PCSX2 aux vsyncs 1 201, 1 250, 1 268 ; une seule fois dans le portage). Invisible jusqu'à 3 356 : l'écran et le compteur restent les mêmes. Recherche par élimination : A972 (graine propre au portage), A973 (sans `PS2X_CD_WAIT_PCSX2`), A974 (sans `PS2X_SIF_DMA_TIMED`), A975 (sans `PS2X_HSYNC_PCSX2`) toujours bloqués ; A976 (sans l'horloge de démarrage) **identique jusqu'à 3 500**.
  - Cause : l'IPU du banc compte sur l'horloge que lit le jeu (EE + temps de démarrage, 406 M cycles), mais posait ses événements sur les échéances du noyau, comptées sur l'horloge de l'EE seule : chaque fin de travail de l'IPU arrivait 406 M cycles trop tard, le lecteur du film attendait sans fin. Corrigé dans le moteur (`io.cpp` : les événements de l'IPU posés sans le décalage, rendus avec). A978 : vérification, horloge de démarrage gardée.
  - Règle 27 (nouvelle, `RULES.txt`) : ce que le jeu joue est vérifié, pas seulement ce qu'il montre. Le banc dit maintenant en tête : `DISC DIFFERENCE` (une lecture du disque faite par PCSX2, jamais par le portage), `FILE NEVER READ` / `FILE READ LATE` / `FILE READING STOPPED` (fichiers du disque par nom), `FROZEN` (plus aucune trame du portage pendant plus de 300 vblanks), `SOUND MISSING` (une seconde avec du son d'un seul côté), `RPC MISSING` (un appel au processeur d'entrées-sorties que le portage ne refait pas). A977 et A975 les ont tous donnés seuls sur le film bloqué.
  - `autostate.py` (règle 26) : trouvées seules et identiques aux lignes écrites à la main : `seed`, `trace`, `random` (les trois : état de `rand()` par son pointeur, variables de la bibliothèque, tables du twister et du TT800, par les constantes des générateurs), `skip` (la fonction qui brasse le hasard, appelée dans les boucles d'attente), `pad` (appel et tampon de `scePadRead`, notés par le moteur). Mots de temps (A977, `--autostate`) : 31 trouvés dans les logos et l'intro, dont `0x473e08` (le numéro de trame, ligne `padhold`) et `0x473dbc` ; les compteurs des combattants et de la caméra ne se trouvent que pendant un combat. Restent : `decided`, `check`, `observe`, `resync`, `phase`, `phasestate`, `loaded`, `clock`, `padlogic`, `padtable` (construite dès que l'horloge des combattants est trouvée).
  - A978 (horloge de démarrage gardée, IPU corrigée) : **identique jusqu'à 3 500**, film d'intro compris. A979 (jusqu'à 22 400) : **identique sur 22 252 valeurs du compteur (22 400 vsyncs)** ; avant, premier écart à la vsync 19 334. Le banc signale seul l'écart suivant (règle 27) : une voix (`VOICE.AFS`, secteur 1 679 699) lue par PCSX2 à la vsync 21 238 et jamais par le portage, avec les appels RPC 0x5646d0/0x410 et 0x411 manquants aux vsyncs 21 246 et 21 424.
  - `autostate` fabrique maintenant le `state.txt` d'un nouveau jeu dès son premier passage : `--state-file` (fichier vide ou absent), passage mené jusqu'au bout (pas d'arrêt au premier écart), toutes les sortes de lignes écrites dans `state.auto.txt` au format lu par le banc, celles qui manquent ajoutées au fichier. A980 : Soulcalibur III traité comme un nouveau jeu, sans `state.txt`, pour comparer le fichier fabriqué à celui écrit à la main.
  - **Ancienne méthode retirée (31/12)** : le rejeu image par image (PCSX2 avancé image par image et recalé sur le portage à chaque appui, avec les lignes `check`, `padtable`, `resync`, `phasestate`, `observe`, `vblank`, `phase`, `clock`, `pad…` de `state.txt`) ne servait plus : le suivi (`--port-follow`) l'a remplacé et ne lit que `seed`, `trace`, `random`, `decided`, `skip`, `timer` et `loaded`. Retirés : son chemin dans `replay.py` et 45 fonctions qu'il était seul à utiliser (13 552 → 11 400 lignes), les lignes correspondantes de `state.txt` (189 → 86 lignes), leurs chercheurs dans `autostate.py`, et la surveillance de `scePadRead` dans le moteur. A982 : passe complète jusqu'à 22 400 avec le banc allégé (doit rester identique comme A979). A981 : la même sans `skip`, pour savoir si cette ligne sert encore.
  - Feuille de route (validé le 31/12, pour plus tard) : quand le banc a trouvé le composant fautif (`ACTIVITY ORIGIN`), il essaie de lui-même chaque règle existante de ce composant (`TRIAL_RULES`), garde celle qui fait disparaître l'écart sans régression, et laisse le reste ; il n'écrit jamais de code. Ensuite : la recette de la compilation sous Wine (le dossier d'outils `cross/kit2` refait sans la VM, à partir des paquets MSYS2 aux versions exactes, vérifiés par leur empreinte), pour tout utilisateur Linux.
  - Décidé (31/12) : la « prise » du banc dans le moteur (le point d'accroche demandé dans l'issue #441 du moteur) faite tout de suite, sur une branche à part (`bench-seam` du fork du moteur) pendant que A981-A986 tournent, puis fusionnée dans `bench` avec une passe complète de non-régression (identique jusqu'à 22 400 comme A979). Tous les branchements du banc éparpillés dans le moteur (IPU dans `io.cpp`, IOP dans `free_host.cpp`, journaux du noyau) passent par un seul endroit, avec une seule règle de temps entre le moteur et le banc (le défaut du film de A973 venait d'un mélange de deux horloges à un de ces branchements).
  - Prise faite (31/12, branche `bench-seam` du moteur) : le code du banc rangé dans ses propres fichiers, compilés seulement avec `BOZO_BENCH` (`host/free_host_bench.cpp`, `ee/kernel_bench.cpp`, `ee/dispatcher_bench.cpp`, `ee/watch_bench.cpp`, `libs/io_bench.cpp`, `port/port_bench.cpp`, plus `bench_iop/` et `bench_ipu/`) ; dans le moteur, seulement des appels d'une ligne et des versions vides en ligne pour la version joueur (`bozo/bench_seam.h`, `bozo/bench_env.h`). Tous les réglages du banc passent par `bench::env`, constant nul dans la version joueur ; les surveillances mémoire (`ops_mem.h`) et le modèle de temps console (`recomp.h`) y sont des constantes, aucun test dans le code du jeu.
  - Retiré en même temps : les anciennes règles des bibliothèques natives (CD, SIF, carte mémoire, minuteries, son, modules IOP compilés, pilote de la manette, préparation des films de Sofdec) — le banc fait tourner les bibliothèques du jeu contre son IOP (`PS2X_NO_NATIVE`) ; le modèle du lecteur CD de `cd.cpp`, écrit trop près du code de PCSX2, part avec elles. Réglages sans usage retirés : `PS2X_BOOT_INTC`, `FIELD_INVERT`, `CLOCK_DRIFT`, `CONSOLE_TIMING_DIE`, `CYCLE_LOG_DI`, `THREAD_LOG`, `GAME_KERNEL`, les journaux d'événements non lus. `hsync.cpp` : la part dessinée d'une ligne écrite à partir du minutage vidéo du GS (718 points d'horloge sur 858), même valeur.
  - Restent dans le moteur, volontairement : les corrections de justesse utiles à tous, à proposer à part au moteur d'origine — arrondis du FPU et du VU0 vers zéro (`ops_fpu.h`, `ops_vu0.h`, `recomp.h`), compteurs de performance qui ne comptent que sur un évènement d'horloge (`perfCounter`), interruptions tenues pendant une section DI, lecture du disque remise au jeu (`fills.h`, service général), entrées brutes et horloge du jeu du script de manette, captures en mode pas à pas nommées par l'image présentée (`window.cpp`, `renderer.cpp`).

### Avancement (mis à jour le 31/12/2026, 19h)

(Historique : la feuille de route à jour est en tête du document.)

Remplace le tableau du 22/12 (l'ancienne méthode image par image, qu'il suivait, est retirée).

```
Partie A — SC3, la partie20 suivie de bout en bout (22 400 vsyncs)
A1   Identique sur la partie (compteur du jeu)          █████████░  95 %   (22 252 valeurs identiques ; reste : VOICE.AFS à 21238)
A2   Son identique                                      ██████░░░░  60 %   (84 % des champs ; écarts dès la vsync 558)
A3   Enregistrement PCSX2 rejoué par le portage         ████████░░  80 %   (A983 fait ; A984 : SE.AFS jamais lu, écart à 297)

Partie B — Briques du banc
B1   IOP du banc (lecteur, SIF, SPU2, manette)          █████████░  95 %   (SIF1 lève sa cause DMAC à chaque fin : A998)
B2   IPU du banc                                        ██████████ 100 %
B3   Temps de l'EE (horloge de démarrage, compteurs)    ███████░░░  70 %   (compteurs posés 565 000 cycles plus tard)
B4   Vérifications de ce que le jeu joue (règle 27)     ██████████ 100 %   (films, sons, disque, appels IOP, image figée)
B5   Remontée jusqu'au composant (règle 28)             ███████░░░  75 %   (fausses origines VIF/GIF et SIF1 corrigées ; A994)
B6   Remontée dans le composant (commande, calcul)      ░░░░░░░░░░   0 %
B7   Essai seul des règles du composant (TRIAL_RULES)   ░░░░░░░░░░   0 %

Partie C — Outil
C1   Ancienne méthode retirée                           ██████████ 100 %
C2   Prise dans le moteur (issue #441)                  █████████░  95 %   (rangée, A993 identique ; A998, puis la PR)
C3   autostate : state.txt fait seul                    ███████░░░  70 %   (seed, trace, random, skip trouvés ; decided, timer, loaded : A996)
C4   Compilation par Docker                             █████░░░░░  50 %   (A986/A990 : FFmpeg sous Wine ; A995)
C5   Bêta : installation guidée (ISO, portage, BIOS)    ░░░░░░░░░░   0 %

Partie D — Après
D1   Deuxième jeu (Steambot Chronicles)                 █░░░░░░░░░   5 %
D2   PR du banc (découpées)                             ░░░░░░░░░░   0 %
D3   PR arrondi vers 0 (FPU, VU0)                       █████████░  90 %
D4   Packs PCSX2 du moteur 0.7.126 : correctif SC3       ░░░░░░░░░░   0 %   (mis de côté sur la branche bench)
N1   Déterminisme sur un autre PC (netplay)             █████████░  90 %
M1   Étude de R-AE (mods)                               ░░░░░░░░░░   0 %
```
  - Suite (31/12, 21h) : A993, A998 et B002 identiques sur 22 252 valeurs (prise, SIF1, copie du scratchpad : aucune régression). Les fausses origines (VIF, GIF, SIF1, scratchpad) mises à part seulement tant que le jeu n'a aucun gestionnaire activé dessus (ligne `enabled` des act). Piste nouvelle pour VOICE.AFS à 21238 : l'état du hasard (`*0x579de0+0xa8`) diffère déjà à l'état de la vsync 20000 (identique à 18000). Compilation Docker sans Wine (mingw-w64 GCC, B007/B008) ; proposé : un GCC 16.2 fait dans l'image, aux versions du kit officiel.
  - À faire avant la ligne droite (31/12, 22h, validé) : vérifier tout le travail du jour (compilation Docker GCC 16.2 et `.exe` identique, points de reprise B010/B011, autostate B005, mesures de démarrage B006), puis un test de non-régression complet sur l'état final. Une fois Docker validé : retirer du banc toute la compilation par Wine (ancien `Dockerfile`, `cross/make_kit.py`, mode `--docker-wine` de `build.py`) et supprimer sur le host les dossiers Wine et kit de la VM sous `cross/`. Restes non bloquants : correctif de textures du portage pour le moteur 0.7.126 (6b9e971 mis de côté sur `bench`), proposition de la prise au moteur d'origine, PR des corrections de justesse (arrondi vers zéro FPU/VU0, compteurs de perf).
  - Image Docker de compilation (31/12, 22h, validé) : `ghcr.io/rogerbytes/sc3-bench-build`, publique, faite par GitHub (`bench-image.yml`) à partir de `tools/bench/cross/Dockerfile.cross`, son étiquette est l'empreinte de ce fichier. Contenu actuel : GCC 16.2.0, binutils 2.47 et mingw-w64 dbbc8e99d (UCRT, configuration de MSYS2), CMake, Ninja, Python 3, Git, NASM (Debian trixie). Encore faits hors de l'image, au premier build sur le host (`cross_build.sh`) : FFmpeg 9.0.2 pour Windows et pour le host (LGPL), et les sources téléchargées par CMake (SDL3 3.4.20, ImGui b1bcb12). À faire : les mettre dans l'image (pour un autre développeur, rien à recompiler), et une vérification automatique dans `build.py` : les versions épinglées par le portage et le moteur (kit `scripts/make_build_kit.py`, `runtime/CMakeLists.txt`) comparées à celles de l'image, l'image dite à refaire quand l'une change. L'image doit suivre les versions du portage ; une version changée dans le Dockerfile refait l'image d'elle-même.
  - PyPy pour les paquets (31/12, 22h50) : le paquet de textures du portage (`scripts/sc3_texture_pack.py`, Python pur) prend 24 min dans la compilation Docker, avec tous les processeurs. B017 (`build.py --pack-check 20`, 308 feuilles sur 6152) : Python 3.13 149 s, PyPy 7.3.19 11 s, paquet et clés identiques à l'octet près. PyPy est dans l'image du banc. À proposer plus tard au moteur d'origine (validé, pas tout de suite) : un service général du moteur qui choisit l'interpréteur des scripts de construction des portages (PyPy s'il est là, sinon Python), utilisé par chaque portage pour ses paquets (`native_pack` est déjà du moteur), et PyPy fixé et vérifié dans le kit Windows. Preuve à joindre : les paquets identiques et les temps.
  - Compilation Docker validée (31/12, 23h50) : B018 jeu et paquets en 2 min 47 s (GCC 16.2, PyPy) ; B021 paquets Docker = Wine (kit de la VM) = Clang à l'octet près (les `.leaves` ne diffèrent que par les fins de ligne) ; B023 partie20 avec l'exe Docker identique sur 22 252 valeurs, premier écart VOICE.AFS à 21238 comme B012. Le banc compile par Docker par défaut ; la compilation par Wine est retirée du banc (son kit, son image, `make_kit.py`) et `build.py --clean-cross --yes` (B025) a libéré 20,7 Go dans `cross/` et deux anciennes images. Deux fautes du banc trouvées en route et corrigées : une passe avec un autre state.txt réécrivait les mesures de démarrage de l'enregistrement (B005-B011), et l'élagage du disque supprimait les dossiers propres du banc (`measured/`, `newgame5/`) comme de vieux tests (B020). Reste noté : sur les planches de B023, l'aperçu animé du menu « Combats d'arènes » (vsync 18847) manque dans le portage ; connu depuis l'émulation de l'IOP et de l'IPU du banc, à ajouter à la remontée automatique (règle 5) quand on le traitera.
  - Banc indépendant (1er janv. 2027, 3h) : le banc n'utilise plus rien du PC en dehors de Python, Docker, Git et `pactl` (seulement signalés par `deps.py`, jamais installés). Proton (GE-Proton11-12) et umu-launcher 1.4.4 fixés et téléchargés par le banc dans `runtime/` (`runtime.py`, vérifiés par SHA-256) ; préfixe Wine propre au banc (`runtime/prefix`, chaque jeu dans `drive_c/Games/<clé>`) ; réglages de toutes les passes globaux, les mêmes pour tous les portages (`GLOBAL_ENV` : `GAMEID=umu-5`, `WINEDEBUG=-all`, `LC_ALL=` vide, `UMU_RUNTIME_UPDATE=0`, repris une fois de la fiche Lutris du jeu) : rien de Proton dans le fichier d'un jeu, plus de Lutris. Le disque du portage est lié à `[pcsx2] iso` et l'ELF tiré du disque à l'installation. Compilation : Docker seul (routes de la VM retirées de `build.py`, `--branch` passe par `docker_windows_build.py`, `arith_check.py` compilé dans l'image). PCSX2 : uniquement celui du banc (plus de repli sur l'AppImage du PC), ses réglages dans `pcsx2/config` (faits une fois depuis `~/.config/PCSX2`, lancé avec `XDG_CONFIG_HOME`). L'image Docker porte les licences et les sources exactes de ce qu'elle redistribue (`/opt/sources`, `SOURCES.txt`). `docker_windows_build.py` (compilation normale depuis n'importe quel dossier de sources, Linux) : B038, depuis rien en 312 s.
  - Cause de B037 (1er janv. 2027) : le pilote NVIDIA mis à jour sur le disque (620.85.02) sans redémarrage, le module chargé restant en 620.73.04 : tout contexte OpenGL refusé hors Flatpak (le Flatpak de Lutris avait encore son extension 620.73.04). B040-B042 : le test OpenGL du runtime Steam échoue aussi sur le système lui-même. `deps.py` le signale désormais (« redémarrer le PC »). Après redémarrage : non-régression partie20 sans Lutris à refaire (doit redonner identique sur 22 252 comme B023). Règle 5 : la vérification du pilote ajoutée à `deps.py`, lue à chaque lancement.
  - Briques fixées (1er janv. 2027, 3h40) : le runtime Steam d'umu fixé lui aussi (steamrt4 4.0.20261209.273066, SHA-256 du `SHA256SUMS` de Valve, posé par le banc dans la disposition d'umu : umu le trouve installé et ne télécharge plus rien). Réglages de PCSX2 propres au banc (`pcsx2_default.ini`, les mêmes pour tous, dossier du BIOS = `bios/` du banc, réécrits quand ce fichier change ; plus de copie depuis `~/.config/PCSX2`). Langue de la console propre au banc (`language.py`) : anglais par défaut, `--language fr` pour un nouvel enregistrement ; chaque enregistrement garde la sienne (`records/NOM/language.txt`), les enregistrements d'avant ce jour sont en français ; le banc écrit les 5 bits de langue du NVM (bloc 0x2B0, octet 0x11) lu par PCSX2 et par l'IOP du portage, et passe la langue au portage par `{language}` dans `[port.env]`. La manette virtuelle (uinput) vérifiée avec les autres dépendances (signalée seulement).
  - À faire plus tard (1er janv. 2027, validé) : un installeur simple pour le banc (installation et mise à jour faciles pour un autre utilisateur), aujourd'hui copié à la main dans `~/sc3-bench`.
  - Compilation par le moteur (1er janv. 2027, 3h45) : l'outil `docker-windows-build` est un outil du moteur (BozoEngine, `tools/docker-windows-build/` : Dockerfiles de l'image, outil, partie commune `inside.sh`, workflow `windows-build-image.yml` qui publie `ghcr.io/<propriétaire>/bozo-windows-build`), il ne connaît aucun jeu et vérifie l'image contre les versions que fixe le moteur (chaîne de compilation `tools/release/toolchain.sha256`, SDL3, ImGui, wyrmyon, PyPy). Le portage fournit sa recette (`scripts/docker_windows_build.sh` : fichiers du disque, options). Le banc n'a plus de script de compilation à lui (Dockerfiles, `cross_build.sh`, `docker_windows_build.py`, `bench-image.yml` retirés) : `build.py` appelle l'outil du moteur. FFmpeg : sa configuration est celle du kit commun de TheBozos (le moteur le dit), rien à changer.
  - À rappeler à Harry à son retour (validé) : ouvrir les PR. 1) Moteur, branche `build/docker-windows-build` : l'outil de compilation et l'image (Dockerfiles + workflow qui la publie automatiquement). 2) Portage : `scripts/docker_windows_build.sh` (la recette de SC3). 3) Rappel : la PR PyPy du moteur, déjà ouverte, avec son titre à vérifier.
  - Nuit du 1er janv. 2027 (validé par B052 et B053) : le banc sans Lutris ni VM, compilé par l'outil du moteur (`docker-windows-build`, image `ghcr.io/rogerbytes/bozo-windows-build:9695d0193277`, publiée par le workflow du fork ; compilation depuis rien en 6 min 34 s), joué avec le Proton, l'umu et le runtime Steam fixés du banc dans son propre préfixe, PCSX2 avec ses réglages du banc, langue française de partie20 lue dans `language.txt` : partie20 identique sur 22 293 valeurs du compteur (22 441 vsyncs), langue 2 des deux côtés, DISC DIFFERENCE VOICE.AFS 21238 inchangée, 12 planches (l'aperçu manquant du menu Combats d'arènes, vsync 18846, est le défaut connu). B053 : 504 s en tout (référence gardée, portage arrêté à la fin de la référence).
  - Corrections de la nuit : la référence PCSX2 s'arrête quand l'enregistrement est fini (PCSX2 se met en pause tout seul, 22 441 vsyncs pour 22 467 images enregistrées) et elle est gardée ensuite ; sans `--until`, le portage s'arrête à la fin de la référence (B052 : 52 520 images en 902 s avant la correction) ; la recette du portage pose `sc3_symbols.txt` à côté du programme (préfixe neuf, B047).
  - Tests faussés de la nuit : B045 à B051 lancés sans les `--port-env` de la passe (minutage de l'IOP absent : fausse régression à la vsync 149 dans B051). Commande complète de non-régression partie20, à reprendre telle quelle (sans `--until`) : `replay.py partie20 --port-follow --port-env PS2X_NO_NATIVE=libc,libm,sif,pad,cd,mc,snd,mpeg --port-env PS2X_BENCH_IOP=Z:/home/harry/sc3-bench/bios/SCPH-70004_BIOS_V12_PAL_200.BIN --port-env PS2X_BENCH_IOP_CDLOG=1 --port-env PS2X_BENCH_IOP_SIFLOG=1 --port-env PS2X_BENCH_IOP_SPULOG=1 --port-env PS2X_BENCH_IOP_DUMP=Z:/home/harry/sc3-bench/runs/sc3_pal/bench_iop/iopram.bin --port-env PS2X_CONSOLE_TIMING=1 --port-env PS2X_PCSX2_LIKE=1 --port-env PS2X_CYCLE_LOG=1 --port-env SC3_NO_LOGO_SKIP=1 --port-env SC3_BENCH_REAL_SOFDEC=1 --port-env PS2X_BENCH_IPU=1 --port-env PS2X_STALL_FIELDS=0 --port-env SC3_LANGUAGE=console`. Règle 5 : la commande gardée ici.
  - Outil du moteur générique (1er janv. 2027, midi) : `docker-windows-build` ne demande plus rien au portage (la recette `scripts/docker_windows_build.sh` retirée, sa branche supprimée). `port_build.py` trouve tout seul : le disque extrait, son programme de démarrage lu dans `SYSTEM.CNF`, les variables que le portage déclare dans ses fichiers CMake (`<X>_ELF` reçoit le programme, `<X>_HOST_TOOLS` les outils du moteur, `<X>_GUI_SUBSYSTEM` ON, le reste les valeurs par défaut du portage), ses cibles de paquets, puis le dossier du jeu (programmes, paquets, carte des symboles, programme du disque, `built_from.ini`). B055 : depuis rien en 5 min 37 s. B056 : partie20 identique sur 22 293 valeurs (22 441 vsyncs), langue 2 des deux côtés, VOICE.AFS 21238 inchangée, 12 planches. Une seule PR : celle du moteur.
  - Feuille de route, ajouté le 1er janv. 2027 (validé) : comparaison automatique « avec les modèles du banc » contre « sans » (le modèle IOP et le modèle IPU, les deux seuls composants émulés). Avec les modèles, le portage est au plus près de la console ; sans, c'est le moteur tel que les joueurs l'ont ; l'écart entre les deux est ce que le moteur doit encore corriger pour les joueurs. Passée de temps en temps, automatiquement (par exemple après chaque correction du moteur), pour suivre cet écart. À faire après les points en cours de la feuille de route.
  - Chantier après la clôture de l'outil de compilation (validé le 1er janv. 2027) : ranger le fork de PCSX2 du banc (nos ajouts dans leurs propres fichiers, des prises d'une ligne à notre nom dans le code de PCSX2, pour limiter les conflits), puis un workflow qui réapplique nos ajouts sur chaque nouvelle version de PCSX2 et publie une release automatiquement ; le banc garde une release fixée, changée seulement par décision, avec une non-régression. À faire avant le point 2 (le compteur rand).
  - Feuille de route, ajouté le 1er janv. 2027 (validé) : le banc, une fois terminé, sert aussi à essayer des corrections. (1) Travailler sur les dossiers locaux du moteur et du portage (modifications non commitées comprises), en plus des branches poussées. (2) Des allers-retours rapides : compilation incrémentale (le dossier de compilation gardé), test repartant d'un point de sauvegarde proche de l'endroit étudié et arrêté au premier écart. (3) Comparer plusieurs versions d'une correction (A, B, C…) : laquelle rapproche le plus de PCSX2, et si l'une casse autre chose ailleurs. (4) Retrouver le commit qui a introduit un écart en testant l'historique Git commit par commit (bisect), sans rien faire à la main. À faire après les points en cours de la feuille de route.
  - Outil du moteur, version finale (1er janv. 2027, 13h45) : aucune version écrite dans les Dockerfiles, `pins.py` les lit dans le moteur (`tools/release/toolchain.sha256`, `runtime/CMakeLists.txt`, `cmake/build_python.cmake`) et en fait l'étiquette de l'image ; le workflow se relance quand un de ces fichiers change. Réglages du portage trouvés par leur nom ou, sinon, par leur type et leur description ; `--cmake-arg` pour le reste. B057 : image `e70d6e0e2c91` téléchargée (pas reconstruite), compilation en 6 min. B058 : partie20 identique sur 22 293 valeurs (22 441 vsyncs), langue 2 des deux côtés, VOICE.AFS 21 238 inchangée, 12 planches. M1 terminé ; suite : M2 (rangement du fork de PCSX2), puis A1 (le compteur rand).
  - Plan de travail de M2, rangement du PCSX2 du banc (validé avec Harry le 1er janv. 2027) :
    - État de départ : le dépôt `RogerBytes/pcsx2-bench` (branche `bench-pine`) est une copie à plat de PCSX2 (le commit de PCSX2 `fd9d310`, 31/08/2026) avec nos ajouts mélangés : environ 1 400 lignes dans 27 fichiers de PCSX2, un seul fichier à nous (`BenchDmaDigest.h`) ; les plus gros : les commandes PINE du banc (`PINE.cpp`, 500 lignes) et le recompilateur de l'EE (`iR5900.cpp`, 300 lignes).
    - Même dépôt (pas de nouveau fork : GitHub coupe les workflows des forks), nouvelle branche `master` construite sur le vrai historique de PCSX2, nos ajouts par-dessus en commits séparés. `bench-pine` gardée telle quelle (et ses releases), le banc s'en sert jusqu'à la validation ; ensuite `master` devient la branche principale, `bench-pine` reste en archive.
    - Rangement : tout notre code dans `pcsx2/Bench/` ; dans le code de PCSX2, seulement des prises d'une ligne à notre nom (`BOZO_BENCH_…`). Moins de prises : se servir de ce que PCSX2 a déjà (points d'arrêt sur la mémoire, ses journaux, une seule prise dans `PINE.cpp` pour nos commandes), relever une fois par image ce qui peut l'être (une prise à la synchronisation verticale), une prise seulement là où l'instant exact compte (lectures du disque, paquets SIF, réponses de l'IOP). Estimation : une dizaine de prises au lieu de 27 fichiers touchés ; le vrai compte après examen du code, en commençant par le recompilateur (le point délicat).
    - Workflows : ceux de PCSX2 retirés de notre branche (seule la compilation Linux du banc reste) ; un workflow qui, chaque semaine, regarde s'il y a une nouvelle version stable de PCSX2, y repose nos ajouts, compile l'AppImage et publie une release ; en cas de conflit, il s'arrête et ouvre un ticket qui dit lequel.
    - Le banc : une release fixée (plus « la dernière publiée ») ; une commande pour lister les versions disponibles et en choisir une, avec une non-régression lancée avant de l'adopter ; plus tard, un menu dans l'interface ImGui (C8).
    - Vérification en deux temps : (1) le rangement seul, sur la même version de PCSX2 qu'aujourd'hui (`fd9d310`) : la référence de partie20 refaite doit être strictement identique (mêmes journaux, mêmes valeurs) ; (2) ensuite seulement, le passage à la dernière version stable de PCSX2, décidé, avec sa non-régression (un écart viendrait alors de PCSX2, pas du rangement).
  - M2, rangement fait (1er janv. 2027, 14h30) :
    - Branche `master` de `RogerBytes/pcsx2-bench` : le vrai historique de PCSX2 jusqu'à sa version stable v2.8.2 (c'est le commit `fd9d310` d'avant), puis deux commits à nous : les workflows, et le code du banc. `bench-pine` n'est pas touchée.
    - Tout le code du banc est dans `pcsx2/Bench/` (commandes PINE, journal d'événements, DMA, surveillances et trace du recompilateur, pas à pas et « jusqu'à »). Dans les fichiers de PCSX2 il ne reste que des appels d'une ligne, `BOZO_BENCH(...)` (une quarantaine, plus les `#include` et deux lignes dans `CMakeLists.txt` et `Breakpoints.h`) : 74 lignes ajoutées dans 25 fichiers de PCSX2, au lieu de 1 425. Il y a plus de prises que la dizaine estimée : les remplacer par les journaux de PCSX2 aurait changé les lignes que le banc lit, donc le résultat ; chaque prise reste une ligne, facile à reposer.
    - Workflows : seule la compilation de l'AppImage Linux reste ; chaque build de `master` (ou d'une branche `stable/…`) publie sa release `bench-<version de PCSX2>-<commit>`, jamais marquée « dernière ». Chaque semaine, un workflow regarde la dernière version stable de PCSX2 (numéro mineur pair : v2.8.x ; les impairs, v2.9.x, sont ses versions de développement), repose nos commits dessus dans une branche `stable/<version>`, compile et publie ; en cas de conflit il ouvre un ticket avec la liste des fichiers. `master` n'est changée qu'à la main.
    - Le banc : `pcsx2_version.txt` nomme la release utilisée (aujourd'hui encore `bench-4dd485507`, celle de `bench-pine`) ; `fetch_pcsx2.py --list` liste les releases, `--use TAG` en prend une et la fixe ; `--pcsx2-version TAG` de `replay.py` pour un seul test. Le banc ne prend plus jamais la dernière release tout seul.
    - Une release de trop, `bench-v2.9.0-74a1f4f40` (premier essai, mauvaise version détectée), est à supprimer à la main sur GitHub.
    - B059 : partie20 complète avec le PCSX2 rangé (`bench-v2.8.2-1c67fa0ce`), même version de PCSX2 qu'avant : la référence refaite doit être identique à l'ancienne.
    - Ajouté à la feuille de route (validé avec Harry) : M2a, les prises reposées automatiquement par repères (les conflits de base réglés sans intervention) ; M2b, une compilation d'alerte chaque semaine sur le développement de PCSX2 (une fonction interne changée vue avant la version stable ; une casse ne se répare pas toute seule).
    - Ajouté aussi (validé avec Harry) : M2c, la passe complète (obligatoire après chaque correction, elle recrée les points de sauvegarde) rendue plus rapide : portage en vitesse libre, PCSX2 plus rapide pour la référence, exécutions en parallèle. On ne peut pas sauter la passe : la suite dépend du nouveau code, même si l'état est identique à un moment. Puis le point 4 de M2c : les relances d'une recherche de cause repartent du point de sauvegarde le plus proche (point validé plus tôt et laissé de côté, à vérifier dans toute la remontée automatique).
    - B059 (PCSX2 rangé, même version v2.8.2) : identique sur 22 293 valeurs (22 441 vsyncs), référence de 22 441 vsyncs comme avant, langue 2 des deux côtés, VOICE.AFS 21 238 inchangée, les 12 planches aux mêmes pourcentages que B058 (20,5 % à 0,0 %). Le rangement ne change rien. Le banc est maintenant fixé sur `bench-v2.8.2-1c67fa0ce`.
    - Trouvé en comparant B059 à B058 : les sauvegardes d'état de PCSX2 dans la référence tombaient à 2000 ou 2001 (20 000 ou 20 001) selon le moment où le banc regardait ; les comparaisons de mémoire de l'IOP et du son faites à ces moments changeaient donc d'un passage à l'autre (déjà le cas avant M2). Corrigé : le banc s'arrête quelques vsyncs avant et avance une par une jusqu'à la vsync exacte. Le nettoyage du disque garde aussi maintenant les références des deux autres versions de PCSX2 les plus récentes (B059 avait supprimé celle de l'ancienne). B060 : partie20 avec la version fixée et les sauvegardes à la vsync exacte.
    - `master` est la branche principale de pcsx2-bench (changée par Harry) ; le workflow hebdomadaire lancé à la main : « master sur v2.8.2, dernière stable v2.8.2, rien à faire ».
    - M2a fait : `pcsx2/Bench/hooks.json` liste les 68 prises (fichier, lignes de PCSX2 qui les précèdent comme repère, lignes remplacées le cas échéant) ; `pcsx2/Bench/apply_hooks.py` les repose sur une autre version de PCSX2 en cherchant ces repères par leur texte (lignes vides et indentation ignorées ; si un repère a changé, les lignes les plus proches de la prise, à condition qu'elles ne soient qu'à un endroit). Vérifié : posées toutes les 68 sur le développement de PCSX2 du 31/12 (4 mois et 218 fichiers changés depuis v2.8.2), là où git s'arrêtait sur des conflits (ses workflows). À chaque build de `master`, une vérification (« Hooks list ») s'assure que `hooks.json` redonne exactement nos fichiers à partir de v2.8.2. Le workflow hebdomadaire passe maintenant par là au lieu de git ; ticket seulement pour une prise dont le repère a disparu.
    - M2b : le même workflow pose aussi le banc chaque semaine sur le développement de PCSX2 (branche `dev-check`) et le compile, sans release ; un échec ouvre un ticket. Premier exemple trouvé en le préparant : le développement de PCSX2 a supprimé `MEMCHECK_LOG` ; notre code utilise maintenant sa propre valeur (0x01, la même), il compile sur les deux. Première compilation `dev-check` en cours.
    - B060 (version fixée, sauvegardes à la vsync exacte) : la référence s'arrête à 22 398 vsyncs au lieu de 22 441, première différence à la vsync 19 298 (écran). Cause trouvée dans le PCSX2 du banc : après chaque arrêt du pas à pas, le banc relisait la manette par la fonction de PCSX2 qui fait aussi avancer d'une image l'enregistrement des manettes. Chaque arrêt (sauvegarde d'état, image) faisait donc sauter une image de l'enregistrement : 26 dans B059 (22 467 − 22 441), 69 dans B060 (plus d'arrêts pour viser la vsync exacte). La référence dépendait ainsi du nombre d'arrêts du banc, et la partie rejouée n'était pas exactement celle enregistrée (défaut déjà présent avant M2). Corrigé dans `pcsx2/Bench/BenchVM.cpp` : la manette est relue sans faire avancer l'enregistrement. B061 : partie20 avec cette correction (`bench-v2.8.2-380427ff9`) ; la référence doit aller jusqu'au bout de l'enregistrement.
    - Première compilation `dev-check` : échec, mais pas à cause de notre code. Le workflow remplaçait tout le dossier `.github` par le nôtre, donc le développement de PCSX2 était compilé avec les scripts de dépendances de v2.8.2 (shaderc trop ancien). Corrigé : seuls les workflows de PCSX2 sont remplacés, ses étapes de compilation et ses scripts de dépendances sont gardés. Le ticket ouvert automatiquement a bien marché ; relance en cours.
    - B061 (`bench-v2.8.2-380427ff9`, l'enregistrement n'avance plus pendant les arrêts du banc) : la référence va jusqu'à la vsync 22 465 (enregistrement de 22 467 images ; avant : 22 441, et 22 398 dans B060). PCSX2 rejoue donc maintenant toute la partie enregistrée. Mais le portage s'écartait dès la vsync 3 355 : la mesure de la première vsync du portage (`boot_phase.txt`) avait été refaite par B060 sur un passage qui différait pour une autre raison, puis reprise par B061 (1 315 406 → 1 878 606 → 406 094 : exactement ce qui s'était passé le 31/12 avec B005-B008). Valeurs de B052-B059 remises à la main (1 315 406, et l'horloge 406 646 191 / 6 430).
    - Corrigé dans le banc : la première vsync mesurée pendant un test n'est plus qu'une proposition (`boot_phase.proposed.txt`), jamais reprise par le test suivant : la même valeur de départ donnait 233 860 cycles à un passage, 2 269 572 au suivant, la mesure ne tient pas.
    - B062 (même PCSX2, valeurs de départ remises) : la référence complète (22 465 vsyncs) et le portage identiques jusqu'à la vsync 19 355 (écran 8 d'un côté, b de l'autre), l'état du hasard du jeu identique à toutes les sauvegardes jusqu'à 18 000. Avec la partie rejouée en entier, l'écart connu de A1 (le compteur du hasard entre les vsyncs 18 000 et 20 000) se voit maintenant comme une différence d'écran à 19 355 ; avant, les images sautées de l'enregistrement décalaient les appuis, et l'écart n'apparaissait qu'à VOICE.AFS 21 238. C'est la nouvelle base de non-régression de partie20 : identique jusqu'à 19 355.
    - M2 terminé : le banc est fixé sur `bench-v2.8.2-380427ff9`.
    - M2b terminé : la compilation d'alerte passe sur le développement de PCSX2 du 31/12 (`dev-check`, les 68 prises posées, notre code compilé). Deux corrections du workflow pour y arriver : les scripts de dépendances de la version visée (gardés dans `.bench-ci/scripts`), et rien de poussé dans `.github/workflows` (GitHub le refuse au jeton du workflow). Le ticket d'alerte n°2, ouvert automatiquement lors du premier échec, est fermé. M2, M2a, M2b : terminés ; suite : M2c.
    - M2c, mesures (B063, B064, partie20 jusqu'à 5 000) : le portage fait 50 à 53 trames par seconde, sans bridage (occupé tout le temps, ~19 ms par trame). Ligne PORT TIME ajoutée au rapport : l'IOP émulé 38 %, le reste 62 %. Le profil du moteur (PS2X_PROFILE_SECONDS) : le fil qui dessine attend 90 % du temps (le dessin ne coûte presque rien) ; dans le fil du jeu, la boucle de l'IOP seule 22 % (elle décodait l'instruction à chaque pas pour chercher la boucle d'attente), l'écriture des journaux 5 %, le décodage vidéo du banc 3,4 %, les allocations 2,5 %. Corrigé : la recherche de la boucle d'attente seulement quand le processeur revient où il était deux instructions avant (B065). Décidé avec Harry : un cache des instructions décodées de l'IOP (M2c, cette nuit) ; un vrai recompilateur de l'IOP noté en attente (M2e) ; l'IOP sur un fil parallèle écarté (exactitude).
    - M2c, suite (mesures justes) : la mesure détaillée de l'IOP (PS2X_BENCH_IOP_PROFILE=1, allumée pour PORT TIME) chronométrait chaque instruction et ralentissait le portage (B063-B065 ; les « 22 % » de la boucle de l'IOP venaient surtout d'elle) ; mode `light` ajouté au moteur (le temps dans l'IOP seulement), utilisé par le banc ; la correction de la boucle d'attente retirée (jamais testée : le mode détaillé passe par une autre boucle). B066, base juste : 358 s de portage pour partie20, l'IOP 24 %, le reste 76 %. Profil léger (B068) : l'IOP 24 %, le noyau et le répartiteur du moteur 17 %, le code du jeu 14 %, divers 12 %, l'IPU du banc 9 %, les journaux 8 %, les allocations 4 %, les tables triées 3 % : pas de gros morceau ; le recompilateur de l'IOP (M2e) gagnerait au plus 24 %.
    - B069 (les lignes du banc écrites toutes les 50 trames avec celles de l'IOP) : 353 s (−1,5 %). B070 (`Kernel::best()` : le fil en cours cherché une fois au lieu de trois) : 334 s (−5 %). Les deux identiques jusqu'à 19 355. En tout −7 %. Le vrai gain de temps : plusieurs tests en parallèle (M2c point 3), qui demande d'abord des dossiers propres à chaque test dans `replay.py` (les tests d'un même enregistrement écrivent dans `follow/<enregistrement>`, `measured/<enregistrement>`…).
    - Défaut noté : des compteurs du rapport pris après l'arrêt du portage (recherches du lecteur, événements d'un seul côté) changent d'un passage à l'autre selon l'instant de l'arrêt : à couper à la limite comparée (règle 4).
    - Plusieurs tests à la fois (M2c point 3) : la file lance jusqu'à 3 tests `replay.py` ensemble (`BENCH_TEST`, `BENCH_SLOT`) ; chacun son dossier `follow/<enregistrement>/<test>` (les 4 derniers gardés) ; PCSX2 et l'installation du jeu pris par un test à la fois (`bench_lock.py` : un test qui doit faire la référence attend, puis la trouve faite ; une recompilation attend qu'aucun portage ne tourne) ; `queue/stop` avec un nom de test n'arrête que celui-là ; la file se relance seule quand elle est mise à jour. B072 : le second portage lancé dans le préfixe Wine où tournait le premier n'a jamais démarré : chaque emplacement de la file a maintenant son préfixe (`runtime/prefix-<n>`, copie faite une fois, sans les jeux, qui tournent depuis le préfixe du banc).
    - B073 et B074 (partie20 complète, lancés ensemble) : tous deux identiques jusqu'à 19 355, chacun ses planches dans son dossier ; finis en 11 min 18 s pour les deux (678 s et 596 s), au lieu d'environ 19 min l'un après l'autre (564 s chacun) ; chaque portage un peu plus lent à deux (383 s au lieu de 340 s).
    - État au 1er janv. 2027, 20h : M2, M2a, M2b terminés ; M2c à 90 % (reste le point 4 : les relances d'une recherche depuis le point de sauvegarde le plus proche) ; M2d à faire (rangement de `replay.py`, compteurs coupés à la limite comparée). Interrompu pour les réponses du mainteneur aux deux PR du moteur (#479 docker-windows-build, #467 PyPy) : petites corrections demandées, à faire avant de répondre.
    - PR du moteur, corrections faites et réponses publiées par Harry (1er janv. 2027, soir). #467 (PyPy) : un Python nommé explicitement gagne, téléchargement annoncé (NOTICE), tests ajoutés (empreinte refusée, repli sur curl via `BOZO_PYPY_FETCH=curl`, faux PyPy compilé pour tourner aussi sous Windows, mêmes octets entre PyPy et CPython). #479 (image Docker) : GCC et binutils vérifiés par les SHA-256 de MSYS2 (`sources.sha256`), mingw-w64 par commit complet, Debian par empreinte et ses paquets par snapshot.debian.org, lignes ajoutées automatiquement par un commit lors d'un push (`pins.py --sources --write`), image tirée par empreinte si `digests.txt` la donne, vérification de PR qui reconstruit les images (elle a trouvé le bzip2 manquant), noms du disque contrôlés ; demandé en tête de réponse : rendre le paquet ghcr public. Après fusion et passage en public : le banc sur `ghcr.io/thebozos`.
    - M2c, polissage de la vitesse (1er janv. 2027, soir). Moteur d'abord mis à jour avec TheBozos 0.7.131 (34 commits ; `texture_replace` gardé dans sa version du banc, a6e146b5). Corrections, toutes dans le moteur ou le banc : les lignes du portage écrites directement dans `port.log` (`PS2X_LOG_DIRECT=1`, sans tuyau ni fil de lecture) ; le profil léger de l'IOP par le TSC (plus deux lectures d'horloge par passage de l'IOP, un appel système sous Wine) ; les lignes SIF « IOP->EE » seulement avec `PS2X_BENCH_IOP_SIFLOG=2` (lues par aucune comparaison, 8 % du journal) ; la ligne d'interruption de l'IOP lue en place ; la conversion de couleurs de l'IPU par tables (vérifiée sur les 16,7 M d'entrées) et les cadres de ses coroutines réutilisés ; le noyau EE : la prochaine échéance et sa clé tenues à jour, le nœud d'une échéance réutilisé, le fil en cours retrouvé une fois par changement ; `profileIo` : le dernier site compté sans recherche. Côté Python (`replay.py`) : `port.log` et les événements de PCSX2 lus une fois par test (`cached_lines`) ; les expressions régulières écartées sans moteur quand la ligne n'a pas leur texte fixe (même réponse vérifiée sur 7,6 M de cas) ; le son lu une fois, les décalages exacts trouvés par une recherche d'octets (même réponse sur 3 000 cas tirés au hasard) ; la fenêtre de PCSX2 autour de l'écart gardée et rendue pour la même fenêtre (`window_cache`, 3 gardées). Écarté : le recompilateur de l'IOP (M2e abandonné), les options de compilation (déjà -O3 ; le reste risquait les calculs flottants).
    - B075/B075b (faux départs : une option oubliée, puis la commande sans les réglages habituels du banc : écart à 149, la « RÉGRESSION » du rapport n'en était pas une) ; B076 (compilation Windows ratée, `<x86intrin.h>` corrigé). B076b : passe du portage 299 s (334 s en B070), rapport identique à B073 (hors compteurs DRIVE, défaut connu). B077 : 535 s au lieu de 625 s (tous deux sous profileur). B078 (sans profileur, la fenêtre de PCSX2 rendue par le cache) : test entier 397 s dont 36 s de compilation, contre 564 s en B070 (−30 %) ; passe du portage 283 s (358 s en B066, −21 %) ; premier écart toujours à la vsync 19 355, rapport identique à B077. Lancés ensuite : B079a et B079b ensemble, pour le débit en parallèle. Reste pour M2c : le point 4 (relances d'une recherche de cause depuis le point de sauvegarde le plus proche).
    - B079a et B079b (partie20 deux fois ensemble, version finale) : finis en 348 s et 346 s, les deux en 5 min 48 s au lieu de 11 min 18 s (B073/B074), soit environ 3,4 fois plus de tests à l'heure qu'avec un test à la fois cet après-midi (593 s chacun) ; tous deux identiques à B078 (écart à 19 355, fenêtre de PCSX2 rendue par le cache). Une différence trouvée dans leurs réglages : `PS2X_PAD_RPC_TIMES` absent, parce que les appels de manette du démarrage se lisaient dans les trois derniers journaux de passe « timing », qui partent maintenant d'un état (sans démarrage) ; les appels gardés dans `runs/<jeu>/port_pad_calls.txt` (règle 1 : mesurés, gardés, pas retapés). Sans effet sur ce résultat (identique), mais réglage variable d'un test à l'autre : corrigé.
    - M2c point 4 (les passes de la remontée depuis l'état le plus proche) : vérifié partout. Repartaient déjà d'un état depuis le 30/12 : la chaîne de la cause (`-cause-`), la trace, la passe « timing », les planches. Corrigés (ils partaient de l'allumage) : les écritures du scratchpad (`--spr-writes`) et les registres aux écritures (`--store-regs`), qui ne regardent qu'une image, et la passe du portage de la recherche d'état (`--state-search`), depuis l'état le plus proche avant la première vsync demandée (paramètre `state_before` de `port_replay_run`). Laissés depuis l'allumage exprès : `--cause-when` (il compare tout l'historique des écritures), les essais des causes connues et le second passage d'autostate (ils changent un réglage dès le démarrage), les vérifications d'état (`port_state_check`, comparaison avec la passe complète). B080 (partie20 avec `--state-search`) : rapport identique à B078 (un compteur de lignes non appariées du journal 35 326 / 35 262, pris après l'arrêt du portage, comme ceux du disque : M2d) ; la recherche d'état a tourné (l'état de l'IOP apart dès la vsync 2001) ; sa passe du portage est partie de l'allumage, aucun état du suivi n'existant avant la vsync 2000 (les états sont gardés près de la fin) : le comportement attendu. M2c terminé.
    - 2 janv. 2027, nuit. Moteur mis à jour avec TheBozos (les PR #479 et #467 fusionnées : merge 99d2c979, les fichiers de l'outil et de PyPy pris dans leur version fusionnée). L'outil fusionné a une autre étiquette d'image (le LABEL ajouté) : l'image a été refaite une fois sur le PC (B082, 40 min dont la compilation de GCC), en attendant l'image publique de TheBozos (rappel le 2 janv. à midi pour passer le registre du banc dessus).
    - M2d fait. `replay.py` (7 962 lignes) découpé en parties, code déplacé à l'identique (vérifié fonction par fonction sur l'arbre du code : seules `step_done`, qui regarde aussi les parties, et les huit réglages changés en cours de test, lus dans `replay_common`, diffèrent) : `replay_common.py`, `replay_port.py`, `replay_timing.py`, `replay_cause.py`, `replay_compare.py`, `replay_pcsx2.py`, `replay_follow.py` ; `replay.py` garde la ligne de commande. Les dossiers propres à chaque test étaient déjà faits (M2c point 3). B082 (partie20 complète) : rapport identique ligne à ligne à B078, hormis les compteurs pris après l'arrêt du portage.
    - M2d, compteurs : le journal (événements d'un seul côté) et le lecteur (recherches et secteurs appariés) sont maintenant coupés des deux côtés à la limite comparée (la vsync de PCSX2 et la vblank du portage au même moment), plus à l'arrêt du portage. B083a et B083b (lancés ensemble, portages arrêtés à 19 409 et 19 327 trames) : rapports identiques, compteurs compris ; seuls restent la durée, la longueur de la passe du portage et le nombre de fois où la cause connue a été vue. Nouveau, visible grâce à la coupe : l'ordre 0x80000000 de l'IOP, envoyé une fois par PCSX2 (vsync 449), jamais par le portage avant la limite.
    - M3 fait. Chaque test écrit aussi son résultat pour un programme (`bench_result.py`) : `queue/<test>.json` et `result.json` dans son dossier (valide ou non, première différence, causes, lignes du rapport par rubrique, images des planches) ; le rapport texte reste la référence. Serveur MCP du banc (`mcp_bench.py`, bibliothèque standard seule) : état de la file, règles, derniers tests, résultat et images d'un test, sortie en cours, ajout d'un test à la file (seulement les outils du banc), arrêt. Vérifié avec B083a (JSON : valide, première différence à 19 355, 12 images) et localement (requêtes MCP, commande refusée hors des outils du banc, image refusée hors de `runs/`). Pour l'utiliser : ajouter `{"mcpServers": {"bozo-bench": {"command": "python3", "args": ["/home/harry/sc3-bench/mcp_bench.py"]}}}` à la configuration du client MCP (Claude pour ordinateur).
    - Règle 5 : rien (les comparaisons faites à la main entre B078, B082 et B083 sont celles que fait déjà la non-régression du banc ; le résultat JSON permet maintenant de les faire par programme).
    - A1 / B1 (lecteur), 2 janv. 2027. Vu dans B083 (`DRIVE timeline`) : PCSX2 espace ses secteurs lus d'avance de 15 847 cycles de l'IOP les deux premières fois, puis de 15 849 ; le banc toujours de 15 847. Sa documentation (les événements de l'IOP testés à la fin d'un bloc de code, chacun repartant de ce moment) a donné une règle à l'essai, `PS2X_CD_EVENTS_AT_BLOCKS` (IOP du banc : les événements du lecteur seulement à la fin d'un bloc, comptés de là). B084 (`--trial`, partie20 complète) : le banc passe à +2 dès le premier secteur (PCSX2 : +0, +0, puis +2), les secteurs remis s'éloignent (−19 cycles au 7e contre −5), la pose des compteurs de la graine aussi (+584 120 contre +565 688) ; première différence inchangée (19 355). Pas gardée (reste éteinte, dans `TRIAL_RULES`).
    - Règle 5 : rien (la comparaison du lecteur est déjà faite par `DRIVE timeline` à chaque test).
    - A5 (aperçu du menu Combats d'arènes), 2 janv. 2027. Sur les planches de B083 (010, vsync 18 867), PCSX2 montre le film d'aperçu dans la page de droite, le portage une page vide. Règle 5 : le banc nomme maintenant chaque entrée des archives AFS du disque (`MOVIE.AFS/12`…), pour qu'un film jamais lu, lu en retard ou arrêté soit signalé comme un fichier à part, et liste tout fichier lu un nombre de fois différent, avec ses premières et dernières lectures des deux côtés. B085, B086 : aucun fichier jamais lu, en retard ou arrêté ; seuls `MOVIE.AFS/0` (3 264 lectures contre 3 224, vsyncs 335 à 18 182 des deux côtés) et `MOVIE.AFS/4` (284 contre 280, 1 202 à 3 192) sont lus un nombre de fois différent, sur la même durée. L'aperçu ne vient pas de `MOVIE.AFS` (rien n'y est lu après 18 182 des deux côtés) : ses données sont lues de la même façon des deux côtés ; l'écart est dans l'image (avec le Sofdec du jeu, `SC3_BENCH_REAL_SOFDEC=1`, la texture du film n'est pas dessinée par le rendu du portage), pas dans la logique du jeu.
    - A1 : B087 lance la remontée automatique depuis le mot d'écran (`--cause 4f3808@19272`), qui diffère à 19 355 (PCSX2 écran 8, le portage b, même compteur).
    - Règle 5 : noms des entrées AFS et liste des fichiers lus différemment, ajoutés à la comparaison des fichiers du disque.
    - B087 (`--cause 4f3808@19272` avec `--port-follow`) : test perdu. Dans le suivi, `--cause` ne faisait que couper la passe avant l'écart (jusqu'à 19 274), sans rien remonter. Corrigé dans le banc : un `--cause` donné à la main avec `--port-follow` est refusé avec un message (le suivi remonte seul son premier écart), et les étapes que la remontée du suivi met dans la file portent maintenant `--chain-origin`, pour ne pas être prises pour un `--cause` donné à la main.
    - B088 (`--trace-memory`, la remontée par les mémoires forcée) : les mémoires ne sont pas appariées au bon moment (3 575 503 mots à part dès la première trame de la fenêtre, trame 2 318 de la passe reprise à la vblank 19 200), la chaîne s'arrête aussitôt sur un mot flottant. Le garde-fou du banc (« memories not paired; the timing traced ») est donc juste : quand les trames du portage et les trames de PCSX2 ne se correspondent pas une pour une, la remontée par les mémoires doit apparier par trames de l'écran (vblank du portage contre vsync de PCSX2), pas par trames du jeu. C'est la suite de B5 (remontée jusqu'au composant), à faire pour A1.
    - Règle 5 : le refus de `--cause` dans le suivi.
    - B089 (remontée du suivi, mémoires appariées par trames de l'écran) : même fenêtre qu'avant (trames 2 318 à 2 379 du portage, vsyncs 19 295 à 19 356), toujours 3,5 millions de mots à part. Lu dans les deux mémoires : le compteur du jeu y vaut 19 148 dans PCSX2 et 19 147 dans le portage (une trame d'écart). Corrigé dans le banc : les deux mémoires sont maintenant alignées sur le compteur du jeu, mesuré à la première trame de la fenêtre (B090 : « PCSX2's paired with the port's frame +1, the counter 19148 on both sides »).
    - Trouvé en lisant ces mémoires : dans PCSX2, le mot d'écran (0x4f3808) vaut 8 au début de chaque vsync de la fenêtre (compteurs 19 148, 19 149…), alors que la référence de PCSX2, lue à un autre moment de la trame, donne b jusqu'au compteur 19 209, comme le portage (b à chaque vblank de 19 200 à 19 268). Le jeu change donc ce mot pendant sa trame (8 puis b). La première différence d'A1 (19 355 : PCSX2 8, le portage b, même compteur) vient du moment de la trame où chaque côté est lu : dans PCSX2, le travail du jeu pour cette trame n'est pas fini à la vblank ; dans le portage, si (la dérive mesurée par STEPS : le portage plus rapide, −0,10 trame). La suite d'A1 est donc le temps de l'EE (B3), pas une valeur calculée autrement.
    - B090 : la chaîne part de 0x46c900 (le premier mot à part dans l'ordre des adresses), copie lue par 0x1041ac, et s'arrête. Une large zone (de 13 à 28 Mo) diffère dès le début de la fenêtre (tampons que le rendu du portage ne remplit pas comme PCSX2) : le premier mot par adresse n'est pas le bon point de départ. À faire (B5) : partir du mot qui change le plus tôt dans la fenêtre, et laisser de côté les zones à part depuis le début.
    - Règle 5 : l'alignement des mémoires sur le compteur du jeu.
    - B091 (la chaîne part du premier mot nouvellement à part dans la fenêtre) : 3 575 321 mots à part dès la première trame comparée, puis 8 292 de plus dès la trame suivante (0x4719e0, des pointeurs d'une liste du jeu, déjà vus à part à 19 350). Ces mémoires changent à chaque trame par milliers de mots : aucun mot n'y est « le premier ». La remontée par la mémoire ne peut pas trouver la cause d'un écart de moment dans la trame ; c'est le rôle de la remontée du temps (TIMING, STEPS). Le garde-fou reste : les mots à part dès le début de la fenêtre sont dits, la chaîne part du premier mot nouveau. Défaut noté : la fenêtre de la chaîne (30 trames avant le mot) commence avant les mémoires de PCSX2 faites pour la remontée du suivi (« not apart in this pass ») ; à corriger si la chaîne par la mémoire resert.
    - État d'A1 : la première différence vient du temps de l'EE dans la trame (B3). Prochaine étape : mesurer, trame par trame autour de 19 355, à quel moment de la trame le jeu écrit le mot d'écran des deux côtés (PCSX2 : avant ou après sa vsync), et rapprocher le temps de l'EE du portage de celui de PCSX2.
    - Règle 5 : rien de plus (le départ par le premier mot nouveau est dans le banc).
    - B092, B093 (trace du temps rangée vsync par vsync, comparée par sortes d'événements, et le mot d'écran tracé aussi) : l'ancien « premier événement à part » (une écriture de PCSX2 contre une vblank du portage) venait du rangement du fichier, corrigé. Sur le mot d'écran 0x4f3808, aucune écriture des deux côtés entre les vsyncs 19 349 et 19 357. À chaque vsync, le portage active deux fois la cause 2 (`on 2`, la seconde ~20 000 cycles après), PCSX2 une fois ; et PCSX2 note ses interruptions retenues et prises (`intc held`, `intc taken`), que le portage ne note pas. Ces deux sortes, notées d'un seul côté, sont maintenant laissées hors de la comparaison (gardées dans `timing.txt`). B094 vérifie ce qui reste.
    - Règle 5 : la trace du temps du mot d'écran et le rangement de `timing.txt`.
    - B094 (sortes notées d'un seul côté laissées de côté) : la première vsync à part est 19 349, « the port only on 2 » : le portage active la cause 2 (la vblank) une fois de plus par trame. Le moteur note maintenant l'adresse de retour du jeu à chaque Enable/DisableIntc (`[bench] intc N on cycle C ra 0x…`, `PS2X_CYCLE_LOG`). B095 : dans le portage, à chaque trame, les activations du gestionnaire de vblank (ra 0x12d088, 0x12d090, 0x12d098, et les désactivations 0x12cf50-0x12cf60), les mêmes que dans PCSX2, plus un `EnableIntc(2)` appelé par le jeu depuis 0x12ddcc, que PCSX2 ne fait pas dans la fenêtre. Lecture : c'est l'attente de la vblank en fin de trame ; le portage, plus rapide, finit sa trame avant la vblank et l'attend, PCSX2 la finit après et ne l'attend pas. Même conclusion que B089 par un autre chemin : A1 dépend du temps de l'EE dans la trame (B3).
    - Prochaine étape (B3) : mesurer, trame par trame autour de 19 355, le cycle de l'EE où le jeu finit sa trame (l'appel de 0x12ddcc) des deux côtés, par rapport à la vblank, et chercher ce qui rend la trame du portage plus courte.
    - Règle 5 : l'adresse de retour du jeu sur les lignes `[bench] intc`.
    - B096, B097 (ligne `FRAME END` ajoutée au rapport : les activations et coupures d'interruptions faites par le jeu, comparées par sorte et par nombre sur la fenêtre, les adresses de retour du portage qui font l'excédent, avec leur moment dans la trame). Les adresses de retour ne se comparent pas d'un côté à l'autre (PCSX2 note celle de la bibliothèque, 0x43d0f0/0x43d110 ; le portage celle du jeu), d'où la comparaison par nombre. Résultat : INTC 2 activée 18 fois par le portage contre 9 par PCSX2 sur 9 vsyncs, l'excédent venant de 0x12ddcc (l'attente de fin de trame) ; INTC 0 une fois de plus (0x10ee28, juste avant une vblank).
    - Le chiffre qui compte : le portage arrive à sa fin de trame (0x12ddcc) 20 277 à 217 537 cycles de l'EE après sa vblank, pour une trame de 4 920 114 cycles, alors que PCSX2 n'y arrive pas avant la vblank suivante. Le portage ne compte donc qu'une petite part du temps de la trame de PCSX2 : le rendu natif et les fonctions remplacées par le moteur ne coûtent rien dans son horloge de console (`PS2X_CONSOLE_TIMING` ne charge que les blocs de code du jeu). C'est le fond de B3 : donner au portage le temps de la console pour ce qu'il fait nativement (le rendu, les attentes du GS et du VU1), sans ralentir le jeu normal (réservé au banc, règle 10).
    - Règle 5 : la ligne `FRAME END`.
    - **Correction (B098-B100) de la lecture de B094-B097.** La trace de PCSX2 autour de l'appel 0x12ddc4 (jal vers `EnableIntc`, 0x43cfa8, a0 = 2), avec un témoin (l'écriture du compteur, 0x12d040, vue aux 9 vsyncs) : PCSX2 passe aussi par cet appel à chaque vsync, entre 55 000 et 67 000 cycles de l'EE après sa vblank (en alternance), soit au même ordre de grandeur que le portage (20 000 à 217 000). Il est donc faux que la trame de PCSX2 déborde la vblank, et faux que le rendu natif « ne coûte rien » au point de tout expliquer : ces deux phrases des entrées précédentes sont retirées. Reste à comprendre pourquoi PCSX2 ne note pas l'appel système 0x14 de ce `EnableIntc` (le portage le note), alors que sa fonction l'appelle toujours (`_EnableIntc`, 0x43c1a0). Notes sur les mesures : dans le journal de PCSX2, la valeur « ee » est le cycle sur 32 bits, la trace donne le cycle entier ; une trace sur une plage trop courte (les 8 octets de l'appel) reste vide, d'où le témoin. La ligne `FRAME END` donne maintenant, vsync par vsync, le moment de cet appel des deux côtés. B101 la vérifie.
    - Règle 5 : le témoin et le moment des deux côtés dans `FRAME END`.
    - B101, B102 (`FRAME END` vsync par vsync, des deux côtés) : le portage arrive à l'appel de fin de trame (0x12ddc4) 20 277, 24 580, 28 878, 33 095, 31 862, 36 502, 41 296, 45 662 puis 217 537 cycles après sa vblank (vsyncs 19 349 à 19 357 : une dérive d'environ +4 300 cycles par trame, puis un saut à la dernière) ; PCSX2, d'après B100, entre 55 000 et 67 000 en alternance. Côté PCSX2, B102 n'a rien donné : sa trace (`pcsx2_trace.txt`, 118 784 octets) est coupée, car elle est écrite par blocs d'un mégaoctet et le banc arrête PCSX2 avant qu'elle soit vidée (B100 avait eu de la chance). Défaut du PCSX2 du banc : la trace doit être vidée à chaque trame, ou à l'arrêt demandé par le banc. La correction est dans notre code du fork de PCSX2 (`pcsx2/Bench/BenchRec.cpp`), mais elle demande une nouvelle release et le passage du banc sur elle (règle 7 : par décision, après une non-régression) : laissée pour Harry.
    - A1, où on en est : l'écart de 19 355 est un écart de moment dans la trame. Le portage et PCSX2 arrivent à la fin de trame au même ordre de grandeur (quelques dizaines de milliers de cycles après la vblank), mais pas au même cycle, et le mot d'écran est lu à des moments différents. La suite demande des traces de PCSX2 complètes (le défaut ci-dessus).
    - Règle 5 : rien de plus (le défaut de la trace est noté pour être corrigé dans le fork de PCSX2).
    - A2 (2 janv., fin de nuit) : relu ce que le banc dit déjà du son sur partie20 (B102) : 349 trames identiques sans décalage, 18 192 identiques décalées (le plus souvent de −102 à −110 échantillons), 665 sans correspondance exacte, la première à la vsync 558 (dessin `sound_first_apart.png` : les deux formes d'onde presque superposées, la plus proche à 1 échantillon avec un écart moyen de 688) ; longueurs de trame 800/801/802 échantillons des deux côtés, pas les mêmes à la même trame. Rien de changé dans le moteur cette nuit pour A2 : la suite est de lire la doc de PCSX2 sur le mixage du SPU2 (enveloppes, interpolation, découpe par trame) et de comparer le signal échantillon par échantillon à la vsync 558 pour nommer la partie du mixage en cause.
    - Règle 5 : rien.
    - 2 janv. 2027, matin. M3 branché : le serveur MCP du banc est déclaré dans la configuration de Claude pour ordinateur (`mcpServers` → `bozo-bench`, `python3 /home/harry/sc3-bench/mcp_bench.py`) ; ses outils répondent (état de la file, derniers tests). Il démarre lui-même la file des tests quand aucune ne tourne : l'icône de la file n'est plus nécessaire. Il répond maintenant avec une version du protocole qu'il connaît (plus celle que le client annonce, quelle qu'elle soit).
    - Choix : serveur écrit avec la seule bibliothèque standard de Python, sans la bibliothèque officielle de MCP (`mcp`, licence MIT, donc sans problème de licence). Raisons : elle apporte une dizaine d'autres paquets (pydantic, anyio, httpx…), que le pip de Linux Mint refuse d'installer dans le Python du système (il faudrait un environnement à part pour le banc), et leurs mises à jour peuvent le casser ; le serveur n'utilise que la partie « outils » de MCP (initialize, tools/list, tools/call), qui change peu. À revoir seulement si le banc a besoin des autres parties de MCP (ressources, modèles de requêtes, notifications) ou si une version du protocole change ces messages.
    - B103 (non-régression du PCSX2 du banc avec la trace vidée à chaque vsync, release bench-v2.8.2-c1ff3b1f3) : arrêté au bout de 7 s, test faussé. La file lancée par le serveur MCP n'avait pas l'environnement de la session (`XDG_RUNTIME_DIR` absent), et le PCSX2 caché n'a pas pu démarrer son compositeur. Corrigé : le serveur donne à la file l'environnement de la session (celui du gestionnaire systemd de l'utilisateur : affichage, son, bus de session), et arrête puis relance une file démarrée sans lui quand elle est au repos. Le test est refait (B104).
    - Règle 5 : rien (défaut de lancement, pas de comparaison).

    - A1b décidé (2 janv. 2027, matin), placé juste après A1. But : le banc marche tout de suite sur n'importe quel portage fait avec BozoEngine, sans fichier propre à un jeu dans le banc et sans PR à faire pour ajouter un portage. Ce que contient aujourd'hui `games/sc3_pal.toml` est réparti ainsi :
      1. Un mode « comme le disque » dans le moteur : les portages déclarent leurs options au moteur (système d'options du moteur) au lieu de lire leurs propres variables ; une seule option du moteur les remet toutes à leur valeur d'origine, pour tous les portages (remplace la liste des `SC3_…` du fichier). Le banc liste de lui-même les réglages qu'un portage lit sans les avoir déclarés et le signale (assurance sans surveillance à la main). Sur les portages validés par l'équipe, la règle s'applique partout une fois ce système adopté par le moteur.
      2. Un service du moteur pour annoncer l'écran où est le jeu (aujourd'hui une ligne de journal propre à SC3, `[sc3:scene]`, et le mot 0x4F3808).
      3. Les causes connues (réglages du moteur essayés d'abord devant un écart) déplacées du fichier du jeu dans le banc.
      4. Le reste trouvé par le banc lui-même, vite (quelques minutes, une fois par jeu) et gardé dans son cache local, jamais dans un dépôt : nom et code du jeu et nom de l'ELF (lus dans `SYSTEM.CNF` du disque), compteur de trames (le mot qui augmente de 1 à chaque trame des deux côtés), sources de la compilation (dépôts git), état du hasard (déjà fait : autostate, discover).
      5. Le chemin de l'ISO et la carte mémoire : un petit fichier local sur la machine de l'utilisateur, demandé une fois.
    - Règle 5 : rien.

    - B104 (non-régression du PCSX2 du banc avec la trace vidée à chaque vsync, release bench-v2.8.2-c1ff3b1f3) : fini sans erreur en 1 603 s, dont la référence de partie20 refaite une fois pour cette version (22 465 vsyncs en 841 s). Rapport identique à celui de B102 : même première différence (vsync 19 355, écran 8 contre b, compteur 19 209), même graine (0x8a9), mêmes compteurs, mêmes lectures du disque, mêmes images. La release est adoptée (`pcsx2_version.txt` : bench-v2.8.2-c1ff3b1f3).
    - **Correction de l'entrée B098-B100.** Avec la trace complète, PCSX2 ne passe jamais par l'appel 0x12ddc4 dans les vsyncs 19 349 à 19 357 : seule la fonction du témoin (0x12d040-0x12d0d8, la routine de la vblank qui écrit le compteur) est tracée, aux 9 vsyncs. Les 55 000 à 67 000 cycles notés pour PCSX2 venaient d'une trace coupée et sont retirés. L'appel 0x12ddc4 est dans la fonction 0x12d9e0, appelée une fois par trame par la boucle d'un écran (0x18e558-0x18e568 : appel de 0x2ac728 puis de 0x12d9e0, tant qu'elle rend 1). PCSX2 n'y entre pas dans cette fenêtre, alors que le portage y est à chaque vsync : le portage est déjà dans la boucle de l'écran suivant. Cela explique aussi l'absence de l'appel système 0x14 côté PCSX2. La ligne `FRAME END` est donc une conséquence de l'avance du portage, pas une cause.
    - Suite d'A1 : la ligne `FRAME END` dit maintenant à quelle vsync chaque côté fait cet appel pour la première fois, sur 60 vsyncs de plus de chaque côté de la fenêtre. B106 la mesure.
    - Règle 5 : la vsync de la première entrée dans la boucle, de chaque côté, ajoutée à la ligne `FRAME END`.
    - B105 (compilation complète depuis rien avec l'image publiée du moteur, `build.py --fresh`) : réussie. Dossier de travail supprimé, image ghcr.io/thebozos/bozo-windows-build:650a07c59b21 tirée par son empreinte (GCC 16.2.0, binutils 2.47, PyPy 3.12), disque réextrait (17 fichiers), outils du moteur, portage et paquets refaits. Le portage compilé en 21 min 19 s, le tout en 22,3 min (1 349 s pour le test) ; 12 fichiers installés dans le préfixe du banc.
    - Règle 5 : rien (compilation, pas de comparaison).
    - Constat sur B105 : PyPy n'a pas servi aux paquets. Les commandes de la compilation lancent `/usr/bin/python3` pour les paquets (textures 15,6 min, 2D 5,1 min), parce que l'outil `docker-windows-build` du moteur donne `-DPython3_EXECUTABLE=/usr/bin/python3` au portage : le moteur le prend pour un choix de l'utilisateur et ne met donc pas PyPy. Correction d'une ligne dans l'outil du moteur, en attente de l'accord de Harry (PR vers le dépôt d'origine).
    - B106 (`FRAME END` sur 60 vsyncs de plus de chaque côté) : non-régression identique (première différence vsync 19 355, écran 8 contre b). PCSX2 ne fait l'appel 0x12ddc4 à aucune des vsyncs 19 289 à 19 417 (témoin vu aux 129), le portage à chacune depuis le début de son passage. Image à la différence : PCSX2 sur l'écran « VS » de la démonstration (Zasalamel contre Sophitia), le portage déjà en noir. B107 élargit la fenêtre jusqu'à l'état de PCSX2 de la vsync 18 000 pour trouver où PCSX2 entre dans cette boucle.
    - Règle 5 : fenêtre de `FRAME END` élargie (voir B107).
    - Correction de l'outil `docker-windows-build` (branche `build/docker-pypy` du fork du moteur, partie de 0.7.132, fusionnée dans `bench`) : la ligne `-DPython3_EXECUTABLE=...` retirée de `port_build.py`, le moteur donne alors PyPy au portage. Image inchangée (son identifiant ne dépend pas de ce script).
    - B108 (compilation complète depuis rien, avec la correction) : les trois paquets lancés par `/opt/pypy/bin/pypy3`. Paquet des textures 146 s au lieu de 939 s, étape du jeu 340 s au lieu de 939 s, portage compilé en 8 min 40 s au lieu de 21 min 19 s, le tout en 8,9 min au lieu de 22,3. B107 arrêté pour passer B108 d'abord, remis dans la file sous le nom B109.
    - Règle 5 : rien (compilation).
    - B109 (`FRAME END` de la vsync 18 049 à 19 597) : non-régression identique. PCSX2 ne fait l'appel 0x12ddc4 à aucune des 1 549 vsyncs (témoin vu à toutes) ; le portage le fait dès la vsync 19 285 (le début de ce qu'il note dans son passage), 70 vsyncs avant la différence. Aucune substitution du portage ne touche la boucle (0x18e508-0x18e588, 0x12d9e0, 0x2ac728). Reste à savoir si PCSX2 passe vraiment par un autre chemin ou si sa trace manque ce bloc : prochain test, un relevé du compteur de programme de PCSX2 dans la fenêtre.
    - Règle 5 : rien de plus (la ligne `FRAME END` donne déjà la première vsync de chaque côté).

    - Mission du 2 janv. 2027 (A1 arrêté à la demande de Harry) : 1. rendre le premier passage de PCSX2 beaucoup plus rapide ; 2. placer les points de reprise intelligemment (serrés là où la remontée en a besoin), l'un après l'autre.
    - Outil de mesure : `replay.py NAME --pcsx2-reference --until N --reference-trial KINDS`, un premier passage fait sans une partie de son travail (events, sound, kernel, seedtrace, watch, snaps, states, gs-null, poll, limiter, mtvu-off), chronométré, ses fichiers supprimés ; la vraie référence n'est jamais touchée.
    - B110-B119 (partie20, 8 000 vsyncs chacun) : tout compris 242 s (33,0 vsyncs/s) ; sans le journal d'événements 235 s ; sans points de reprise ni images 240 s ; sans son, temps du noyau ni trace de la graine 235 s ; rendu nul 240 s ; sans surveillance des mots 237 s ; tout retiré 234 s (34,2 vsyncs/s) ; tout retiré et PINE interrogé deux fois par seconde 235 s ; limite de vitesse à 0 : environ 40 vsyncs/s comme les autres ; VU1 sur son propre fil (MTVU) 240 s. Le travail du banc coûte moins de 4 % du premier passage : c'est l'émulation de PCSX2 elle-même qui fixe la vitesse, environ 40 vsyncs/s hors démarrage (80 % de la vitesse de la console), stable d'une scène à l'autre. Le journal d'événements pèse 2,4 Go pour 8 000 vsyncs (disque), pas du temps.
    - Conclusion pour le point 1 : rien à gagner en allégeant le premier passage. Le gain est dans le point 2 (ne plus rejouer 1 300 vsyncs à chaque fenêtre de la remontée).
    - Règle 5 : rien (mesures de temps).
    - M5 (points de reprise serrés de PCSX2) : les fenêtres de la remontée posent elles-mêmes un point toutes les 50 vsyncs là où la référence n'en a pas (sur le trajet depuis le point de départ et dans la fenêtre), rangés par zone (3 au plus, garde-fou 30 Go). Chaque fenêtre dit son temps de trajet et son temps dans la fenêtre. `--no-window-cache` pour rejouer les fenêtres au lieu de reprendre leur résultat gardé. Côté portage, rien à faire : ses points (tous les 300 vblanks) sont refaits à chaque suivi, donc toujours de la compilation en cours, et il rejoue environ 150 images en 2 à 3 s.
    - B120 : mesure sans points serrés (le disque n'avait que 12 Go libres) : 32 à 53 s de trajet par fenêtre depuis les points de 16 000 et 18 000, environ 200 s par test. Rapport identique à B106. Après le nettoyage du disque par Harry : 101 Go libres (banc 90 → 53 Go ; `replay.py --disk`, lecture seule, ajouté au banc).
    - B125 : 48 points posés (16 050-17 950, 18 050-18 450) ; les fenêtres suivantes partent de 17 950 (2 s de trajet au lieu de 53) et de 18 450 (22 s au lieu de 34). Rapport identique. À partir de la vsync 18 500, le mot d'écran lu à l'arrêt ne vaut pas celui de `frames.txt` (6 ou c contre 7), le compteur du jeu étant le même : le journal de surveillance de la référence n'a que 15 écritures de ce mot sur toute la partie, il n'en voit pas toutes ; et deux passages partis de points différents y lisent 6 et c. La vérification compare donc maintenant le compteur du jeu à la référence, et le mot d'écran d'un passage à l'autre (« PASSES APART » s'ils diffèrent : défaut de déterminisme à remonter, peut-être lié à l'écart d'A1).
    - Règle 5 : temps de trajet et de fenêtre, points posés et passages en désaccord, dans le rapport.
    - B126 (fenêtres rejouées, `--no-window-cache`) : trajets de PCSX2 jusqu'aux fenêtres 22 + 2 + 2 + 2 + 2 s (B120 : 32 + 34 + 51 + 51 + 34 s), 31 points posés, tous au bon compteur du jeu ; test en 665 s (B106 : 732 s). Rapport identique (vsync 19 355).
    - B127 (commande normale) : 712 s. Deux défauts vus : (1) une zone par fenêtre, 3 zones gardées : les 5 fenêtres d'un test effaçaient les points que le même test venait de poser (une fenêtre repartie de 16 000, 53 s). Corrigé : une zone par test, toutes ses fenêtres y ajoutent. (2) PASSES APART : parti du même point (vsync 18 450), un passage lit le mot d'écran 0x6 à l'arrêt de la vsync 18 500 (B126), un autre 0xc (B127), le compteur du jeu étant le même. Piste : le nombre d'arrêts avant la vsync visée (le banc arrête PCSX2 quelques vsyncs avant, selon le moment où il l'interroge, puis avance une à une) change le déroulé de PCSX2 ; si c'est le cas, les fenêtres pas à pas ne montrent pas exactement le déroulé libre de la référence, ce qui pourrait aussi expliquer l'écart d'A1 (mémoires de PCSX2 à l'écran 8 quand sa référence dit b). À vérifier après M5.
    - Règle 5 : rien de plus.
    - B128 (une zone par test) : les passages lisent tous 0xc à l'arrêt de la vsync 18 500, l'enregistrement de B126 disait 0x6 : presque aucun point posé, trajets de 21-22 s depuis 18 450. Rapport identique.
    - Outil : `replay.py NAME --pcsx2-determinism V`, la mémoire EE de PCSX2 à la vsync V prise depuis le point de la référence juste avant, celui d'avant, et le démarrage, comparée mot à mot.
    - B130 (`--pcsx2-determinism 18500`) : depuis le point 18 000 et depuis le point 16 000, 917 mots diffèrent (136 plages, vers 0x21344) ; depuis le démarrage, 303 949 mots diffèrent des deux. PCSX2 n'est donc pas reproductible d'un départ à l'autre dans le banc : la façon de l'observer change son déroulé (les surveillances de mots et la trace de la graine du premier passage, qui a fait les points de la référence, n'y sont pas quand on part du démarrage ; les arrêts pas à pas ; le chargement d'un point). Défaut de la règle 4, à remonter avant la suite : les mémoires de PCSX2 des fenêtres ne sont peut-être pas celles du premier passage, ce qui peut aussi être l'écart d'A1.
    - M5 en conséquence : un point serré n'est posé que dans le tronçon du point de la référence d'où part le passage (jusqu'au point suivant) : il montre ce qu'une fenêtre partie de ce point verrait. Les points faits avant cette règle sont effacés.
    - Règle 5 : la comparaison de déterminisme est un outil du banc (`--pcsx2-determinism`).
    - B131 (points serrés par tronçon) : 57 points posés, aucun désaccord entre passages, trajets de 2 s sauf la première fenêtre (22 s : les anciens points effacés juste après le choix du départ, ordre à corriger). Rapport identique.
    - Recherche du défaut de déterminisme de PCSX2 (`--determinism-starts`, un départ peut être répété, `boot+obs` = démarrage avec les observations du premier passage, `S@H1/H2` = arrêts en chemin) :
      - B132 (vsync 18 500) : deux fois depuis le point 18 000 : identiques (0 mot). Démarrage avec observations : 303 950 mots d'écart avec le point.
      - B133 (vsync 18 500, depuis 16 000) : sans arrêt, avec un arrêt à 17 000, avec deux arrêts (17 000 et 17 500) : identiques. Les arrêts du banc ne changent rien.
      - B134 (vsync 2 500) : compteur du jeu 2 353 et écran 0x1e partout ; depuis le point 2 000 contre depuis le démarrage : 925 mots d'écart (109 plages, surtout vers 0x21344-0x21424, la mémoire du noyau : files de fils ou d'alarmes dans un autre ordre) ; démarrage avec ou sans observations : 10 mots d'écart (compteurs de temps du jeu, 0x473e34...).
      - Conclusion : un passage parti d'un point de reprise ne refait pas exactement le passage libre qui a posé ce point. La logique du jeu reste la même (compteur, écran), mais l'ordre des interruptions du noyau et les compteurs de temps changent un peu dès les 500 premières vsyncs, et l'écart grandit. Les observations (mots surveillés, trace de la graine) déplacent aussi un peu le déroulé. Piste : le chargement d'un point ne rend pas tout l'état de l'ordonnancement de PCSX2 (moment du prochain événement, blocs recompilés effacés), d'où des interruptions prises un peu ailleurs. Conséquence : les fenêtres de la remontée (parties d'un point) ne voient pas exactement la référence (partie du démarrage) ; c'est ce que dit déjà « CAUSE 0 … the two passes differ: CHECK », et ce peut être une part de l'écart d'A1.
      - Suite : trouver dans le fork de PCSX2 ce que le chargement d'un point ne rend pas, jusqu'à 0 mot d'écart entre « depuis le point 2 000 » et « depuis le démarrage » à la vsync 2 500 ; et faire passer les fenêtres avec les mêmes observations que le premier passage.
    - Règle 5 : les compteurs du jeu de chaque mémoire dans la ligne DETERMINISM.
    - Suite de la recherche (2 janv. 2027, après-midi) :
      - B135 : le démarrage avec un point enregistré en chemin (à 2 000) égale le démarrage sans : enregistrer un point ne change rien ; c'est le chargement qui change le déroulé.
      - B136 / B141 : un vsync après le chargement, 12 mots d'écart (mesures de temps du jeu : 0x4765e0, 0x55db40, 0x639e30, 0x135c2c0…), 7 à la vsync 2 010, écarts de quelques dizaines d'unités : des durées mesurées par le jeu, décalées de quelques cycles.
      - B137 : les observations n'expliquent que 9 mots ; les 925 mots de la vsync 2 500 viennent du chargement.
      - Essai 1 (PCSX2 bench-v2.8.2-d1db243fe : l'arrêt du banc fait à la fin du test d'événements au lieu du milieu de la mise à jour des compteurs) : référence B138 identique à l'ancienne (`frames.txt` à l'octet, 22 465 vsyncs), mais B139 : toujours 925 mots à 2 500. Ce n'était pas la cause. Le changement est neutre ; la version n'est pas adoptée (le banc reste sur c1ff3b1f3).
      - Outil `--determinism-roundtrip` : un point enregistré, rechargé aussitôt pendant l'arrêt, puis enregistré de nouveau sans rien exécuter ; les deux comparés fichier par fichier. B143 (vsync 1 500) : le chargement change 2 octets de GS.bin (0x4001ec), 24 octets en 18 endroits des structures internes (0x11b4, 0x1268, 0x1270, 0x58a2, 0x591e, puis un octet tous les 0x18 octets à partir de 0x5c84 : 0x80 devient 0xa5), et 288 octets de SPU2.bin (48 voix : 6 octets nuls deviennent une adresse de la machine). Prochaine étape : rattacher ces endroits aux variables de PCSX2 qui les portent (ordre d'enregistrement de `SaveState.cpp`) pour trouver celle que le chargement ne rend pas à l'identique.
    - Règle 5 : l'aller-retour d'un point est un outil du banc (`--determinism-roundtrip`).
    - Essai 2 (PCSX2 bench-v2.8.2-bb628de3a : après un chargement, les compteurs, leurs prochains événements et les prochains cycles d'événement de l'EE et de l'IOP remis comme enregistrés ; le chargement refaisait `cpuRcntSet` et une mise à jour des compteurs de l'IOP) : B147, l'aller-retour ne change plus les compteurs (restent 2 octets du GS, des adresses internes du GIF et du son) ; mais B146 : toujours 925 mots à 2 500. Pas la cause non plus.
    - B148 : depuis le démarrage, le code compilé de PCSX2 jeté à la vsync 2 000 (ce que fait un chargement) : **4 mots** d'écart à 2 500 avec le passage chargé depuis 2 000, au lieu de 925. La cause principale est trouvée : le chargement jette le code déjà compilé, les blocs sont recompilés autrement, et PCSX2 ne regarde ses interruptions qu'en fin de bloc : elles tombent quelques cycles plus tôt ou plus tard.
    - Correction (PCSX2 bench-v2.8.2-688a56a2c, `BENCH_CLEAR_EVERY=N`, mis par le banc à 50 pour tous les passages) : chaque passage jette son code compilé à toutes les vsyncs multiples de 50, avant l'arrêt ; un passage chargé d'un point (posé à un multiple de 50) repart donc comme celui qui l'a posé. À vérifier : 0 mot attendu, et le coût en temps du premier passage.
    - Règle 5 : `S@H~` (le code jeté à la vsync H) dans les outils de déterminisme.
    - B149 (référence avec PCSX2 bench-v2.8.2-688a56a2c) : 22 465 vsyncs en 816 s (pas de coût mesurable), `frames.txt` identique à l'octet à l'ancienne référence.
    - B150 (vsync 2 500) : depuis le point 2 000 contre depuis le démarrage, 4 mots au lieu de 925 (petites mesures de temps du jeu, 2 à 12 unités ; le démarrage n'est jamais une fenêtre de la remontée).
    - B151 (vsync 18 500) : depuis le point 18 000 contre depuis le point 16 000 : **0 mot** (917 avant la correction). Un passage repris d'un point refait exactement le passage qui l'a posé.
    - B152 (non-régression, partie20 complète) : première différence identique (vsync 19 355, écran 8 contre b), graine identique, image de la différence au même pourcentage (38,1 %), 27 points serrés posés sans refus ni désaccord ; test en 546 s (B106 : 732 s). La ligne « CAUSE 0 … the two passes differ: CHECK » reste : elle compare deux passages du portage, pas de PCSX2 (à voir en M7).
    - Version adoptée : `pcsx2_version.txt` = bench-v2.8.2-688a56a2c.
    - B153 (mesure finale de M5, fenêtres rejouées) : toutes les fenêtres partent d'un point serré (19 200 et 19 250), 2 s de trajet chacune ; test en 502 s (B106 : 732 s, B152 : 546 s en posant ses points). Rapport identique (vsync 19 355, image à 38,1 %). M5 fini.
    - Règle 5 : rien de plus.