# Plan d'optimisation (décidé le 09/12)

Le but : un jeu impeccable (réactif, fluide, chargements courts, léger) et, au bout, un netplay avec rollback. Ce
fichier donne l'ordre des étapes, comment les lancer et comment savoir si elles ont réussi. Le détail des outils est
dans « 10 - Outils de mesure », le rollback dans « 14 - À faire » (« Viser directement le rollback »).

## Les règles

- **Rien ne change le gameplay ni les graphismes.** Le combat se calcule exactement comme sur PS2 (le rollback
  l'exige aussi) ; aucun détail graphique n'est baissé.
- **Chaque optimisation est mesurée** : un `Bench.bat` avant, un après. Ce qui ne fait rien gagner est retiré.
- **Chaque optimisation est vérifiée** :
  - le test de non-régression (`Robot.bat` puis `tools/sc3_regression.py`) : les mêmes images ;
  - la preuve du déterminisme (`Determinism.bat`) : les mêmes empreintes de l'état du jeu.
- **Le banc se lance sur un PC qui ne fait rien d'autre** (pas pendant un upscale).

## Les étapes, dans l'ordre

### 1. La référence

Le jeu tel qu'il est (le bloc de compilation de « 02 », sans `bozoengine-scratchpad.patch` ni `bozoengine-call-cache.patch`).

1. `Robot.bat` une fois (son parcours calé, ses captures de référence).
2. `Determinism.bat` (les deux listes d'empreintes identiques ? sinon, la première différence est à corriger avant
   tout le reste).
3. `Bench.bat` (1 h) : les chiffres de départ. Avant (leçon du 09/12) : une partie complète avec la case Measures (F2 →
   Debug), corriger ce qu'elle montre (le banc ne passe ni par les menus ni par une vraie partie), puis le banc.

Ce qu’on en tire : où part le temps d'une image (`[sc3:cost]`, `[sc3:costloop]` : la part de la logique du
combat), la réactivité (`[latency]`), les chargements, le son (`[audio]` : son jeté, son manquant), et les
sauvegardes d'état (`[state] bench` : temps, taille, ce qui change d'une image à l'autre).

### 2. Le scratchpad (le premier A/B)

**Essai du 09/12 au soir : plus rapide, mais le jeu ne rejoue plus le match enregistré.**
- Mesuré en combats joués (6 combats, Measures, même réglages) : calcul 15,7 → **14,7 ms** par image (code du jeu
  6,6 → 6,3 ; hooks 3D 7,3 → 6,8), 58,0 → 58,7 images/s, manques de son 13,8 → **6,8** toutes les 2 s, images en
  retard 4,8 → 3,9 toutes les 2 s.
- `DeterminismFight.bat` (le match de Harry rejoué deux fois) : les deux rejeux identiques entre eux (116 empreintes
  sur 116), mais **différents de l'enregistrement dès la première empreinte (image 60)**. Les écrans s'enchaînent aux
  mêmes images jusqu'au combat (1 039), puis le combat diverge : à 7 050, Siegfried au sol, 33 s au chrono, au lieu de
  la sortie de ring et du début de l'animation de victoire de l'enregistrement.
- **Pas encore prouvé que c'est le scratchpad** : d'autres changements du jour (films d'aperçu, polices, mesures,
  `Timed`, recherche du chrono) sont dans le même build. Prochain pas : le build sans scratchpad (bloc de 02 tel
  quel), `DeterminismFight.bat` ; s'il retombe sur la sortie de ring, c'est le scratchpad.

**Si c'est le scratchpad, comment le réparer** (dans l'ordre, du moins cher au plus cher) :
1. **L'empreinte de l'image 60** : elle diffère dès la première, bien avant le combat. Soit l'empreinte compte
   désormais la mémoire autrement (le patch met la RAM et le scratchpad d'un seul tenant : si l'empreinte ou la
   sauvegarde d'état couvre aussi le scratchpad, ou plus de RAM, elle change sans que le jeu change), soit le jeu
   diffère déjà au démarrage. Lire comment `BOZO_STATE_HASH` parcourt la mémoire avec et sans le patch.
2. **Comparer l'état octet par octet** (`BOZO_STATE_DUMP`, `Ecart.bat` refait dans `debug/bench`) entre un rejeu avec
   et un rejeu sans le patch, aux premières images où les combats divergent (bissection : 1 040, 2 000, 4 000…), en
   ignorant le scratchpad lui-même : la première adresse qui diffère dit quelle donnée du jeu est touchée.
3. **Les cas limites du patch** : un accès du jeu qui chevauche la fin du scratchpad, un accès non aligné, une adresse
   écrite par le DMA (le moteur copie vers le scratchpad hors du code du jeu : la vue « sur place » doit voir les mêmes
   octets), les écritures 128 bits (`sq`/`lq`) et les adresses calculées (0x70000000 + décalage) que l'analyse du
   recompilateur ne voit pas comme scratchpad. Le test d'instructions (`tests/instr/run_main.cpp`, adapté pour le patch)
   et ASan peuvent rejouer un cas précis une fois trouvé.
4. Une fois corrigé : refaire le rejeu (identique à l'enregistrement, empreintes comprises si l'empreinte n'a pas
   changé de format), puis les combats avec Measures.


`patches/bozoengine-scratchpad.patch` : les accès du code du jeu à la mémoire rapide de la PS2 faits sur place.

1. Ajouter au bloc de compilation, après la ligne de `bozoengine-speed.patch` :
   ```
   git apply --reverse --check patches/bozoengine-scratchpad.patch 2>/dev/null || git apply patches/bozoengine-scratchpad.patch
   ```
   (cette compilation recompile tout le code traduit du jeu : plus longue).
2. `Bench.bat`, comparé à la référence ; `Robot.bat` + `sc3_regression.py` ; `Determinism.bat`.
3. Gagnant et identique : la ligne reste dans le bloc (« 02 » mis à jour). Sinon : retirée.

### 2 bis. Le cache des appels indirects (le second A/B)

`patches/bozoengine-call-cache.patch` : un appel du jeu par pointeur de fonction (machines d'états, listes de tâches)
cherchait à chaque fois sa cible dans deux tables triées (les remplacements du portage, puis toutes les fonctions du
jeu). Un petit cache (4096 cases) garde la réponse ; il se vide dès qu'un remplacement est posé, et n'est jamais
utilisé pour les modules chargés à la volée. Même fonction appelée, donc même jeu ; testé (les 58 tests du moteur,
dont un nouveau pour le cache).

Même démarche que le scratchpad, après lui (une seule nouveauté par banc) :
```
git apply --reverse --check patches/bozoengine-call-cache.patch 2>/dev/null || git apply patches/bozoengine-call-cache.patch
```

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

### Le rollback : les pistes, toutes cumulables (09/12)

Le rollback rejoue N images en une seule quand un appui arrive en retard : N × la logique du combat doit tenir dans la
marge de l'image (16,7 ms moins l'image normale ; environ 2 ms aujourd'hui en combat). Les pistes, dans l'ordre où
les faire (chacune mesurée et vérifiée comme les autres) :

1. **Ne rien dessiner pendant les images rejouées** (le plus simple, gros gain) : pendant un rollback, les fonctions
   de dessin du jeu et les crochets 3D et 2D du portage coupés (le portage sait déjà les intercepter) ; il ne reste que
   la logique. Aucune décompilation : seulement repérer les fonctions de dessin.
2. **Les registres** (étape 3 ci-dessus) : la logique elle-même plus rapide.
3. **Dessiner sur un autre cœur** : la conversion 3D (6 à 9 ms) sortie du cœur du jeu, l'image d'avant dessinée
   pendant que le jeu calcule la suivante ; le cœur du jeu garde presque toutes ses 16,7 ms.
4. **Des sauvegardes d'état qui ne copient que ce qui a changé** (le 4e passage du banc dit combien change).
5. **En dernier recours seulement** : décompiler la logique du combat.

**Le délai.** Le rollback seul est le meilleur ressenti tant que la connexion est bonne : c'est le réglage par
défaut visé (0 image de délai). Sur une connexion lointaine, 1 à 2 images de délai évitent les rollbacks trop longs
(personnages qui « sautent ») : une option, éventuellement automatique selon le ping, jamais imposée.

### 4. Ensuite, selon les chiffres

- **La conversion 3D sur plusieurs cœurs** (6 à 9 ms par image en combat ; gain estimé 4 à 6 ms), dans le rendu du
  moteur.
- **Les sauvegardes d'état rapides pour le rollback** : ne copier que ce qui a changé (le 4e passage du banc dit
  combien).
- **Le son** : si le banc montre du son jeté ou manquant, régler la file du moteur (`app/audio_device.cpp`).
- **Plan de secours du rollback** : si la logique du combat reste trop lente à rejouer, la décompiler, elle seule.

### La réactivité : baisser la latence (09/12, après le premier banc)

But : moins d'images entre l'appui et l'écran, en local (enchaînements, réactions, ressenti) et en ligne (chaque
image gagnée en local, le rollback n'a pas à la rattraper). Le jeu ne change pas (toujours 60 images/s, mêmes coups) :
on retire le retard que le PC ajoute. Repère : PS2 sur télé cathodique ~2-3 images ; un portage PC en ajoute souvent
2 à 4. D'abord la mesure (`[latency]` du banc), puis, selon les chiffres :

- lire la manette au dernier moment (juste avant que le jeu la lise), pas en début d'image ;
- une seule image en attente vers la carte graphique (pas de file) ;
- un « retard d'image » comme RetroArch : attendre la fin de l'intervalle, puis calculer et afficher d'un coup (réglé
  selon la marge de l'image, donc par jeu ou automatique) ;
- une synchro à faible latence (VRR / FreeSync si l'écran le gère), X11 et Wayland.
- **Attention à la double synchro sous Linux/Proton** (remarque de Harry, 09/12) : la synchro verticale du jeu plus
  celle de Proton ou du bureau (compositeur) peut ajouter une image de retard et des à-coups. À mesurer au banc avec
  les deux réglages (`--no-vsync` du jeu, synchro du bureau) avant de choisir le défaut.

Chaque gain vérifié au banc, avec la non-régression et le déterminisme. Dans le moteur : sert à tous ses jeux.

**Fait le 10/12 (avant l'étape 3b, la latence passant en premier)** : la mesure de l'appui à l'image (doc 10 : 34 ms
en moyenne, dont 4,6 à 14,2 ms d'attente de l'écran). Le rythme calé sur le rafraîchissement de l'écran, essayé, a
été **retiré** : sous Wine l'affichage ne dit pas où tombe le rafraîchissement, le résultat était pire (doc 10).
Reste : le test sans la synchro du jeu (case « VSync » de l'onglet Video, doc 10), puis l'étape 3b (calculer plus vite), puis
le « retard d'image » (lire la manette plus tard, dans la marge que le calcul laisse : ~2 à 3 ms en combat, plus dans
les menus).

### La décompilation, revue (09/12)

Plus faisable qu'estimé d'abord, mais toujours en dernier recours :
- **Ne décompiler que les fonctions chaudes** : le banc dit où part le temps ; d'habitude 10 à 30 fonctions en
  prennent l'essentiel. Celles-là seulement, peut-être quelques heures à quelques jours (tout le combat : des
  semaines ou plus, taille inconnue).
- **Vérification hors du jeu** : Harry enregistre une fois des combats (états d'entrée et de sortie des fonctions) ;
  On compare ensuite, sans le jeu, la fonction recompilée et la version décompilée sur ces données (identiques
  au bit près). Peu d'allers-retours.
- Le piège : les calculs à virgule de la PS2 n'arrondissent pas comme le PC ; la version décompilée doit garder ses
  règles (`ps2f`), sinon désynchro en ligne.
- Le code recompilé aide (fonctions délimitées, tables de sauts, qui appelle qui, `sc3_addresses.txt`) mais n'a ni
  noms ni types : retrouver le sens de chaque adresse reste le plus long.

### La 3D sur plusieurs cœurs : l'étude (09/12 au soir)

Mesuré en vrais combats (partie de Harry, Measures) : calcul 15 à 18 ms par image, dont hooks 3D 7 à 8,5 ms et code du
jeu 6 à 7,5 ms. Sous 14 ms, aucun manque de son ; à 17-18 ms, 30 à 60 toutes les 2 s. Les démos du banc sont plus
légères (9,3 ms) : le banc ne suffit pas pour cette question, mesurer dans des combats joués.

Détail des hooks 3D (`[sc3:cost3d]`, par image) : chainPart 2,9-3,4 ms (190 appels), rawPart 2,0-2,2 (400-480),
strandPart 1,2-1,5, rawPartTail 1,2-1,5, clipper 0,65, otInsertFixed 0,5-0,6 ; par étape : textures 0,6, ombrage (le
travail du VU) 1,1-1,3, triangles 0,5, vers le rendu 1,1, placement 0,1.

Ce qui peut partir sur d'autres cœurs : l'ombrage et les triangles de chaque partie (calcul pur sur les données du pack,
qui ne changent pas, et une copie de l'en-tête et des os), soit environ 2 à 3,5 ms par image ; pas les recherches de
textures (le cache n'est pas fait pour plusieurs fils), ni le placement dans la liste du jeu (la mémoire du jeu). Une
partie coûte 10 à 20 µs : trop peu pour la couper elle-même ; il faut garder en file toutes les parties de l'image
(leurs entrées copiées au moment du hook), les calculer en parallèle, et attendre la fin du calcul seulement quand le
rendu en a besoin (le vidage des paquets, la fin de l'image). Les dessins gardent leur place : un emplacement réservé
au hook, rempli plus tard. Gain estimé : 2 à 3,5 ms (l'estimation de 4 à 6 ms de 10 était optimiste). Le jeu ne voit
rien de ce travail : déterminisme et netplay intacts.

À faire en une séance dédiée : écrire la file et les fils, puis vérifier image par image avec le robot (captures
avant/après, `sc3_regression.py`), et mesurer en combats joués. En parallèle (le code du jeu, l'autre moitié) : le
scratchpad puis le cache des appels (étapes 2 et 2 bis), prêts et applicables sur le bloc actuel (vérifié).

## Où en est-on

| Étape | État |
|---|---|
| Accélérations sans risque (CRC des chargements, liste des images chargées, mémoire plafonnée) | faites (09/12) |
| Vérifications du moteur sous sanitizers (ASan/UBSan, TSan) : 58 tests sur 58 | faites (09/12) : un vrai bug (réverbération), un test à adapter (scratchpad) |
| Outils : `Bench.bat`, `Robot.bat`, `sc3_regression.py`, `Determinism.bat`, mesures du moteur | prêts (09/12) |
| Partie complète avec Measures, avant le banc | faite (09/12 soir) : films d'aperçu, polices modernes, upscale avec le pack et écriture des mesures corrigés ; reste le combat au budget (14-17 ms de calcul, 58 images/s, petits trous de son) |
| 1. Référence | faite (09/12 au soir) : chiffres dans 10, « Le banc de référence ». Calcul médian 9,3 ms ; ~1 image par seconde au-delà de 25 ms (les pics, à chercher) ; son : ~2 manques par seconde ; sauvegarde d'état 40 ms, 0,8 Mo changés par image |
| 2. Scratchpad | **gardé (10/12)** : −1 ms par image en combat, deux fois moins de manques de son ; rejeux identiques avec et sans lui (116/116). Dans le bloc (02) |
| 2 bis. Cache des appels indirects | **gardé (10/12)** : `DeterminismFight.bat` identique à la référence (116/116) ; partie rapide avec Measures (scratchpad + cache) : calcul médian en combat 13,0 ms (95 % : 15,1), au lieu de 15 à 18 ; son : 448 manques sur 255 relevés (la plupart à 0), au lieu de 30 à 60 toutes les 2 s |
| 3. Registres | **en cours (10/12)**, passé avant la 3D sur plusieurs cœurs ; étude faite, plan en deux temps (3a `__restrict`, 3b variables locales) en fin de document |
| Rollback : pistes 1 (pas de dessin pendant les images rejouées), 3 (autre cœur), 4 (sauvegardes partielles) | notées (09/12), avec le netplay |
| 4. Le reste | selon les chiffres |

### Le scratchpad remis (10/12)

`DeterminismFight.bat` sans le scratchpad : les deux rejeux identiques (116/116), le combat comme l'enregistrement
(mêmes écrans aux mêmes images ; Combat 1 K.O., Combat 2 sortie, Combat 3, Combat 4). Les empreintes diffèrent de
l'enregistrement dès l'image 180 parce que `Record.bat` joue en temps réel (les horloges du moteur dans
l'état) : on compare donc les rejeux entre eux, pas à l'enregistrement. La manette n'y était pour rien (le PC de la
mère de Harry, sans manette Xbox : OK). Avec le scratchpad : 116/116 identiques aux rejeux sans lui. Il est dans le
bloc de compilation (02). Référence : les `fight_1.txt` / `fight_2.txt` du 10/12.

### Scratchpad + cache des appels, en partie jouée (10/12)

Partie rapide de Harry, Measures, 251 relevés en combat (scène 0x8) : calcul médian 12,96 ms (moyenne 12,82, 95 % des
images sous 15,1), dont hooks 3D 5,86, hooks 2D 1,04, chargements 0,37, code du jeu 5,63 ; une image (avec
l'attente) 16,82 ms, donc 60 images/s tenues. Son : 448 manques en tout sur 255 relevés, la médiane à 0 (avant : 30 à
60 toutes les 2 s à 17-18 ms de calcul). Environ 3 ms de calcul gagnés en combat par rapport aux mesures du 09/12 (15
à 18) ; prudence : pas les mêmes combats (le contenu des arènes compte), à confirmer au fil des parties. Restent des
pics (pire image d'un relevé : médiane 29,6 ms) : la prochaine cible avec le multicœur.

### Le pic toutes les 2 secondes (10/12)

Dans la partie du 10/12 (Measures) : une image de 30 à 35 ms toutes les 120 images dans les menus, et en combat 211
des 291 gros pics (24 ms et plus, « game » ~20 ms) séparés d'exactement 2,0 s. Cause probable : le fil qui écrit le
journal du portage (`sc3_log.cpp`) tourne en basse priorité et écrivait par `fwrite(stderr)` : il gardait le verrou
de `stderr` du runtime C pendant que le système le faisait attendre (un tic d'ordonnanceur, ~16 ms sous Windows), et
les lignes de mesure du moteur (`[frame]`, `[latency]`, `[window]`, écrites par `fprintf(stderr)` toutes les 2 s sur
les fils du jeu et de la fenêtre, au même moment que les relevés du portage) attendaient autant (inversion de
priorité). Corrigé : il écrit directement sur la sortie d'erreur (WriteFile / write, sans le verrou de `stderr`), par
morceaux de 64 Ko avec une courte pause (la trace d'un combat ne remplit plus le tuyau du journal) ; les autres fils
de basse priorité du portage (films, recoloration, relevé des textures) passent par lui. À vérifier : une partie avec
Measures, les pics réguliers de 2 s doivent disparaître (et sans Measures, ils ne touchaient que peu le jeu : peu de
lignes).

Vérifié le 10/12 au soir (partie rapide + un combat, Measures) : les pics de 2 s **toujours là** (219 des 302 gros pics
espacés de 2,0 s ; en combat « game » ~23 ms au lieu de ~6, à 2,02 s d'écart). Ce n'était donc pas (seulement) le fil
du journal. Écart de 2,02 s : le rythme des lignes de mesure écrites depuis le fil du jeu (`[frame]` du régulateur, toutes
les 2 s ; `[latency]`, toutes les 120 images) : chacune écrite directement sur stderr (sous Wine, un tuyau vers le
journal et la sortie de Lutris) coûtait l'image ~17 ms. Corrigé : `bozo::app::debug::print` (live_debug.h) envoie
`[frame]`, `[latency]` et `[audio]` au fil du journal du portage (`sink`, posé au démarrage par `sc3_window.cpp`) ;
`bozoengine-log-sink.patch` pour `[latency]`. À revérifier de la même façon.

Revérifié le 10/12 (un combat, Measures) : encore là (72 des 80 gros pics espacés de 2,0 s). Restait une ligne écrite
toutes les 120 images directement depuis le fil du jeu : `[sc3:cost3d]` (sc3_meshes.cpp), et bien d'autres écritures
directes du portage (relevé, `[sc3:rae]`...). Toutes les lignes du portage (`bozo/port`) passent maintenant par
`sc3::log::printf` (le fil du journal) ; `sc3::log::flush()` à la sortie (atexit, une seconde au plus) pour ne pas
perdre les dernières lignes. À revérifier.

**Réglé (10/12 au soir, deux combats, Measures)** : plus aucun pic régulier (7 gros pics « game » en tout, sans rythme,
au lieu de 72 à 219 espacés de 2 s). La pire image d'un relevé : médiane 17,6 ms (avant 29,6 à 31,7) ; 99 % des
images sous 18,9 et 21,7 ms (avant 23 à 25) ; images au-delà d'une image et demie : 1 et 5 (avant 48 à 176) ; son :
8 manques en tout sur 60 relevés (avant 110 sur 75, 644 sur 258) ; images lentes hors combat : 7 (avant 34 à 52).
Calcul médian en combat 14,1 ms. Leçon : sous Wine, une écriture directe sur stderr depuis le fil du jeu coûte une
image ; tout passe par le fil du journal (`sc3::log`, `bozo::app::debug::print`). Comme le relevé F12 et d'autres
lignes du portage s'écrivaient aussi directement, le jeu normal (sans Measures) en profite aussi.

## Nouvel ordre (10/12 au soir) : les registres d'abord

Après les chiffres d’un développeur du Discord RA-E (rollback de SC3 sur PCSX2 : sauvegarde de l'état du combat 0,2 ms, rechargement
0,7-0,8 ms, une image rejouée 1,5 ms ; doc 12), le levier qui compte est la vitesse du code du jeu lui-même (le jeu
normal et le rejeu d'un rollback) : les registres (étape 3) passent avant la 3D sur plusieurs cœurs, qui n'aide que
l'affichage (et que PCSX2 a déjà : MTVU, MTGS). Le jeu tourne déjà bien (calcul ~14 ms en combat, presque plus de
manques de son).

### Étape 3, l'étude du traducteur (10/12)

Le code traduit (`BozoEngine/recompiler/src/emitter.cpp`, compilé par GCC -O2) lit et écrit chaque registre de la
PS2 dans `ctx` (`BZ_D(n)` = `ctx->r[n].ud[0]`). Le compilateur pourrait les garder dans les registres du PC, mais il
ne le peut pas : chaque écriture du jeu en mémoire passe par `memcpy` dans `rdram` (un `uint8_t *`), et pour le
compilateur une écriture par un `uint8_t *` peut toucher n'importe quoi, `ctx` compris. Il relit donc tous les
registres après chaque écriture en mémoire. Essai sur un bout de code du même genre (GCC -O2) : 7 lectures de `ctx`
dans la boucle sans rien, 3 avec `__restrict`.

Le plan, en deux temps, chaque temps vérifié par `DeterminismFight.bat` (référence du 10/12) et mesuré en combat :
- **3a, `__restrict`** : dans la signature des fonctions traduites (`body_0x...(uint8_t *__restrict rdram,
  R5900Context *__restrict ctx, ...)`), dire au compilateur que la mémoire du jeu et le contexte ne se chevauchent
  jamais (c'est vrai). Une ligne dans le traducteur (`bozoengine-restrict.patch`), tout le code traduit à refaire.
  Condition : rien ne doit changer les registres de `ctx` sans passer par `ctx` pendant une fonction traduite (les
  appels qui reçoivent `ctx`, comme `bozo_yield`, restent sûrs : le compilateur relit après eux). À vérifier dans le
  runtime avant : `bozo_memory_slow` (reçoit `rdram` et `rt`, pas `ctx`).
- **3b, les registres en variables locales** (le vrai chantier) : seulement si 3a ne suffit pas ; dans le
  traducteur, chaque bloc garde ses registres en variables locales et les réécrit dans `ctx` avant toute sortie
  (appel, saut hors du bloc, point de contrôle, appel système, fonction du portage).

Les deux à proposer ensuite à BozoEngine (ils servent à tous ses jeux).

**3a fait (10/12), en essai** : `patches/bozoengine-restrict.patch`, `__restrict` sur `ctx` seulement. Pas sur
`rdram` : `bozo_memory_slow` peut rendre un pointeur dans la mémoire du jeu par une autre adresse (ses alias), ce qui
romprait la promesse. Vérifié dans le moteur : seul `bozo_memory_slow` ne reçoit pas `ctx` (et ne le touche pas) ; le
scratchpad n'est pas dans `ctx`. La compilation refait le traducteur puis tout le code du jeu (l'empreinte de
`recompiler/` change). À vérifier : `DeterminismFight.bat` (Measures décoché) contre la référence du 10/12, puis
un combat avec Measures (calcul et « code du jeu » à comparer à 14,1 et 5,7-6,0 ms).

**3a vérifiée (10/12)** : `DeterminismFight.bat` (carte et réglages figés, référence de l'enregistrement du 09/12) :
**OK**, les deux rejeux 116/116 identiques à l'enregistrement, avec scratchpad, cache des appels, journal non bloquant
et `__restrict`. (Lancé depuis Lutris, la fenêtre de commande ne s'affiche pas : le verdict est dans
`debug/bench/verdict.txt`.) Reste à mesurer le gain en combat.

**3a mesurée (10/12, un combat, Measures)** : code du jeu 5,50 ms en médiane (5,54 en moyenne), contre 5,63 à 6,01
dans les parties précédentes de la journée ; calcul 14,0 ms (la 3D, 6,9 ms, varie avec l'arène). Gain modeste,
environ 0,3 à 0,5 ms (5 à 8 % du code du jeu), dans le bruit d'un combat à l'autre mais dans le bon sens ; sans coût
ni risque (déterminisme identique) : **gardé**. Son : 5 manques sur 46 relevés. Le gros du gain des registres reste
à aller chercher avec 3b (les sauvegardes dans `ctx` à chaque instruction restent, `__restrict` n'enlève que les
relectures).

## Étude des pistes avant l'étape 3b (10/12 au soir)

But : ne pas passer à côté d'une piste bien plus rentable que la 3b avant d'engager ce gros chantier. Trois volets :
la latence propre au jeu, le détail du coût par image, et ce que font les meilleurs portages et émulateurs.

### 1. La latence propre au jeu (à mesurer)

Ce que la mesure de l'appui à l'image (doc 10) ne voit pas : combien d'images le jeu lui-même met entre l'image qui lit
l'appui et la première image où il se voit. Repères publics : beaucoup de jeux de combat ont un retard interne de
plusieurs images (Guilty Gear XX AC sur PS2 : 4 images ; Street Fighter III 3rd Strike : ~4 ; Street Fighter V à sa
sortie : 8 ; Tekken 7 : 6 à 8, puis 4-5 ; Soulcalibur VI jugé du même ordre) ; sur PCSX2, les jeux 3D de la PS2
dépassent rarement moins de 6 images, émulation comprise. Aucune mesure publique trouvée pour SC3.

Outil (doc 10, `InputLag.bat`, `sc3_input_lag.py`) : le combat figé rejoué tel quel, puis une fois par sonde avec un
appui en plus là où le joueur 1 ne tient rien ; les images autour de chaque appui capturées et comparées. Mode
déterministe : les images sont identiques jusqu'à ce que l'appui change quelque chose.

Pourquoi c'est la mesure qui décide de la suite : si SC3 a 3 ou 4 images de retard interne, le **run-ahead** (point 3)
peut en retirer une à trois (17 à 50 ms), bien plus que tout le reste réuni (les 34 ms de l'appui à l'image sont en
grande partie ce retard).

Piste en plus, trouvée en route : la fonction du jeu `0x1B4460` (déjà interceptée pour R-AE, `setMotion` dans
sc3_frame.cpp) lance un mouvement d'un combattant. L'image où le mouvement du joueur 1 commence, après l'image qui
lit l'appui, donne la même mesure en partie normale (sans rejeu), pour vérifier l'outil et suivre la latence en jeu.

### 2. Le détail du coût par image en combat (journaux du 10/12)

Calcul par image 14,6 à 17,8 ms en combat (pour 16,7) :
- **hooks 3D 6,4 à 8,7 ms** : `chainPart` ~2,9 ms (156 appels), `strandPart`/`rawPartTail` ~1,45 ms chacun,
  `otInsertFixed` 0,6 ms (528 appels). Étapes mesurées dans `chainPart` : le travail du VU (transformation,
  éclairage) 1,0 à 1,2 ms, le passage au rendu 1,1 à 1,4 ms, les recherches de textures 0,6 ms, les triangles 0,5 ms.
  Le reste (~3 ms) : lecture des paquets et préparation, hors étapes mesurées.
- **code du jeu ~6,3 ms** (cible de la 3b) ; la fonction `0x153ef0` seule ~1,1 à 1,7 ms (2 000 à 3 200 appels par
  image).
- **hooks 2D 0,9 à 2,5 ms** : plus que prévu (le HUD, les polices modernes, les ronds). **Piste nouvelle, peu
  coûteuse** : mesurer quels hooks 2D coûtent, et les alléger (cache par image du texte inchangé, par exemple).
- chargements 0,35 à 0,45 ms, passage au rendu ~0,45 ms.

### 3. Ce que font les meilleurs portages et émulateurs

- **Run-ahead** (RetroArch, auteur Dwedit) : à chaque image, le jeu calcule en cachette quelques images d'avance avec
  l'entrée du moment (sans son ni image), garde l'état, n'affiche que la dernière, puis revient en arrière. Il retire
  le retard interne du jeu (« mieux que la vraie console »). Conditions : des sauvegardes d'état propres et rapides
  (c'est le travail du rollback : pages modifiées seulement, ~0,8 Mo par image chez nous) et un PC assez rapide pour
  calculer 1 + N images par image affichée. Chez nous, une image cachée n'a pas besoin de la 3D ni de la 2D (~7 à
  10 ms épargnées) : il resterait le code du jeu, ~6 ms. Run-ahead de 1 image : ~6 ms de plus par image, donc la 3b
  et la 3D allégée d'abord. Variante « deux instances » : les images cachées sur un autre cœur.
- **Frame delay** (RetroArch, aussi automatique) : lire la manette le plus tard possible dans l'image. Cumulable.
- **3D sur la carte graphique** : le travail du VU (transformation des sommets, éclairage, 1 à 1,2 ms mesurées dans
  `chainPart`) et le passage au rendu sont du calcul que la carte graphique fait presque gratuitement (shaders). Plus
  long à faire que la 3D sur plusieurs cœurs, gain possiblement plus grand ; à étudier quand la 3D sera la priorité.

### Résultat de la mesure du point 1 (10/12)

SC3 montre l'appui **dès l'image qui le lit** (0 image de retard propre, doc 10). Le run-ahead n'a donc rien à
retirer : écarté. La latence restante (34 ms) est entièrement côté PC : la lecture (une demi-image en moyenne), le
calcul et l'affichage. D'où l'ordre retenu ci-dessous (cas « 0 ou 1 image »), après les deux bugs à corriger d'abord
(une arène qui ne charge pas après plusieurs chargements, la musique de la sélection des personnages qui s'arrête :
les joueurs les verront avant 1 ou 2 ms ; et une base sans bug connu avant que la 3b retraduise tout le code).

### Ordre proposé (à valider après la mesure du point 1)

1. Mesurer la latence propre au jeu (`InputLag.bat`).
2. Si elle est de 2 images ou plus : le run-ahead devient le but principal de la réactivité. Le chemin : la 3b
   (calcul plus rapide), les hooks 2D allégés, les sauvegardes d'état rapides (déjà prévues pour le rollback), puis
   le run-ahead d'une image, en option.
3. Si elle est de 0 ou 1 image : la 3b, puis la 3D (plusieurs cœurs ou carte graphique), puis le frame delay.
