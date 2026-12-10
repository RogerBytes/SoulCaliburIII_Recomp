@echo off
rem Soulcalibur III (port): the determinism proof on a real fight. The recorded match (Record.bat) replayed twice, in deterministic mode, always from the memory card and settings FROZEN on the recording's day (debug\bench\frozen: never the card of the moment, which every game changes). The game itself compares each hash with the recording's reference; the verdict is shown at the end and written in debug\bench\verdict.txt. Touch nothing.
cd /d "%~dp0"
set B=%APPDATA%\SoulCaliburIII_Recomp\debug\bench
set F=%B%\frozen
if not exist "%F%\reference.txt" (
  echo No frozen match in %F%: record one with Record.bat.
  pause
  exit /b 1
)
set QUIT=
for /f "tokens=2" %%A in ('findstr /b /c:"frames " "%F%\reference.txt"') do set QUIT=%%A
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set BOZO_STATE_HASH=60
set BOZO_STATE_REFERENCE=%F%\reference.txt
set SC3_TRACE_SCENE=1
rem The bug watch on too (scene and disc read log, music trace): the match must stay the same bit for bit with it.
set SC3_BUG_WATCH=1
for %%P in (1 2) do (
  echo Replay %%P of 2...
  if exist "%B%\cards" rmdir /s /q "%B%\cards"
  xcopy /e /i /q /y "%F%\card" "%B%\cards" >nul
  if exist "%B%\user_run" rmdir /s /q "%B%\user_run"
  xcopy /e /i /q /y "%F%\user" "%B%\user_run" >nul
  if exist "%B%\fight_captures_%%P" rmdir /s /q "%B%\fight_captures_%%P"
  mkdir "%B%\fight_captures_%%P"
  set PS2X_USER_DIR=%B%\user_run
  "%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%B%\cards" --pad-script "%F%\replay.txt" --capture-dir "%B%\fight_captures_%%P" --capture-frames 600,1200,1800,2400,3000,3600,4200,4800,5400,6000,6600,6900,7050 --quit-after %QUIT% 2> "%B%\fight_%%P.txt"
)
set VERDICT=NOT OK: see fight_1.txt and fight_2.txt
find "[state] reference: OK" "%B%\fight_1.txt" >nul && find "[state] reference: OK" "%B%\fight_2.txt" >nul && set VERDICT=OK: the same match, bit for bit, as the recording
echo.
find "[state] reference:" "%B%\fight_1.txt"
find "[state] reference:" "%B%\fight_2.txt"
echo.
echo ======================================================
echo %VERDICT%
echo ======================================================
echo %VERDICT%> "%B%\verdict.txt"
pause
