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
rem (Values passed in variables, not as call arguments: cmd splits arguments at commas.)
for /f "usebackq tokens=1,2,3" %%A in ("%L%\probes.txt") do (
  if "%%A"=="baseline" (set BASE=%%B) else (set QUIT=%%C)
)
echo Baseline (the match as recorded)...
set RUN=baseline
set REPLAY=%F%\replay.txt
set FRAMES=%BASE%
set QUITAT=%QUIT%
call :run
for /f "usebackq tokens=1,2,3,4" %%A in ("%L%\probes.txt") do if not "%%A"=="baseline" call :probe %%A %%C %%D
echo.
echo Done: the captures are in %C%.
echo Done> "%C%\done.txt"
pause
exit /b 0

:probe
echo Probe %1...
set RUN=probe_%1
set REPLAY=%L%\probe_%1.txt
set QUITAT=%2
rem %3 is cut at the first comma: the frames come from the probe's line again.
for /f "usebackq tokens=1,4" %%A in ("%L%\probes.txt") do if "%%A"=="%1" set FRAMES=%%B
call :run
exit /b 0

:run
if exist "%B%\cards" rmdir /s /q "%B%\cards"
xcopy /e /i /q /y "%F%\card" "%B%\cards" >nul
if exist "%B%\user_run" rmdir /s /q "%B%\user_run"
xcopy /e /i /q /y "%F%\user" "%B%\user_run" >nul
set PS2X_USER_DIR=%B%\user_run
mkdir "%C%\%RUN%"
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%B%\cards" --pad-script "%REPLAY%" --capture-dir "%C%\%RUN%" --capture-frames %FRAMES% --quit-after %QUITAT% --lockstep 2> "%C%\%RUN%.txt"
exit /b 0
