@echo off
rem Soulcalibur III (portage) : le robot. Le jeu se joue tout seul (robot_menus.txt : les boutons, image par image) et note dans erreur.txt la place de chaque ligne de texte (la ligne du jeu et la notre, [sc3:place]) et les ecrans ([sc3:scene]).
rem Il joue sur une COPIE de la carte memoire (robot_cartes) : la vraie sauvegarde n est jamais touchee. La manette est ignoree pendant qu il joue. Fermer le jeu a la fin.
cd /d "%~dp0"
if not exist "%~dp0journaux" mkdir "%~dp0journaux"
set N=1
:cherche
if exist "%~dp0journaux\journal_%N%.txt" (set /a N+=1 & goto cherche)
if exist "%~dp0erreur.txt" move /y "%~dp0erreur.txt" "%~dp0journaux\journal_%N%.txt" >nul
if exist "%~dp0robot_cartes" rmdir /s /q "%~dp0robot_cartes"
xcopy /e /i /q /y "%APPDATA%\SoulCaliburIII_Recomp\resurrected-arcade-edition" "%~dp0robot_cartes" >nul
set SC3_TEXTURE_CACHE_GB=2
rem Les memes images a chaque passage (le jeu calcule pareil d une fois a l autre, PS2X_DETERMINISTIC) : ses captures se comparent d une version a l autre
set PS2X_DETERMINISTIC=1
rem Les captures : celles du passage d avant gardees dans robot_captures\precedente, les nouvelles dans robot_captures\derniere (sc3_regression.py les compare)
if not exist "%~dp0robot_captures" mkdir "%~dp0robot_captures"
if exist "%~dp0robot_captures\precedente" rmdir /s /q "%~dp0robot_captures\precedente"
if exist "%~dp0robot_captures\derniere" move "%~dp0robot_captures\derniere" "%~dp0robot_captures\precedente" >nul
mkdir "%~dp0robot_captures\derniere"
set SC3_DETECT=%~dp0sans_hd
set SC3_TRACE_SCENE=1
rem Les sursauts (une image ou un texte qui saute puis revient, [sc3:jump]) et le releve des dessins
set SC3_2D_DUMP=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%~dp0robot_cartes" --pad-script "%~dp0robot_menus.txt" --capture-dir "%~dp0robot_captures\derniere" --capture-frames 3600,4500,5400,6300,7200,8100,9000,9900,10800,11700,12600,13500,14400,15300,16200,17100,18000,18900,19800,20700,21600,22500,23400,24300,25200,26100,27000,27900,28800,29700,30600,31500,32400,33300,34200,35100,36000,36900,37800,38700,39600,40500,41400,42300,43200,44100,45000,45900,46800,47700,48600,49500,50400,51300,52200,53100,54000,54900,55800,56700,57600,58500,59400,60300,61200,62100,63000,63900,64800,65700,66600,67500,68400,69300,70200,71100,72000,72900,73800 --quit-after 74400 %* 2> "%~dp0erreur.txt"
