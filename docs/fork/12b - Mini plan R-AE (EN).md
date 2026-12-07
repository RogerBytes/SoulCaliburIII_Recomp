# SC3 R-AE PC port: where we're heading (short version)

## 1. R-AE lives inside the port
- Players only need their **standard PAL ISO** of Soulcalibur III.
- They build the port **once** from it (the build contains the game's own code, translated, so it can't be shared
  ready-made).
- **R-AE updates without recompiling:** changes to the game's **data** (movesets, costumes, texts: ROOT.OLK and its
  .pkg files) ship as **small patches**, applied when the game loads, like the HD texture and movie packs today.
- Changes to the game's **code** (its executable) would need a rebuild, so they'd rather become C++ fixes inside the
  port, shipped with its updates. That should stay rare.
- **One port version + one R-AE data version** for everyone: easy updates, no modified ISOs circulating, and netplay
  just checks both before a match.

## 2. Netplay first, built to grow
- **Step 1, the foundation:** check that the port is 100% deterministic (same inputs = same match, bit for bit, on
  any PC) and can save/reload its full state fast enough for **rollback** (low, stable ms per frame).
- **Step 2, the skeleton:** the netplay handshake already has room for custom characters, weapons and arenas, even
  though at first it only carries official content. Adding custom content later won't change the netplay.
- **Step 3, netplay itself:** the port's **own built-in, open-source netplay**: a small matchmaking server
  (accounts, lobbies) + direct **P2P** matches, automatic NAT traversal, relay fallback. Same results on every CPU,
  clear desync reports (where the two PCs first differed). First real test case: the characters players make in
  SC3's own creation mode.
- **Step 4, later:** custom content (characters, weapons, arena reskins), then an editor.

## 3. One simple rule: gameplay vs visuals
- **Gameplay** (fighting style, weapon stats, arena collision) must be identical for both players: checked before
  every match.
- **Visuals** (textures, armour meshes, arena look) can differ: they can't cause a desync.
- So a custom character always uses an **official skeleton and move list**; a custom weapon points to an
  **official weapon's stats**; a custom arena starts as a **reskin** of an existing one.

## 4. Your opponent's custom content
- Missing your opponent's custom look? *"Download it (2 MB)? Yes / No."*
  Yes: installed locally. No: you see the official character (e.g. base Siegfried).
- After the match: *"Keep it in your collection?"*
- Setting: always accept / always ask / always refuse.

## 5. Online rules
- **All arenas and all modes allowed.**
- Two match rules: **Free** (everything, bosses included) and **Standard** (no **Abyss, Night Terror, Inferno**).

## 6. Main menu
- A new **Online / Content** page: netplay, import (characters, weapons, arenas), HD packs.
- HD packs (textures, cutscenes) are **not hosted by the project**: the game detects packs the player installs.

Nothing here is meant to happen all at once: even if the bonus features come much later, the netplay is designed
for them from day one.
