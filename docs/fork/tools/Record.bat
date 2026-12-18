@echo off
rem Soulcalibur III (port): record a match played with the pad, to replay it identically (DeterminismFight.bat, and the test package). The game in deterministic mode but at normal speed. Before playing, the memory card and the settings of the moment are FROZEN in debug\bench\frozen (the replay always starts again from them); player 1's buttons written frame by frame; a hash of the game's state every 60 frames. Play the match, then close the game: the reference (frozen\reference.txt) is written at the end.
cd /d "%~dp0"
set U=%APPDATA%\SoulCaliburIII_Recomp
set B=%U%\debug\bench
set F=%B%\frozen
if not exist "%B%" mkdir "%B%"
if exist "%F%" rmdir /s /q "%F%"
mkdir "%F%"
xcopy /e /i /q /y "%U%\resurrected-arcade-edition" "%F%\card" >nul
mkdir "%F%\user"
for %%N in (sc3.ini video.ini input.ini) do if exist "%U%\%%N" copy /y "%U%\%%N" "%F%\user\%%N" >nul
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set SC3_PACED=1
set BOZO_STATE_HASH=60
set SC3_TRACE_SCENE=1
set SC3_PAD_RECORD=%F%\replay.txt
if exist "%B%\cards" rmdir /s /q "%B%\cards"
xcopy /e /i /q /y "%F%\card" "%B%\cards" >nul
echo Starting the game (sc3.exe)...
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%B%\cards" 2> "%F%\log.txt" > "%F%\out.txt"
set CODE=%ERRORLEVEL%
echo sc3.exe exit code %CODE%> "%F%\exit.txt"
echo sc3.exe ended, exit code %CODE%.
for %%S in ("%F%\log.txt") do if %%~zS==0 echo The game wrote nothing to its log: it did not start. See %F%\exit.txt and out.txt.
set FRAMES=0
for /f "tokens=2" %%A in ('findstr /c:"game frames in" "%F%\log.txt"') do set FRAMES=%%A
set /a QUIT=FRAMES+3
echo sc3_determinism_reference> "%F%\reference.txt"
echo frames %QUIT%>> "%F%\reference.txt"
for /f "tokens=4,6" %%A in ('findstr /c:"[state] hash frame" "%F%\log.txt"') do echo state %%A %%B>> "%F%\reference.txt"
copy /y "%F%\replay.txt" "%B%\recording.txt" >nul
copy /y "%F%\log.txt" "%B%\recording_log.txt" >nul
echo Match recorded and frozen in %F% (%QUIT% frames).
pause
