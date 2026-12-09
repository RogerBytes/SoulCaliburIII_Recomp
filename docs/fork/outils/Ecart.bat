@echo off
rem Soulcalibur III (portage) : ou deux passages identiques se separent. Le robot joue deux fois le debut de son parcours en mode deterministe (copie neuve de la carte), et la memoire du jeu est ecrite telle quelle aux images ou les empreintes se separent (BOZO_STATE_DUMP), dans etat_1 et etat_2. Ne rien toucher.
cd /d "%~dp0"
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set BOZO_STATE_HASH=60
set BOZO_STATE_DUMP=9720,9780
for %%P in (1 2) do (
  if exist "%~dp0robot_cartes" rmdir /s /q "%~dp0robot_cartes"
  xcopy /e /i /q /y "%APPDATA%\SoulCaliburIII_Recomp\resurrected-arcade-edition" "%~dp0robot_cartes" >nul
  if exist "%~dp0etat_%%P" rmdir /s /q "%~dp0etat_%%P"
  mkdir "%~dp0etat_%%P"
  pushd "%~dp0etat_%%P"
  "%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%~dp0robot_cartes" --pad-script "%~dp0robot_menus.txt" --quit-after 9900 2> "%~dp0etat_%%P\journal.txt"
  popd
)
