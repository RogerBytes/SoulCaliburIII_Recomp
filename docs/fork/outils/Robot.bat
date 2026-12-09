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
set SC3_DETECT=%~dp0sans_hd
set SC3_TRACE_SCENE=1
rem Les sursauts (une image ou un texte qui saute puis revient, [sc3:jump]) et le releve des dessins
set SC3_2D_DUMP=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%~dp0robot_cartes" --pad-script "%~dp0robot_menus.txt" %* 2> "%~dp0erreur.txt"
