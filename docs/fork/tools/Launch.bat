@echo off
rem Soulcalibur III (port): starts the game with its ELF and its ISO, in French, sharp picture (no anti-flicker filter).
cd /d "%~dp0"
set SC3_LANGUAGE=fr
set SC3_NO_DEFLICKER=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" %*
