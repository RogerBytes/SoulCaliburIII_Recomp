@echo off
rem Soulcalibur III (portage) : la preuve du determinisme sur un vrai combat. Le match enregistre (Enregistrer.bat) rejoue deux fois, en mode deterministe, toujours depuis la carte memoire et les reglages FIGES du jour de l enregistrement (debug\banc\fige : jamais la carte du moment, que chaque partie change). Le jeu compare lui-meme chaque empreinte a la reference de l enregistrement et le verdict s affiche a la fin. Ne rien toucher.
cd /d "%~dp0"
set B=%APPDATA%\SoulCaliburIII_Recomp\debug\banc
set F=%B%\fige
if not exist "%F%\reference.txt" (
  echo Pas de match fige dans %F% : refaire un enregistrement avec Enregistrer.bat.
  pause
  exit /b 1
)
set QUIT=
for /f "tokens=2" %%A in ('findstr /b /c:"frames " "%F%\reference.txt"') do set QUIT=%%A
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set BOZO_STATE_HASH=60
set BOZO_STATE_REFERENCE=%F%\reference.txt
set SC3_TRACE_SCENE=1
for %%P in (1 2) do (
  echo Rejeu %%P sur 2...
  if exist "%B%\cartes" rmdir /s /q "%B%\cartes"
  xcopy /e /i /q /y "%F%\card" "%B%\cartes" >nul
  if exist "%B%\utilisateur" rmdir /s /q "%B%\utilisateur"
  xcopy /e /i /q /y "%F%\user" "%B%\utilisateur" >nul
  if exist "%B%\combat_captures_%%P" rmdir /s /q "%B%\combat_captures_%%P"
  mkdir "%B%\combat_captures_%%P"
  set PS2X_USER_DIR=%B%\utilisateur
  "%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%B%\cartes" --pad-script "%F%\replay.txt" --capture-dir "%B%\combat_captures_%%P" --capture-frames 600,1200,1800,2400,3000,3600,4200,4800,5400,6000,6600,6900,7050 --quit-after %QUIT% 2> "%B%\combat_%%P.txt"
)
set VERDICT=PAS OK : voir combat_1.txt et combat_2.txt
find "[state] reference: OK" "%B%\combat_1.txt" >nul && find "[state] reference: OK" "%B%\combat_2.txt" >nul && set VERDICT=OK : le meme match, bit pour bit, que l enregistrement
echo.
find "[state] reference:" "%B%\combat_1.txt"
find "[state] reference:" "%B%\combat_2.txt"
echo.
echo ======================================================
echo %VERDICT%
echo ======================================================
echo %VERDICT%> "%B%\verdict.txt"
pause
