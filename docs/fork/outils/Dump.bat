@echo off
rem Soulcalibur III (portage) : comme Launch.bat, et exporte les textures affichees dans le dossier dump
cd /d "%~dp0"
set SC3_LANGUAGE=fr
set SC3_NO_DEFLICKER=1
set SC3_TEXTURE_DUMP=%~dp0dump
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" %*
