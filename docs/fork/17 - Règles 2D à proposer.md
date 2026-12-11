# 17 — Règles 2D et 16:9 : ce qui reste à proposer

Inventaire du 11/12, pour les deux dernières PR du jeu : les corrections de la 2D en 16:9 et l'interface Moderne.

## Comment c'est rangé, chez nous et chez eux

- Chez eux, le 16:9 vit dans `bozo/port/sc3_wide.cpp` (1 314 lignes), réécrit par les mainteneurs à la fusion de #51.
  Leur option « 2D at its own proportions » (`wide_2d`) correspond à notre interface **Moderne** : chez nous,
  `modernUi()` vaut `twoD::wide2d() > 0` (`sc3_material.cpp`). Le mode **Standard** est le 16:9 étiré, sans règle.
- Chez nous, les règles vivent dans `sc3_material.cpp` : `wideRules` (lignes 1176 à 3230 de `rae-support` au 11/12),
  `fourThree` (les images des Chroniques en 4:3), puis la partie Moderne pure (polices, repères, bandes d'aide
  redessinées, écran titre, signe infini du handicap, ronds).
- Méthode : chacune des 78 règles de `wideRules` rapprochée de leur code par les valeurs qu'elle teste (clés de
  texture, profondeurs), et par sujet quand elle n'en teste pas. Résultat : 31 déjà chez eux, 30 chez eux par le sujet
  (balayage noir, lueur de la galerie, image du VS, cadres contre un bord, médailles, bande d'aide, images plein écran,
  logos, Chroniques, épisodes, boîte des histoires, tableaux du tournoi, couleurs de la création, bandes du menu des
  modes, murs), le reste ci-dessous.

## PR « corrections 2D/16:9 » (règles du mode 2D à ses proportions, absentes chez eux)

| Écran | Règle (`sc3_material.cpp`, `rae-support` du 11/12) |
|---|---|
| Sélection des arènes | La carte étirée comme avant, ses marques rondes à leur place (l. 1205, 1207) |
| Sélection des personnages | L'ornement du mur à ses proportions (l. 1220) ; mots et marques d'une rangée sans rangée vue : pas dessinés leurs 2 premières images (ils sautaient du milieu à leur côté, l. 3102) |
| Menus | Les piliers comme le jeu les dessine : toute la largeur, aux bords, toute la hauteur (l. 1229) |
| Sélection des missions | Le fond à ses proportions (l. 1234) |
| Combat | Le fond du chrono à la place du bloc des barres (l. 1191, en partie chez eux) |
| Liste des coups | La boîte du nom du coup et sa ligne d'aide à la hauteur de la bande d'aide ; fond et cadre (l. 1401, 1417 ; commits du 06/12 « Move list ») |
| Options | Le curseur d'Overdrive : OFF avant sa ligne, MAX après, à son niveau (l. 1479) |
| Création de personnage | La barre de défilement de la sous-liste à côté du parchemin ; la liste des pièces et ses flèches (l. 2677, 2720, 2744, en partie chez eux) |
| Toutes | Le volet noir des transitions sans rayures (`wipeRows`, hors `wideRules` ; dans la PR « petits correctifs ») |

## PR « interface Moderne » (alpha, coupée par défaut)

Ce qui n'existe que dans le Moderne chez nous :
- les règles marquées `modernUi()` absentes chez eux : tuiles de classe des Chroniques (l. 1327), écran de chargement
  des Chroniques (l. 1351), côtés d'un combat de Chronique (l. 1903), bande du ralenti (l. 1944), bande d'aide qui
  montait du bas (l. 1965), ligne du copyright et logo namco rouge de l'écran titre (l. 1620, 1631), boutique (l. 3172) ;
- les images des Chroniques en 4:3 (`fourThree`) ;
- la partie Moderne pure : polices modernes (`sc3_fonts.cpp`, EB Garamond, BIZ UDPMincho, Cinzel), repères dessinés
  par le code (`sc3_markers.cpp`), bandes d'aide redessinées, écran titre (APPUYEZ dans une bande d'aide), signe infini
  du handicap, médaillons, ronds de la sélection d'arme.

Mention obligatoire dans le jeu et dans la PR : **alpha, encore en test, ne pas signaler ses bugs pour l'instant**,
pour l'interface Moderne comme pour les polices retouchées. Fait dans l'onglet Game de `rae-support` (11/12) :
« Modern (retouched, alpha) » et « Modern fonts (alpha) », avec la phrase « Modern is an alpha, still being tested:
please do not report its bugs yet. »

## À refaire au moment des PR

Les numéros de ligne bougent : repartir des commentaires des règles. Chaque règle se reporte dans leur
`sc3_wide.cpp`, à leur manière (leurs noms, leur rangement), puis se vérifie en jeu sur l'écran concerné, en Standard et
en Moderne.

## Avancement (11/12)

- Envoyé dans `pr/wide-2d-fixes` (reporté dans leur `sc3_wide.cpp`) : carte des arènes étirée et ses marques rondes,
  ornement du mur de la sélection, piliers des menus, fond de la sélection des missions (`kMissionSelect`), curseur
  d'Overdrive (mots OFF / MAX et curseur sur la ligne), mots d'une rangée de la sélection cachés leurs 2 premières
  images sans rangée.
- Reste pour une deuxième PR 2D : la boîte d'infos de la démonstration d'un coup et sa ligne d'aide (liste des coups ;
  elle s'appuie sur le repérage des morceaux de la liste, `g_listPartNow`, absent chez eux), la création de personnage
  (barre de défilement de la sous-liste, liste des pièces), le fond du chrono (lié au réglage « interface (bas) »).
- Décision du 11/12 : une seule PR pour tout le Moderne, qui **remplace** leur « 2D at its own proportions » (leur code
  venait de la PR #51 du fork, réécrite). `pr/wide-2d-fixes` n'est pas ouverte : ses corrections sont dans le Moderne.
- Ouverte en **#110** (`pr/modern-interface`, sur `upstream/master`, vérifiée en jeu) : leur `sc3_wide.cpp` remplacé par le moteur 16:9 du fork
  (règles, `fourThree`, bandes d'aide, `drawKeyed` complet, bandes tardives de l'écran titre et d'APPUYEZ, polices et
  repères), en Standard comme en Moderne ; `sc3_material.cpp` passe chaque dessin à `wide::keyed`. Choix « Interface :
  Standard (the game's own) / Modern (retouched, alpha) » (clé `wide_2d` gardée), option « Modern fonts (alpha) »
  (`SC3_TTF_FONTS`, `ttf_fonts`), licences OFL dans `bozo/port/third_party/fonts/`. Fondu de l'écran et START lus par
  `sc3_ot.cpp` et `sc3_frame.cpp`. Laissé hors de la PR : la boîte noire F12/F10, le journal `sc3_log` (les notes vont
  sur stderr avec `SC3_2D_DUMP` seulement), les boutons HD (#96), l'appariement du balayage (PR des petits correctifs),
  les sauvegardes rapides (#100).
