@echo off
rem Soulcalibur III (port): the robot. The game plays by itself (robot_menus.txt: the buttons, frame by frame) and writes in its log (robot.txt) where each line of text goes (the game's line and ours, [sc3:place]) and the screens ([sc3:scene]).
rem It plays on a COPY of the memory card (debug\bench\cards): the real save is never touched. The pad is ignored while it plays. Close the game at the end.
rem The same frames every run (the game computes the same way each time, PS2X_DETERMINISTIC): its screenshots compare from one version to the next.
rem The screenshots: the previous run's kept in debug\bench\robot_captures\previous, the new ones in ...\latest (sc3_regression.py compares them).
rem The jumps (a picture or a text that jumps and comes back, [sc3:jump]) and the draw list.
rem Its logs, its card, its screenshots and what the detection finds: the user folder's debug (bench, no_hd).
cd /d "%~dp0"
set D=%APPDATA%\SoulCaliburIII_Recomp\debug\bench
if not exist "%D%" mkdir "%D%"
if exist "%D%\robot.txt" move /y "%D%\robot.txt" "%D%\robot_previous.txt" >nul
if exist "%D%\cards" rmdir /s /q "%D%\cards"
xcopy /e /i /q /y "%APPDATA%\SoulCaliburIII_Recomp\resurrected-arcade-edition" "%D%\cards" >nul
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
if not exist "%D%\robot_captures" mkdir "%D%\robot_captures"
if exist "%D%\robot_captures\previous" rmdir /s /q "%D%\robot_captures\previous"
if exist "%D%\robot_captures\latest" move "%D%\robot_captures\latest" "%D%\robot_captures\previous" >nul
mkdir "%D%\robot_captures\latest"
set SC3_DETECT=%APPDATA%\SoulCaliburIII_Recomp\debug\no_hd
set SC3_TRACE_SCENE=1
set SC3_2D_DUMP=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%D%\cards" --pad-script "%~dp0robot_menus.txt" --capture-dir "%D%\robot_captures\latest" --capture-frames 3600,4500,5400,6300,7200,8100,9000,9900,10800,11700,12600,13500,14400,15300,16200,17100,18000,18900,19800,20700,21600,22500,23400,24300,25200,26100,27000,27900,28800,29700,30600,31500,32400,33300,34200,35100,36000,36900,37800,38700,39600,40500,41400,42300,43200,44100,45000,45900,46800,47700,48600,49500,50400,51300,52200,53100,54000,54900,55800,56700,57600,58500,59400,60300,61200,62100,63000,63900,64800,65700,66600,67500,68400,69300,70200,71100,72000,72900,73800 --quit-after 74400 %* 2> "%D%\robot.txt"
