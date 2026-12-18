# 0 — Plan d'action : netplay et contenu personnalisé (portage SC3 R-AE)

Ce fichier remplace la lecture croisée des fichiers 1, 2 et 3 : il donne l'ordre des travaux et ce qui doit être
pensé *avant* le netplay, même si ce n'est pas fait tout de suite.

---

## L'idée de base : le « walking skeleton »

On pose d'abord la structure complète **de bout en bout, mais vide** : le netplay sait déjà qu'il existera des
personnages, des armes et des arènes personnalisés, il a leur place dans ses messages, mais au début il ne transporte
que du contenu officiel. Plus tard, ajouter un perso, une arme ou une arène perso = ajouter des valeurs, pas changer
le netplay.

On ne fait **pas** de prototypes d'arènes, d'armes ou de persos avant le netplay. On prévoit seulement **leur place**
dans le protocole réseau, parce que c'est lui qui coûte cher à changer une fois que des joueurs l'utilisent.

---

## R-AE vit dans le portage

- Le joueur n'a besoin que de son **ISO PAL standard** de Soulcalibur III.
- À la **compilation** (`sc3_build.py`), le portage vérifie l'ISO (empreinte de la PAL standard). Le **patch R-AE**
  (fichier de différences type xdelta, fourni par le dev de R-AE, versionné dans le projet) s'applique aux données au
  chargement du jeu ; s'il touche l'exécutable (`SCES_533.12`), cette partie s'applique avant de recompiler.
- **Mises à jour sans recompiler** :
  - le joueur compile **une seule fois**, au départ, à partir de son ISO (le binaire contient le code du jeu de Namco,
    traduit : on ne le distribue pas déjà compilé) ;
  - les changements de **données** de R-AE (movesets, costumes, textes : ROOT.OLK et ses `.pkg`) arrivent en **petits
    patchs** téléchargés, appliqués au chargement du jeu, comme les packs de textures ou les films HD aujourd'hui ;
  - un changement de **code** (l'exécutable) demanderait de recompiler : on le traduit plutôt en correctif C++ dans le
    portage, livré avec ses mises à jour ; ce cas doit rester rare.
- **Pour le netplay**, les deux joueurs doivent avoir la même version du portage **et** la même version des données
  R-AE : les deux sont vérifiées au handshake.
- **Le netplay ne vise que R-AE** (décidé le 11/12) : pas de version pour la PAL, la NTSC, la coréenne ni l'Arcade
  Edition. Les deux joueurs doivent de toute façon avoir le même jeu bit pour bit ; faire le travail une fois par
  version n'apporterait presque rien. Les adresses propres à R-AE restent rangées au même endroit (`sc3_rae.cpp`, comme
  les autres réglages de R-AE) : rien n'empêche quelqu'un d'autre d'étendre le netplay plus tard, mais ce n'est pas
  prévu ici.
- À voir avec le dev : quels fichiers il modifie (ROOT.OLK et ses `.pkg`, l'exécutable ?), avec quels outils, et son
  accord pour intégrer le patch (il contient des données de la version Arcade, qui appartiennent à Namco : un patch
  de différences vaut mieux que des fichiers complets).
- Plus tard, le portage étant du C/C++ recompilé (pas de l'émulation), il pourrait en principe être compilé pour
  d'autres plateformes (Android…) : R-AE suivrait partout. Pas prévu pour l'instant.

## La règle qui simplifie tout : gameplay ≠ visuel

| Type de donnée | Exemples | Doit être identique chez les deux joueurs ? |
|---|---|---|
| **Gameplay** | style de combat (movelist), stats d'arme, collision / murs / ring-out d'une arène | **Oui**, vérifié par un hash avant le match |
| **Visuel** | textures, mesh d'armure, couleurs, décor d'arène | **Non** : si l'adversaire ne l'a pas, il voit l'officiel, le match reste synchro |

Conséquences :
- un **personnage perso** = un squelette et une movelist **officiels** + un habillage libre ;
- une **arme perso** = un visuel libre qui pointe vers une **arme officielle** pour ses stats ;
- une **arène perso** = d'abord un **reskin** d'une arène existante (même collision) ; une vraie nouvelle géométrie,
  beaucoup plus tard.

---

## Étape 1 — Lever le vrai loup : déterminisme et sauvegarde d'état

(09/12) La cible est le rollback directement : le plan, les trois conditions et les estimations sont dans « 14 - À
faire », section « Viser directement le rollback » ; les mesures (réactivité, sauvegarde d'état en mémoire, part de
la logique du combat) dans « 10 - Outils de mesure », `Bench.bat`. La recompilation n'est pas un obstacle (l'état du
jeu est entier dans la mémoire PS2 et les registres, le code est déterministe) ; plan de secours si la logique du
combat est trop lente à rejouer : la décompiler, elle seule.

Avant tout le reste, mesurer :
- le portage est-il **parfaitement déterministe** (mêmes entrées → même match, au bit près, sur deux PC différents) ?
- peut-il **sauvegarder et recharger tout son état** (la mémoire de la PS2 recompilée) assez vite pour le rollback ?
  C'est là que les « ms par image » comptent : il faut que ça tienne plusieurs fois par image.

- les calculs à virgule donnent-ils **exactement le même résultat sur tous les processeurs** (Intel, AMD,
  générations différentes) ? EdgeGuard (l'outil netplay de la communauté, pour les émulateurs) a eu ce problème : deux
  PC aux processeurs différents ne calculaient pas le début du combat pareil.

Si la réponse est non, le reste attend : c'est la fondation.

### Où on en est (09/12) et la prochaine vérification : deux PC différents, avant de concevoir le netplay

Prouvé sur le PC de Harry : une partie jouée (menus, Versus contre l'ordinateur, combat) rejouée depuis ses seuls
appuis donne la même partie, à chaque empreinte (116/116, « 10 - Outils de mesure »). **Pas encore prouvé : sur un
autre PC.** À vérifier avant de concevoir le netplay, parce que la réponse change sa conception (une compilation
imposée et identique pour tous, des calculs à virgule à surveiller selon le processeur…).

La procédure (n'importe qui qui possède le jeu, de préférence avec un processeur d'une autre marque : AMD contre
Intel ; la VM Windows de Harry ne compte pas, elle utilise son processeur) :
1. Même version des deux côtés : le même commit du fork, compilé depuis la même ISO (vérifier l'empreinte SHA-256
   du fichier ISO des deux côtés).
2. Harry lui envoie `recording.txt` (sa partie, 5 Ko), la carte mémoire de départ du test (le dossier
   `resurrected-arcade-edition` de sa carte) et `DeterminismFight.bat` (régler `--quit-after` sur la partie).
3. Il lance `DeterminismFight.bat` sans rien jouer et renvoie `fight_1.txt`.
4. Comparer ses empreintes `[state] hash` à celles de `recording_log.txt` : identiques → prouvé sur deux
   PC ; sinon la première image différente, puis `BOZO_STATE_DUMP` à cette image des deux côtés pour voir quels
   octets diffèrent (`Ecart.bat`).
5. Vérifie en même temps si deux compilations faites sur deux PC donnent le même jeu (sinon : compilation
   reproductible ou carte d'identité, plus bas).

**Le dossier de test à envoyer (09/12) : `sc3_verification.py package`** — à part, en anglais, le plus léger
possible : `sc3.exe`, `SCES_533.12`, `sc3_symbols.txt` (sans lui le jeu s'arrête au démarrage), `disc.iso`,
`packs/` (liens durs : pas de place en plus sur le même disque), la partie (`replay.txt`), la carte de départ
(`card/`), la référence (`reference.txt` : SHA-256 et empreintes), `Verification.bat`, `README.txt`. L'autre
double-clique sur `Verification.bat` : deux rejeux (son propre dossier utilisateur dans le dossier de test,
`PS2X_USER_DIR`, rien écrit ailleurs) ; **le jeu compare lui-même** chaque empreinte à la référence
(`BOZO_STATE_REFERENCE`, `bozoengine-state-reference.patch`) et écrit à la fin `[state] reference: OK …` ou l'image
où ils se séparent ; le `.bat` lit ces lignes (`find`), affiche « VERDICT OK » ou « VERDICT NOT OK » et écrit
`RESULT.txt`, le seul fichier à renvoyer (verdict, processeur `[sc3] cpu`, lignes de comparaison, empreintes des
deux rejeux). Pas de PowerShell (absent sous Wine, et Harry n'en veut pas) : marche sous Windows comme sous Wine.
Commande, sur le PC de Harry :
`cd ~/Games/soul-calibur-3/drive_c/Games && python3 "SC3 RAE 03/tools/sc3_verification.py" package "SC3 RAE 03" "SC3 Determinism Test"`.
Contrôle chez Harry avant l'envoi : lancer `Verification.bat` dans le dossier de test ; il vérifie en plus que la
partie ne dépend pas des réglages graphiques ni du pack HD (le dossier de test a son propre dossier utilisateur).

**Contrôle chez Harry (09/12) : VERDICT OK** — dans le dossier de test (ses réglages de jeu, mais ni pack HD de
textures, ni vidéos HD, ni ses réglages graphiques), les deux rejeux identiques à sa partie : 116 empreintes sur 116.
La partie ne dépend donc pas des packs HD ni de l'affichage, seulement des réglages du jeu (`sc3.ini`). Processeur :
AMD Ryzen 7 3800X. Le paquet est prêt : refaire `package` (dossier propre), le compresser
(`zip -r -1 "SC3 Determinism Test.zip" "SC3 Determinism Test"`), l'envoyer. Résultats des autres PC à noter ici
(processeur, système, verdict).

| Processeur | Système | Verdict |
|---|---|---|
| AMD Ryzen 7 3800X (Harry) | Linux, Proton | OK (116/116) |
| Intel Core i7-10750H (autre PC, `determinism/RESULT1.txt`) | — | OK (116/116, les deux rejeux) |
| Intel Core i3-7020U (PC de la tante de Harry, 10/12) | Windows | OK (116/116, les deux rejeux) |
| (4e test, 18/12 : paquet court `SC3 Determinism Test Short`, version actuelle, en avance rapide) | — | en attente |

**09/12 : prouvé entre AMD et Intel** — la même partie, au bit près, sur deux PC de marques de processeur
différentes. Les résultats suivants s'ajoutent dans `docs/fork/determinism/` (`README.md`).

**L'outil (09/12) : `tools/sc3_verification.py`** — le paquet et le verdict, sans rien comparer à la main.
1. Chez Harry, après une partie enregistrée (`Record.bat`, attendre 5-10 s après la fin du match avant
   Alt+F4) : `python3 tools/sc3_verification.py prepare "<dossier du jeu>"`. Il écrit dans le dossier du jeu :
   - `verification_carte\` : la carte mémoire de départ, copiée du préfixe ;
   - `verification_reference.txt` : la référence (SHA-256 de `sc3.exe`, `SCES_533.12`, `disc.iso`,
     `recording.txt` ; durée de la partie ; les empreintes de l'état du jeu notées pendant la partie) ;
   - `Verification.bat` : le seul lanceur pour l'autre personne (deux rejeux sur une copie neuve de la carte, son
     processeur, son système et les SHA-256 de ses fichiers notés par PowerShell dans
     `verification_resultat.txt`) ;
   - `VERIFICATION_README.txt` : ses consignes, en anglais et en français.
2. Contrôle du paquet chez Harry : lancer `Verification.bat` une fois, puis
   `python3 tools/sc3_verification.py check "<dossier du jeu>"` doit dire OK (sous Wine, pas de PowerShell : la
   version est « non vérifiée », c'est normal ici).
3. Envoyer tout le dossier du jeu (sauf `disc.iso` : l'autre met la sienne, même version).
4. L'autre lance `Verification.bat` et renvoie `verification_resultat.txt`, `fight_1.txt`, `fight_2.txt`.
5. Harry les pose dans un dossier avec `verification_reference.txt`, puis `check` sur ce dossier : même version ?
   ses deux rejeux identiques entre eux ? identiques à la partie de référence d'ici ? → « VERDICT : OK — même
   partie, au bit près, sur ce PC », ou la première image différente (puis `BOZO_STATE_DUMP` à cette image des
   deux côtés, comme `Ecart.bat`). Testé le 09/12 sur une copie du dossier : le cas OK, et le cas PAS OK (ISO
   différente, première différence trouvée).

Variante plus simple, et meilleure pour commencer (idée de Harry, 09/12) : **le même exécutable des deux côtés**.
Harry envoie son dossier de jeu compilé (sans `disc.iso` ni le pack HD : environ 4 Go, surtout `packs/`) à quelqu'un
qui possède le jeu (Zephix) ; celui-ci y met sa propre ISO de la même version (`disc.iso`, même empreinte SHA-256)
et lance `DeterminismFight.bat`. Seule différence alors : le PC (le processeur) — une divergence vient de là, pas
de la compilation. En privé seulement (l'exécutable et les packs contiennent le jeu traduit), jamais en public. La
question « deux compilations donnent-elles le même jeu » se teste ensuite à part (procédure ci-dessus).

D'où vient le déterminisme (09/12) : le jeu lui-même l'est très probablement (un combat ne dépend que des appuis) ;
le risque est dans ce que le moteur met à la place de la console (horloge réelle, fils, durée des chargements :
`PS2X_DETERMINISTIC=1` les remplace par une horloge virtuelle image par image)
(09/12 : dans le lanceur fenêtré, c'est le « temps réel » qui compte : aperçus vidéo, horloge du son et fil de
surveillance du son suivent le PC. Pour les tests, `PS2X_DETERMINISTIC=1` le coupe. Pour le netplay, il faudra un
jeu en temps réel dont ce que le jeu voit ne dépend pas de l'horloge du PC : le son joué au rythme du PC sans toucher
à l'état du jeu ; les films hors des combats. Et rien de ce que la carte graphique dessine ne doit revenir au jeu :
l'éclat du soleil lisait la profondeur de l'image affichée — différente selon le moment et les réglages graphiques
de chaque joueur ; coupé en mode déterministe, le soleil compté visible. Plus tard, si besoin, un test de
visibilité calculé par le portage sur les positions des personnages, le même chez les deux joueurs) et dans la traduction (calculs à
virgule à la manière de la PS2, `ps2f` ; pas d'options du compilateur qui les changent). `Determinism.bat` vérifie
les deux.

### Les réglages du portage qui touchent la mémoire du jeu (09/12, à régler avant le netplay)

Le contrôle du dossier de test chez Harry, lancé avec un dossier utilisateur vide (réglages par défaut au lieu de son
`sc3.ini`) : mêmes écrans à l'image près, mais l'état du jeu différent dès l'image 60, puis le combat parti
ailleurs. Certaines options du portage écrivent dans la mémoire du jeu ou changent ce qu'il calcule (langue, mode
d'interface Moderne/Standard et sa caméra en combat, triches, passage des logos…). En netplay, elles devront être
**identiques chez les deux joueurs, ou imposées** pendant une partie en ligne : en faire la liste (lesquelles
touchent la mémoire, lesquelles ne font que dessiner) et les mettre dans le handshake ou les fixer. Le dossier de
test emporte maintenant les réglages de l'enregistrement (`sc3.ini`, `video.ini`, `input.ini`, sans les packs HD).

### Le même jeu des deux côtés (09/12)

Chaque joueur compile depuis son propre disque (`sc3.exe` contient le code du jeu : jamais distribué). Une empreinte
de `sc3.exe` ne suffit pas : deux compilations identiques diffèrent par la date et les chemins inscrits dedans.
- **Compilation reproductible** : sans date ni chemins (options du compilateur et de l'éditeur de liens), deux
  compilations identiques donnent le même fichier au bit près.
- **Carte d'identité du jeu**, inscrite à la compilation : commit du projet, patches du moteur, version du
  compilateur, empreinte de l'exécutable du disque. Comparée au début d'une partie en ligne : différente, pas de
  partie.
- **Pendant la partie** : les deux jeux s'échangent régulièrement l'empreinte de leur état (comme
  `BOZO_STATE_HASH`) ; une différence dit la désynchro et l'image où elle commence (comme GGPO).

## Étape 2 — Le squelette du protocole (à figer avant le netplay)

1. **Le message d'inventaire du handshake** : chaque joueur envoie la liste de ce qu'il utilise. Chaque entrée :
   - un **type** : `personnage`, `arme`, `arène` (la liste accepte d'autres types plus tard) ;
   - un **identifiant** ;
   - un **hash gameplay** et un **hash visuel** ;
   - une **taille** (en octets, pour le transfert éventuel).
2. **Le canal de transfert** de pair à pair, avec le choix **Oui / Non** côté joueur.
3. **Les règles de repli** :
   - visuel refusé ou manquant → on charge l'officiel ;
   - gameplay différent → le match est refusé (avec un message clair).
4. **La règle du match** (Libre / Standard sans boss) dans le handshake.
5. **Les numéros de version** : version du build (les deux joueurs doivent avoir exactement le même) et version du
   format de contenu (`config.json`), avec des emplacements déjà prévus pour les options futures (calques, textures
   multiples…), même vides.
6. **Les garde-fous de sécurité** sur tout fichier reçu :
   - un zip ne peut rien écrire hors de son dossier ;
   - taille maximale ;
   - rien n'est jamais exécuté ;
   - squelette vérifié (structure des os intacte) ;
   - contenu invalide ou fichier manquant → repli silencieux sur l'officiel.
7. **Le schéma `config.json` figé** dès maintenant, champs obligatoires :
   - ID du squelette, ID de la movelist officielle (et ID de l'arme officielle pour les stats) ;
   - offsets des pièces d'armure `[X, Y, Z, Rot, Scale]` ;
   - chemins des textures (`.png` / `.dds`) et des meshs ;
   - emplacements vides pour les options futures (calques / decals, textures multiples).
8. **Le chargeur de dossier de test** : le moteur charge un personnage bonus perso à partir d'un `config.json` écrit à
   la main, avec une texture de test fluo pour vérifier que le remplacement marche.

## Étape 3 — Le netplay, avec les persos créés du jeu

- **Architecture** : un petit serveur d'annuaire (comptes, identifiants uniques, salons, mise en relation ; il ne
  fait pas tourner le jeu, il consomme très peu) + combats en **P2P** direct pour une latence minimale, traversée des
  box par **UDP hole punching** (ou un SDK qui le fait), sans que les joueurs ouvrent de ports, et un **relais de
  secours** quand le P2P échoue (certaines box et la 4G).
- **Notre propre netplay, intégré et libre** : pas de dépendance à EdgeGuard (code fermé, distribué par lien privé :
  si son dev arrête ou change tout, notre netplay casserait, et on ne pourrait ni reprendre son code ni le livrer).
  On s'inspire de son expérience seulement.
- **Rollback** + option de délai d'entrée.
- **Rapports de désynchronisation** utiles : ils montrent où les deux PC ont divergé pour la première fois.
- **Raccourcis de manette** (ex. L1 = A+B) actifs seulement en combat, jamais dans les menus ; un bouton maintenu ne
  compte jamais comme un deuxième appui dans les écrans de sélection.
- **Premier vrai contenu** : les personnages créés dans le **mode création de SC3** (leur sauvegarde et leur
  utilisation complète en jeu sont encore à finir dans le portage ; l'assignation des styles officiels, elle, marche). Ils existent déjà, les joueurs
  voudront les utiliser en VS en ligne, et ils passent par tout le squelette (inventaire, hash, transfert, Oui/Non).
  Le squelette est donc testé avec du vrai contenu, sans rien inventer.

## Étape 4 — Le contenu personnalisé (plus tard)

Ce ne sont que de nouvelles valeurs pour des types déjà prévus :
- formats de fichiers des persos, armes, arènes (`.zip` / `.sc3char` avec `config.json`), décompressés **une seule
  fois** à l'import ;
- chargeurs correspondants ;
- **liste bonus extensible** : on passe par la section des **personnages bonus** pour dépasser les 10 cases d'origine ;
  le moteur scanne le dossier local des persos décompressés au démarrage et remplit la liste ; l'écran de sélection a
  des cases fixes, il faudra une page à défilement ;
- templates Blender à os verrouillés + script de validation à l'export ;
- plus tard, l'éditeur.

---

## La carte mémoire en ligne (09/12, vérifié)

Les déblocages (personnages, arènes, armes), les options et les personnages créés sont sur la carte mémoire (les
sauvegardes « tout débloqué + persos créés » qui circulent pour SC3 le montrent). Deux cartes différentes = deux jeux
différents = désynchro (même leçon que SC2 en ligne sur Dolphin : cartes à désactiver, sinon désynchro immédiate).

- **Une carte netplay standard, identique pour tous**, fournie par le portage (pas tirée de la sauvegarde du
  joueur) : tout débloqué, options par défaut.
- **Jamais écrite pour de bon** (le jeu peut quand même écrire, ses options par exemple) : le moteur n'a pas de carte en lecture seule ; chaque partie en ligne repart d'une
  copie neuve de la carte netplay (comme `Determinism.bat`), jetée à la fin. Le jeu la reçoit par `--card-dir`
  (option déjà là). La vraie sauvegarde du joueur n'est jamais touchée (SC3 a en plus un bug connu de corruption de
  sa sauvegarde quand on efface sur la carte une sauvegarde plus ancienne que la sienne).
- **La carte netplay ne contient que ce qui vient du disque R-AE** (déblocages, options par défaut) : elle ne
  change jamais, on n'y écrit rien.
- **Les personnages créés vivent à part**, dans nos propres fichiers (format simple, sans les limites de la carte).
  Chacun envoie les siens avant le combat ; le portage les place directement dans la mémoire du jeu, là où le jeu
  range ses personnages après avoir lu la carte : le jeu les voit comme venus de la carte, la carte n'est pas
  touchée. Même esprit que la « liste bonus extensible » (dossier local lu au démarrage).
  - À trouver : où le jeu range les personnages créés en mémoire (comparer la mémoire avec et sans un personnage :
    un enregistrement suffit).
  - L'injection à la même image des deux côtés, avant le combat (déterminisme), réglée par le handshake.
  (Voir « Le contenu de l'adversaire en netplay ».)
- **Les réglages qui changent le combat** (durée et nombre de rounds, règle Libre / Standard…) : fixés par celui qui
  crée la partie, envoyés à l'autre, dans le handshake.

---

## Replays et spectateurs (09/12, après le netplay)

Le déterminisme est prouvé (09/12 : une partie de Harry, menus et combat contre l'ordinateur, rejouée depuis ses
seuls appuis, identique à chaque empreinte), et l'enregistreur existe (`SC3_PAD_RECORD`, `Record.bat`). D'où :
- **Replays** : un match entier tient dans les appuis (environ 5 Ko) ; rejoué à l'identique pour le revoir,
  l'analyser, l'archiver (tournois).
- **Spectateurs et direct** : les appuis des deux joueurs envoyés aux spectateurs avec quelques secondes de délai ;
  chacun recalcule le match chez lui (fluide, dans sa propre résolution), sans vidéo à transmettre.
- **Un spectateur tiers sans ralentir les joueurs** (idée de Harry) :
  - les joueurs n'envoient au spectateur que leurs appuis **confirmés** (ceux que le rollback ne corrigera plus),
    à part, hors du chemin critique : quelques octets par image, sans attente ; rien ne change pour leur partie ;
  - le spectateur joue avec quelques secondes de retard, donc sans rollback (il n'a que des appuis sûrs) : image
    fluide, dans sa résolution et ses réglages ;
  - un spectateur peut relayer les appuis à d'autres (ou un petit relais en ligne) : les joueurs n'envoient qu'une
    fois, quel que soit le nombre de spectateurs ;
  - le commentateur d'un tournoi est un spectateur comme un autre, qui filme son propre écran (OBS) pour le direct ;
  - le fichier de replay est la même chose : les appuis gardés.
- À ajouter à l'enregistreur : les deux joueurs, la carte netplay et les personnages créés, la carte d'identité du
  jeu (même version pour rejouer), l'image de départ du match (rejouer depuis une sauvegarde d'état plutôt que
  depuis l'allumage).

---

## Communauté et présence Discord (09/12, pour plus tard)

- **Pour échanger** : Discord, là où sont déjà les joueurs de Soul Calibur (serveur Legacy Calibur, Zephix,
  EdgeGuard) ; demander un salon « PC port » sur Legacy Calibur plutôt que créer un serveur à part. Matrix/Element
  est meilleur sur le principe (ouvert, auto-hébergeable) mais cette communauté n'y est pas.
- **Le netplay ne dépend ni de Discord ni de Matrix** : recherche d'adversaire, salon et connexion dans le portage,
  open source, sans compte obligatoire.
- **Présence Discord** (« joue à SC3 R-AE », bouton « Rejoindre ») : en option, après le netplay. C'est au portage
  de la fournir (le pont ne fait que transmettre). Sous Wine/Proton, le jeu ne voit pas Discord directement : un
  pont existe déjà, rpc-bridge (EnderIce2, licence MIT), installé dans le préfixe comme un service Windows (rien sur
  le système) ; wine-discord-ipc-bridge en est l'ancêtre. Une version Linux native du portage parlerait à Discord
  sans pont.

---

## Modes en ligne

- **Aucune limite d'arènes ni de modes de jeu.**
- Deux règles de match au choix, annoncées dans le salon :
  - **Libre** : tout est autorisé, boss compris ;
  - **Standard** : les trois boss (**Abyss, Night Terror, Inferno**) sont interdits ; tout le reste est autorisé.
- La règle choisie fait partie du **handshake** : les deux joueurs doivent avoir la même, sinon le match ne part pas
  (à prévoir dans le squelette du protocole, étape 2).

## Le contenu de l'adversaire en netplay

1. Avant le match, le handshake compare les inventaires.
2. S'il manque l'apparence d'un perso (ou d'une arme, d'une arène) adverse :
   « Votre adversaire utilise un personnage personnalisé (2 Mo). Le télécharger ? »
   - **Oui** : transfert direct, installation locale ;
   - **Non** : on voit l'officiel (le Siegfried de base, l'arène d'origine…).
3. Dans tous les cas, les données de gameplay sont échangées et vérifiées : le match reste synchronisé.
4. Après le match, si on avait accepté : « Garder ce personnage dans votre collection ? » → Oui : il rejoint la liste
   bonus ; Non : supprimé.
5. Réglage netplay : **Toujours accepter / Toujours demander / Toujours refuser**.

---

## Menu principal : une page « En ligne / Contenu »

Une entrée du menu principal qui regroupe :
- **Netplay** (salons, mise en relation) ;
- **Import** de persos, armes, arènes ;
- **Packs** (textures HD, cinématiques HD) : le jeu détecte les packs que le joueur a placés lui-même.

## Packs HD : le côté légal (à faire relire)

Les textures et cinématiques upscalées dérivent de l'œuvre de Namco. Ne pas les héberger réduit nettement le risque,
mais un bouton « télécharger » intégré qui pointe dessus peut quand même être vu comme facilitant leur diffusion,
selon les pays. Le plus sûr :
- **aucun lien intégré** au projet ;
- le jeu **détecte** simplement un pack placé par le joueur ;
- à terme, un **outil qui génère l'upscale** à partir du disque du joueur.

---

## Ordre résumé

0. R-AE dans le portage (ISO PAL standard, compilée une fois ; données R-AE en petits patchs, sans recompiler), avec
   l'accord du dev.
1. Déterminisme (y compris entre processeurs) + sauvegarde d'état (mesurer).
2. Squelette du protocole (inventaire à 3 types, règle du match, transfert Oui/Non, repli, versions, sécurité).
3. Netplay avec les persos créés du jeu.
4. Contenu personnalisé : persos, puis armes, puis arènes (reskins), puis éditeur.

## Prochaine étape

Préparer les questions pour le dev de R-AE : ce qu'il aimerait voir (contenu, netplay, menus), en lui précisant de
rester raisonnable : même si les bonus ne sont pas faits tout de suite, le squelette les prévoit dès le départ.

## Le rollback de SC3 sur PCSX2 : les conseils d’un développeur (10/12, Discord RA-E, salon #recomp-decomp)

Un développeur du Discord RA-E (qui préfère ne pas être cité) a ajouté un netplay avec rollback (8 images) à SC3 (AE/PAL) sur **PCSX2** (pas en natif : son code ne se
reprend pas, ses solutions oui). Il propose de partager ses problèmes et solutions. Ce qu'il a dit :
- le déterminisme est tout : trouver tous les générateurs de nombres aléatoires et les remettre où ils en étaient après
  un rollback (chez nous : leur état est dans la mémoire du jeu, que nos états couvrent ; 4 PC identiques bit à bit) ;
- ses chiffres pour SC3 : sauvegarde de l'état du combat 0,2 ms (médiane), rechargement 0,7-0,8 ms, une image
  rejouée 1,5 ms. Nous : sauvegarde complète 40 ms (36 Mo) ; le code du jeu ~5,7 ms par image (plus la 3D) ;
- son graphique « de l'appui à l'image » : SC3 sous PCSX2 36 ms aujourd'hui, dont une image entière de retard de la
  manette (propre à SC3), 13,8 ms avec son correctif. Chez nous, `[latency]` (lecture de la manette à la fin de
  l'image) : 3,5 à 3,9 ms.
Questions posées (réponses à noter ici) : ce que couvre son « état du combat » (quelles zones, VU/GS/SPU ?), comment il
rejoue une image en 1,5 ms (sans dessin ni son ?), d'où vient l'image de retard de la manette (le jeu lui-même, donc
nous aussi, ou PCSX2) et comment il l'a corrigée.

Le choix (Harry) : le netplay sera **intégré au portage, natif et open source**, sans passer par un outil extérieur ;
ses pistes s'ajoutent aux nôtres, elles ne les remplacent pas. Ce qu'il faut viser pour un netplay « pro » : sauvegarde
et rechargement sous la milliseconde, 7-8 images rejouées dans une seule, retard d'entrée réglable ; puis la connexion
(NAT, relais), la robustesse (paquets perdus, désynchronisation détectée), le confort (salons, ping, spectateurs).

**Sa deuxième réponse (10/12)** :
- il sauvegarde et recharge **toute** la PS2 émulée (RAM de l'EE, de l'IOP, du SPU2, état du GS, des VU, du VIF, des
  timers), mais **seulement les pages qui ont changé** : « le plus gros gain ». Chez nous : ~0,8 Mo changés par image
  sur 32 Mo (banc du 09/12), soit environ 200 pages de 4 Ko. Piste propre au natif : marquer les pages écrites dans
  les fonctions d'écriture mémoire du code traduit (`ops_mem.h`, un bit par page) au lieu de comparer ou de protéger
  la mémoire ;
- générateurs aléatoires : rien de surprenant, **mais le jeu tire des nombres aléatoires pendant ses boucles
  d'attente** (idle / wait) : sur un émulateur, leur nombre dépend de la vitesse du PC, d'où des désynchronisations ;
  il faut trouver ce comportement et le couper. Chez nous, en mode déterministe (`PS2X_DETERMINISTIC`), le jeu suit sa
  propre horloge : les rejeux sont identiques sur 4 PC de vitesses très différentes (Ryzen 7 3800X, i7-10750H,
  i3-7020U), donc ces boucles tournent le même nombre de fois. À retenir pour le netplay : il devra tourner en mode
  déterministe (pas sur l'horloge du PC), et la réponse est à revérifier en jeu en ligne (attente des entrées de
  l'autre joueur).
Questions à lui poser : comment il repère les pages changées (protection mémoire, comparaison ?) et où est la boucle
d'attente qui tire les nombres aléatoires dans SC3 (adresse ou fonction).
