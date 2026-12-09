@echo off
rem Soulcalibur III (portage) : la preuve du determinisme (pour le rollback). Le robot joue deux fois le debut de son parcours (5 minutes chacune, le jeu se ferme tout seul), sur une copie neuve de la carte a chaque fois, en mode deterministe ; une empreinte de l etat du jeu notee toutes les secondes ([state] hash) dans determinisme_1.txt et determinisme_2.txt.
rem Les deux listes d empreintes doivent etre identiques du debut a la fin. Ne rien toucher pendant les deux passages.
cd /d "%~dp0"
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set BOZO_STATE_HASH=60
set SC3_TRACE_SCENE=1
for %%P in (1 2) do (
  if exist "%~dp0robot_cartes" rmdir /s /q "%~dp0robot_cartes"
  xcopy /e /i /q /y "%APPDATA%\SoulCaliburIII_Recomp\resurrected-arcade-edition" "%~dp0robot_cartes" >nul
  "%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%~dp0robot_cartes" --pad-script "%~dp0robot_menus.txt" --quit-after 18000 2> "%~dp0determinisme_%%P.txt"
)
