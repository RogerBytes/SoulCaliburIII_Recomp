SC3 test bench (PCSX2 against the port), Linux. Nothing here changes the everyday game: each run has its own folder in
runs/ (its memory card, the port's user folder and log), the results go to results/.

Step 1, a boot compared (no button):

  cd ~/sc3-bench && python3 probe.py && python3 port.py && python3 compare.py

- probe.py: PCSX2 (the AppImage, ~/AppImages/pcsx2.appimage, its own settings in ~/.config/PCSX2) boots the game with
  no button and notes each screen with the game's frame counter, then closes (about a minute). Result:
  results/pcsx2_probe.txt.
- port.py: the port (the Lutris game's folder, its GE-Proton runner and prefix, through umu in the Lutris Flatpak)
  boots the same way, with the game's original settings (4:3, Standard, the publisher's film, no Modern start-up, no quick saves, no HD
  movies, no upscaling, no HD texture pack), deterministic, and closes by itself at frame 3000. Result:
  results/port_probe.txt. python3 port.py --show prints the command without running it.
- compare.py: the two side by side, screen by screen (how long each one lasts in each). Result: results/compare.txt.

Both start with the same memory card: an empty one by default, or --card <card.ps2 or port card folder> given to both
(probe.py and port.py).

ps2_memcard.py: moves saves between a .ps2 card and a port card folder (list, check, import, export, selftest).
Do not touch anything while a run goes on.
