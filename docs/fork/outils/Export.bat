@echo off
rem Soulcalibur III (portage) : exporte les textures des packs dans le dossier textures (2d et 3d), seulement les nouvelles. Laisser tourner a l ecran titre jusqu a "export of the 2D pack done" et "export of the 3D texture pack done" dans erreur.txt
cd /d "%~dp0"
if not exist "%~dp0journaux" mkdir "%~dp0journaux"
set N=1
:cherche
if exist "%~dp0journaux\journal_%N%.txt" (set /a N+=1 & goto cherche)
if exist "%~dp0erreur.txt" move /y "%~dp0erreur.txt" "%~dp0journaux\journal_%N%.txt" >nul
set SC3_LANGUAGE=fr
set SC3_NO_DEFLICKER=1
set SC3_TEXTURE_DUMP=%~dp0textures
set SC3_TEXTURE_EXPORT=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" %* 2> "%~dp0erreur.txt"
