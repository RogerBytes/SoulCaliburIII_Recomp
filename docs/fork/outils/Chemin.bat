@echo off
rem Soulcalibur III (portage) : essai du chemin vers un Versus contre l ordinateur (chemin_versus.txt), en mode deterministe, sur une copie neuve de la carte. Une capture toutes les 5 secondes de jeu (chemin_captures), les ecrans dans chemin.txt ; le jeu se ferme tout seul. Ne rien toucher.
cd /d "%~dp0"
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set SC3_TRACE_SCENE=1
if exist "%~dp0robot_cartes" rmdir /s /q "%~dp0robot_cartes"
xcopy /e /i /q /y "%APPDATA%\SoulCaliburIII_Recomp\resurrected-arcade-edition" "%~dp0robot_cartes" >nul
if exist "%~dp0chemin_captures" rmdir /s /q "%~dp0chemin_captures"
mkdir "%~dp0chemin_captures"
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%~dp0robot_cartes" --pad-script "%~dp0chemin_versus.txt" --capture-dir "%~dp0chemin_captures" --capture-frames 300,600,900,1200,1500,1800,2100,2400,2700,3000,3300,3600,3900,4200,4500,4800,5100,5400,5700,6000,6300,6600,6900,7200,7500,7800,8100,8400,8700,9000 --quit-after 9000 2> "%~dp0chemin.txt"
