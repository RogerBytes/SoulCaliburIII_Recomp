@echo off
rem Soulcalibur III (port): exports the packs' textures into the textures folder (2d and 3d), only the new ones. Leave it on the title screen until "export of the 2D pack done" and "export of the 3D texture pack done" are in the log.
rem Its log: the user folder's logs (as for any game).
cd /d "%~dp0"
set SC3_LANGUAGE=fr
set SC3_NO_DEFLICKER=1
set SC3_TEXTURE_DUMP=%~dp0textures
set SC3_TEXTURE_EXPORT=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" %*
