@echo off
rem Soulcalibur III (portage) : lance le jeu avec son ELF et son ISO, en francais, image nette (sans filtre anti-scintillement)
cd /d "%~dp0"
set SC3_LANGUAGE=fr
set SC3_NO_DEFLICKER=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" %*
