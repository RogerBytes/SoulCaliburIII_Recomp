@echo off
rem Soulcalibur III (port): the game's own input lag (how many frames between the frame that reads a press and the first picture it changes), measured on the frozen match (Record.bat). The match replayed once as recorded, then once per probe with one extra press (debug\bench\frozen\input_lag, made by tools\sc3_input_lag.py prepare), at normal speed, a small window, the pictures around each press captured. The comparison: tools\sc3_input_lag.py compare (writes debug\bench\input_lag_result.txt). About 8 minutes. Touch nothing.
cd /d "%~dp0"
set B=%APPDATA%\SoulCaliburIII_Recomp\debug\bench
set F=%B%\frozen
set L=%F%\input_lag
set C=%B%\input_lag_captures
if not exist "%L%\probes.txt" (
  echo No probes in %L%: run tools\sc3_input_lag.py prepare on %F% first.
  pause
  exit /b 1
)
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set SC3_PACED=1
set PS2X_WINDOW_MODE=windowed
set PS2X_WINDOW_SIZE=960x540
if exist "%C%" rmdir /s /q "%C%"
mkdir "%C%"
set BASE=
set QUIT=0
for /f "tokens=1,2" %%A in ('findstr /b /c:"baseline " "%L%\probes.txt"') do set BASE=%%B
for /f "tokens=3" %%A in ('findstr /v /b /c:"baseline " "%L%\probes.txt"') do set QUIT=%%A
echo Baseline (the match as recorded)...
call :run baseline "%F%\replay.txt" %BASE% %QUIT%
for /f "tokens=1,3,4" %%A in ('findstr /v /b /c:"baseline " "%L%\probes.txt"') do (
  echo Probe %%A...
  call :run probe_%%A "%L%\probe_%%A.txt" %%C %%B
)
echo.
echo Done: the captures are in %C%.
echo Done> "%C%\done.txt"
pause
exit /b 0

:run
if exist "%B%\cards" rmdir /s /q "%B%\cards"
xcopy /e /i /q /y "%F%\card" "%B%\cards" >nul
if exist "%B%\user_run" rmdir /s /q "%B%\user_run"
xcopy /e /i /q /y "%F%\user" "%B%\user_run" >nul
set PS2X_USER_DIR=%B%\user_run
mkdir "%C%\%1"
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%B%\cards" --pad-script %2 --capture-dir "%C%\%1" --capture-frames %3 --quit-after %4 --lockstep 2> "%C%\%1.txt"
exit /b 0
