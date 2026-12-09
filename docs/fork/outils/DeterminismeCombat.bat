@echo off
rem Soulcalibur III (portage) : la preuve du determinisme sur un vrai combat. La partie que Harry a jouee (enregistrement.txt, Enregistrer.bat) rejouee deux fois, en mode deterministe, sur une copie neuve de la carte ; une empreinte de l etat du jeu toutes les 60 images dans combat_1.txt et combat_2.txt. Ne rien toucher.
cd /d "%~dp0"
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set BOZO_STATE_HASH=60
set SC3_TRACE_SCENE=1
for %%P in (1 2) do (
  if exist "%~dp0robot_cartes" rmdir /s /q "%~dp0robot_cartes"
  xcopy /e /i /q /y "%APPDATA%\SoulCaliburIII_Recomp\resurrected-arcade-edition" "%~dp0robot_cartes" >nul
  if exist "%~dp0combat_captures_%%P" rmdir /s /q "%~dp0combat_captures_%%P"
  mkdir "%~dp0combat_captures_%%P"
  "%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%~dp0robot_cartes" --pad-script "%~dp0enregistrement.txt" --capture-dir "%~dp0combat_captures_%%P" --capture-frames 600,1200,1800,2400,3000,3600,4200,4800,5400,6000,6600,6900,7050 --quit-after 7060 2> "%~dp0combat_%%P.txt"
)
