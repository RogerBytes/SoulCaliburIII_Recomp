@echo off
rem Soulcalibur III (portage) : enregistrer un parcours joue a la manette, pour que le robot le rejoue a l identique (Determinisme.bat). Le jeu en mode deterministe mais a vitesse normale, sur une copie neuve de la carte (la meme que celle du robot). Les boutons du joueur 1 (croix directionnelle et boutons, pas les sticks) notes image par image dans enregistrement.txt, et une empreinte de l etat du jeu toutes les 60 images dans enregistrement_journal.txt (a comparer avec celles du rejeu, DeterminismeCombat.bat). Jouer le parcours, puis fermer le jeu.
rem Le match (enregistrement.txt) et son journal : debug\banc du dossier utilisateur
cd /d "%~dp0"
set D=%APPDATA%\SoulCaliburIII_Recomp\debug\banc
if not exist "%D%" mkdir "%D%"
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set SC3_PACED=1
set BOZO_STATE_HASH=60
set SC3_TRACE_SCENE=1
set SC3_PAD_RECORD=%D%\enregistrement.txt
if exist "%D%\cartes" rmdir /s /q "%D%\cartes"
xcopy /e /i /q /y "%APPDATA%\SoulCaliburIII_Recomp\resurrected-arcade-edition" "%D%\cartes" >nul
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%D%\cartes" 2> "%D%\enregistrement_journal.txt"
