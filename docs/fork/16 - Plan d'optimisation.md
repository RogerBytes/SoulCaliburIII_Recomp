# Plan d'optimisation (décidé le 09/12)

Le but : un jeu impeccable (réactif, fluide, chargements courts, léger) et, au bout, un netplay avec rollback. Ce
fichier donne l'ordre des étapes, comment les lancer et comment savoir si elles ont réussi. Le détail des outils est
dans « 10 - Outils de mesure », le rollback dans « 14 - À faire » (« Viser directement le rollback »).

## Les règles

- **Rien ne change le gameplay ni les graphismes.** Le combat se calcule exactement comme sur PS2 (le rollback
  l'exige aussi) ; aucun détail graphique n'est baissé.
- **Chaque optimisation est mesurée** : un `Banc.bat` avant, un après. Ce qui ne fait rien gagner est retiré.
- **Chaque optimisation est vérifiée** :
  - le test de non-régression (`Robot.bat` puis `outils/sc3_regression.py`) : les mêmes images ;
  - la preuve du déterminisme (`Determinisme.bat`) : les mêmes empreintes de l'état du jeu.
- **Le banc se lance sur un PC qui ne fait rien d'autre** (pas pendant un upscale).

## Les étapes, dans l'ordre

### 1. La référence

Le jeu tel qu'il est (le bloc de compilation de « 02 », sans `bozoengine-scratchpad.patch`).

1. `Robot.bat` une fois (son parcours calé, ses captures de référence).
2. `Determinisme.bat` (les deux listes d'empreintes identiques ? sinon, la première différence est à corriger avant
   tout le reste).
3. `Banc.bat` (1 h) : les chiffres de départ.

Ce que Claude en tire : où part le temps d'une image (`[sc3:cost]`, `[sc3:costloop]` : la part de la logique du
combat), la réactivité (`[latency]`), les chargements, le son (`[audio]` : son jeté, son manquant), et les
sauvegardes d'état (`[state] bench` : temps, taille, ce qui change d'une image à l'autre).

### 2. Le scratchpad (le premier A/B)

`patches/bozoengine-scratchpad.patch` : les accès du code du jeu à la mémoire rapide de la PS2 faits sur place.

1. Ajouter au bloc de compilation, après la ligne de `bozoengine-speed.patch` :
   ```
   git apply --reverse --check patches/bozoengine-scratchpad.patch 2>/dev/null || git apply patches/bozoengine-scratchpad.patch
   ```
   (cette compilation recompile tout le code traduit du jeu : plus longue).
2. `Banc.bat`, comparé à la référence ; `Robot.bat` + `sc3_regression.py` ; `Determinisme.bat`.
3. Gagnant et identique : la ligne reste dans le bloc (« 02 » mis à jour). Sinon : retirée.

### 3. Le grand levier : les registres (priorité juste après les bancs)

Dans le code traduit, chaque registre du processeur de la PS2 vit dans la mémoire (`ctx`) et y est relu et réécrit
à chaque instruction (`BZ_D(n)`, `BZ_F(n)`) : le compilateur ne peut pas les garder dans les registres du PC. Le
travail : dans le traducteur du moteur (`BozoEngine/recompiler/src/emitter.cpp`), garder les registres dans des
variables locales le temps d'un bloc de code, et les réécrire dans `ctx` aux sorties du bloc (appels, sauts hors du
bloc, appels système, fonctions du portage qui lisent `ctx`).

- Livré comme un patch du moteur (`bozoengine-registers.patch`), à part, pour le A/B.
- Vérifié comme le scratchpad (banc, non-régression, déterminisme) ; en plus, les captures fixes du projet
  d'origine si besoin.
- À proposer ensuite aux auteurs de BozoEngine (« 01 », « À remonter ») : il sert à tous les jeux du moteur.

### 4. Ensuite, selon les chiffres

- **La conversion 3D sur plusieurs cœurs** (6 à 9 ms par image en combat ; gain estimé 4 à 6 ms), dans le rendu du
  moteur.
- **Les sauvegardes d'état rapides pour le rollback** : ne copier que ce qui a changé (le 4e passage du banc dit
  combien).
- **Le son** : si le banc montre du son jeté ou manquant, régler la file du moteur (`app/audio_device.cpp`).
- **Plan de secours du rollback** : si la logique du combat reste trop lente à rejouer, la décompiler, elle seule.

## Où en est-on

| Étape | État |
|---|---|
| Accélérations sans risque (CRC des chargements, liste des images chargées, mémoire plafonnée) | faites (09/12) |
| Outils : `Banc.bat`, `Robot.bat`, `sc3_regression.py`, `Determinisme.bat`, mesures du moteur | prêts (09/12) |
| 1. Référence | à lancer |
| 2. Scratchpad | patch prêt, à mesurer |
| 3. Registres | à faire, priorité juste après les bancs |
| 4. Le reste | selon les chiffres |
