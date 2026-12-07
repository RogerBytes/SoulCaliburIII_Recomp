# 04 · Interface Moderne et Standard

## Les deux modes

- **F2 → Game → « Interface »** : **Standard** (celle du jeu) ou **Moderne** (retouchée). Clé `wide_2d` de `sc3.ini`
  (Moderne = l'ancienne option « 2D à ses propres proportions »). `modernUi()` dans le code = `twoD::wide2d() > 0`.
- **Chaque correction appartient à un seul mode** : en modifier un ne change jamais l'autre. Si une correction doit
  valoir pour les deux, on le décide ensemble avant.
- On analyse et corrige **en Moderne**, sauf demande contraire.
- **Trois corrections communes** aux deux modes (validées) : l'ordre de dessin (icônes d'armes, soulignement derrière
  les messages, bande de la galerie), les couleurs de la liste des coups, la lecture des textures sans déborder sur la
  voisine.
- Pour analyser : les lignes `shown (Modern|Standard)` du relevé F12 (09), qui donnent ce qui est vraiment affiché ;
  l'en-tête dit `interface Modern` ou `Standard`.

## Règles de design (Moderne)

### Barre d'aide : la référence

La barre d'aide de l'écran **Choix du mode** est la référence de toutes les barres d'aide. Mesures dans l'image du
jeu (640 × 448) :

| Élément | Règle |
|---|---|
| Fond | Noir, transparence `0x55`, collé au bas de l'écran |
| Hauteur | **24 lignes** (barre simple), **40 lignes** (barre double) ; entre les deux, elle suit le jeu image par image |
| Textes | Taille du jeu (17 lignes de haut), centrés en hauteur sur la barre |
| Boutons A/B/Y/X | 12,6 × 15,7 (carrés à l'écran), chacun centré sur la ligne de texte qui le suit |
| Croix | Carrée à l'écran, centrée sur sa ligne |
| Barre double | Bloc de deux lignes centré (même quand seule la 2e ligne a des boutons, comme dans la galerie) ; les mots de la colonne des boutons (Confirmer, Retour) suivent leurs boutons |
| Transitions | En passant d'une à deux lignes (ou retour), le texte n'est pas dessiné pendant les 2 ou 3 images où le jeu change sa barre ; la barre prend sa hauteur sur ses propres points (pas de débordement) |

Ça vaut pour toutes les barres d'aide du jeu, menus pause en combat compris (seulement les textes à la profondeur de
ces menus : le HUD n'est jamais touché).

### Ralenti (fin de round)

- La bande noire du **haut** est retirée.
- La bande du **bas** suit la règle des barres (24 lignes avec ou sans texte, transparence `0x55`).
- « APPUYEZ SUR LA TOUCHE START POUR PASSER » : même hauteur de ligne que la référence (17 lignes), centré ; pas dessiné
  sur la première image de chaque réapparition (le jeu le fait clignoter, il sautait).
- Écran de victoire et résultat d'un combat de la Chronique : « APPUYEZ… » suit la même règle (taille, position au bas de l'écran) et reçoit la bande de la
  référence derrière lui (le jeu n'en dessine pas), gardée 1,5 s après sa dernière apparition (il clignote).
- « RALENTI » : en haut à droite, même marge en haut qu'à droite ; lettres espacées selon leur encre dans la police
  (le « I », fin, était décollé), espaces entre mots gardés, toutes langues.

### Boutons et croix

Voir 05. En Moderne : les boutons du jeu et les HD lus de la même façon (fenêtre décalée d'un demi-texel, bords
exacts), la croix carrée à l'écran.

## Écrans retouchés en 16:9 (Moderne)

- **Chronique** : cadre rond et portrait, panneau d'unité 20 % plus étroit, cartes en 4:3 (panneau, chargement,
  mini-carte) avec leurs repères, icônes de la liste d'unités carrées, sélecteur carré, points de route sur les
  chemins, menu d'unité (FERMER) hors de la règle du panneau, boîte de dialogue plus large.
- **Création de personnage** : disposée comme le jeu (vanilla), liste des pièces entre L1 et R1, nuancier arrêté aux
  lignes de la liste, barre de défilement au bord du parchemin, emblèmes des onglets plus grands.
- **Écran VS** : carte, repères, noms et bannières.
- **Sélection d'arène** : carte et repères ronds.
- **Menu des modes** : verrouillé (surbrillance sur sa bande).
- **Combats** : portraits descendus de 4 lignes (Moderne seulement).

Le détail de chaque texture concernée est dans le dictionnaire (07, section 5).
