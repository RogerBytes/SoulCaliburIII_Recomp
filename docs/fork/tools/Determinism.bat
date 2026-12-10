@echo off
rem Soulcalibur III (port): the determinism check on the menus (for rollback). The robot plays the start of its route twice (5 minutes each, the game closes by itself), on a fresh copy of the memory card each time, in deterministic mode; a hash of the game's state written every second ([state] hash) in determinism_1.txt and determinism_2.txt.
rem Both lists of hashes must be the same from start to end. Touch nothing during the two runs.
rem Its logs, its card and its screenshots: debug\bench in the user folder
cd /d "%~dp0"
set D=%APPDATA%\SoulCaliburIII_Recomp\debug\bench
if not exist "%D%" mkdir "%D%"
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set BOZO_STATE_HASH=60
set SC3_TRACE_SCENE=1
for %%P in (1 2) do (
  if exist "%D%\cards" rmdir /s /q "%D%\cards"
  xcopy /e /i /q /y "%APPDATA%\SoulCaliburIII_Recomp\resurrected-arcade-edition" "%D%\cards" >nul
  "%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%D%\cards" --pad-script "%~dp0robot_menus.txt" --quit-after 18000 2> "%D%\determinism_%%P.txt"
)
