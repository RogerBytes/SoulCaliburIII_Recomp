@echo off
rem Soulcalibur III (port): the benchmark. Touch nothing: the game stays on the title screen and plays its demos (CPU against CPU fights in different stages, with their loads) and measures every frame.
rem 4 runs of 15 minutes in a row (1 hour), the game started again by itself each time (even after a crash): each run has its log (debug\bench\bench_N.txt, in the user folder), comparable with each other and from one version to the next. To stop earlier: close this black window.
rem In the logs: [frame] [window] (smoothness), [sc3:cost] (where the time goes), [sc3:fight] (slow frames in fights), [latency] (reactivity), [state] bench (state saves, 4th run), [sc3:scene] (the screens: how long the loads between them take).
rem Run it while the PC does nothing else (not during an upscale: a busy graphics card skews the measures).
rem Reactivity: the time from the game reading the pad to the end of the frame it makes from it ([latency]).
rem The 4th run also measures the state saves in memory (for rollback: their time, their size, what changes from one frame to the next), every 30 s: its small hitches do not skew the first 3.
cd /d "%~dp0"
set D=%APPDATA%\SoulCaliburIII_Recomp\debug\bench
if not exist "%D%" mkdir "%D%"
set SC3_TEXTURE_CACHE_GB=2
set SC3_TRACE_SCENE=1
set SC3_FIGHT_TRACE=1
set SC3_AUDIO_STATS=1
set SC3_SLOW_FRAME_MS=18
set PS2X_FRAME_STATS=1
set BOZO_LATENCY=1
rem Without the title screen's films (every other time the intro film, every other time a demo): fight demos only
set SC3_NO_MOVIES=1
set RUN=0
:run
set /a RUN+=1
set N=1
:find
if exist "%D%\bench_%N%.txt" (set /a N+=1 & goto find)
(echo [bench] run %RUN% of 4)> "%D%\bench_%N%.txt"
if %RUN%==4 set BOZO_STATE_BENCH=1800
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --quit-after 54000 %* 2>> "%D%\bench_%N%.txt"
if %RUN% lss 4 goto run
