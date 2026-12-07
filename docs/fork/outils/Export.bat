@echo off
rem Soulcalibur III (portage) : exporte toutes les textures des packs dans le dossier textures (2d et 3d) (laisser tourner a l ecran titre)
cd /d "%~dp0"
set SC3_LANGUAGE=fr
set SC3_NO_DEFLICKER=1
set SC3_TEXTURE_DUMP=%~dp0textures
set SC3_TEXTURE_EXPORT=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" %*
