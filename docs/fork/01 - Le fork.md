# 01 · Le fork

## Le projet

- **Projet principal** : `TheBozos/SoulCaliburIII_Recomp` (remote `upstream`), portage PC natif de Soulcalibur III
  par recompilation statique du code PS2 en C++, sur le moteur **BozoEngine**.
- **Le fork** : `RogerBytes/SoulCaliburIII_Recomp` (remote `origin`), travail de Harry seul. Le but est de faire
  entrer son travail dans le projet principal, pas de le remplacer ; ce qui n'y trouverait pas sa place continue de
  vivre dans le fork.
- **Vocabulaire** : « engine » = BozoEngine (le moteur, commun à plusieurs jeux) ; « portage » = le code propre à
  Soulcalibur III (`bozo/port/`, `bozo/sc3_settings.cpp`…).

## Les branches

| Branche | Rôle |
|---|---|
| `rae-support` | La branche de travail : tout le fork, documentation comprise. Le dossier du jeu est compilé depuis elle. |
| `sauvegarde-avant-fusion` (174d9f3) | Point de retour d'avant la fusion avec le projet principal. |
| `pr/…` | Une branche par PR vers le projet principal, partie de `upstream/master`. Jamais de `docs/fork/` dedans. |
| `test/widescreen-v3` | Essai combinant `pr/widescreen-v3` et `pr/rae03-widescreen`. |

PR préparées, pas encore fusionnées : 16:9 (`pr/widescreen-v3`, lien de comparaison prêt), langue
(`pr/language-setting`), film du logo, films HD, boutons (`pr/buttons`), films et sous-titres (`film-subtitles`), R-AE
(`pr/rae03-widescreen`), outils de coût (diagnostic). Plus les correctifs du moteur (voir 02). Les PR s'ouvrent par un
lien pré-rempli que Harry clique (l'API GitHub de TheBozos n'est pas accessible depuis la session de travail).

## Règles de travail

- **Commits** : `git -c user.name=Harry -c user.email=noreply@rogerbytes.com`, sans ligne `Co-Authored-By` ni lien de
  session. Les descriptions de PR n'ont pas de « Generated with ».
- **Ne jamais modifier `bozo/port/sc3_addresses.txt`** (la table des adresses du jeu).
- **« On discute »** : rien n'est modifié avant la validation de Harry. Une fois validé, tout est fait d'un coup.
- **Après un changement de code** : le bloc de compilation complet (02), avec seulement un bref « j'ai fait ci, ça ».
- **Ne jamais toucher le HUD des combats.** Une correction doit marcher dans toutes les langues, avec ou sans pack HD.
- **Menu des modes** : verrouillé (rien ne bouge à l'horizontale, polices jamais touchées) : les quatre menus
  principaux ont été longs à régler.
- **Interface** : chaque correction appartient à un seul mode (Moderne ou Standard, voir 04).
- **Fichiers du PC** : seulement les dossiers que Harry indique ; jamais de recherche sur tout le disque.
- **Tenir à jour** le dictionnaire des textures (07) et le journal (13).

## À remonter dans BozoEngine (projet du moteur)

Ce qui sert à tous les jeux du moteur et devrait y être proposé :

- le calage de l'horloge (`anchor()` sur l'heure prévue : la dérive des images en retard, voir 10) ;
- les outils de coût (`[sc3:cost]`, `[sc3:cost3d]`, `[sc3:costloop]`) ;
- le multithreading de la conversion 3D (piste, gain estimé 4 à 6 ms par image) ;
- le rollback (jeu en ligne, voir 12) ;
- le correctif des options vidéo (`registerVideoOptions`, une option de portage dans l'onglet Vidéo) ;
- les remplacements dérivés (`bozoengine-recolour.patch` : `TextureReplacements::setDerived`, une HD faite par le
  portage pour une texture sans fichier) ;
- les mesures pour le netplay (`bozoengine-measures.patch` : `BOZO_LATENCY`, `BOZO_STATE_BENCH`) ;
- la vitesse des chargements (`bozoengine-speed.patch` : CRC-32 huit octets à la fois, liste des images chargées
  débarrassée des recouvertes) ;
- la réverbération sans dépassement (`bozoengine-reverb.patch` : `mul15` sur 64 bits, le claquement d'un écho fort) ;
- le cache des appels indirects (`bozoengine-call-cache.patch`, avec son test) et le scratchpad sur place
  (`bozoengine-scratchpad.patch`, avec le testeur d'instructions qui met RAM et scratchpad d'un seul bloc), une fois
  mesurés.

**Pull requests prévues vers BozoEngine (09/12)** : la liste, et l'ordre (se remettre d'abord à jour avec la branche officielle) : 14 - À faire, « Soir du 09/12 ».
