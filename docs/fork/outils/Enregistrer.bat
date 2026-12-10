@echo off
rem Soulcalibur III (portage) : enregistrer un match joue a la manette, pour le rejouer a l identique (DeterminismeCombat.bat, et le paquet de test). Le jeu en mode deterministe mais a vitesse normale. Avant de jouer, la carte memoire et les reglages du moment sont FIGES dans debug\banc\fige (le rejeu repartira toujours d eux) ; les boutons du joueur 1 notes image par image ; une empreinte de l etat du jeu toutes les 60 images. Jouer le match, puis fermer le jeu : la reference (fige\reference.txt) est ecrite a la fin.
cd /d "%~dp0"
set U=%APPDATA%\SoulCaliburIII_Recomp
set B=%U%\debug\banc
set F=%B%\fige
if not exist "%B%" mkdir "%B%"
if exist "%F%" rmdir /s /q "%F%"
mkdir "%F%"
xcopy /e /i /q /y "%U%\resurrected-arcade-edition" "%F%\card" >nul
mkdir "%F%\user"
for %%N in (sc3.ini video.ini input.ini) do if exist "%U%\%%N" copy /y "%U%\%%N" "%F%\user\%%N" >nul
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set SC3_PACED=1
set BOZO_STATE_HASH=60
set SC3_TRACE_SCENE=1
set SC3_PAD_RECORD=%F%\replay.txt
if exist "%B%\cartes" rmdir /s /q "%B%\cartes"
xcopy /e /i /q /y "%F%\card" "%B%\cartes" >nul
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%B%\cartes" 2> "%F%\journal.txt"
set FRAMES=0
for /f "tokens=2" %%A in ('findstr /c:"game frames in" "%F%\journal.txt"') do set FRAMES=%%A
set /a QUIT=FRAMES+3
echo sc3_determinism_reference> "%F%\reference.txt"
echo frames %QUIT%>> "%F%\reference.txt"
for /f "tokens=4,6" %%A in ('findstr /c:"[state] hash frame" "%F%\journal.txt"') do echo state %%A %%B>> "%F%\reference.txt"
copy /y "%F%\replay.txt" "%B%\enregistrement.txt" >nul
copy /y "%F%\journal.txt" "%B%\enregistrement_journal.txt" >nul
echo Match enregistre et fige dans %F% (%QUIT% images).
pause
