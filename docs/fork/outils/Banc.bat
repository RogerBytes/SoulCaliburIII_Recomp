@echo off
rem Soulcalibur III (portage) : le banc de mesure. Ne rien toucher : le jeu reste a l ecran titre et joue ses demonstrations (des combats CPU contre CPU dans des arenes differentes, avec leurs chargements), mesure chaque image et se ferme tout seul au bout de 15 minutes.
rem Toujours le meme parcours : les mesures d une version a l autre se comparent. Dans erreur.txt : [frame] [window] (fluidite), [sc3:cost] (ou part le temps), [sc3:fight] (images lentes en combat), [sc3:scene] (les ecrans : la duree des chargements entre deux).
rem A lancer quand le PC ne fait rien d autre (pas pendant un upscale : la carte graphique occupee fausse les mesures).
cd /d "%~dp0"
if not exist "%~dp0journaux" mkdir "%~dp0journaux"
set N=1
:cherche
if exist "%~dp0journaux\journal_%N%.txt" (set /a N+=1 & goto cherche)
if exist "%~dp0erreur.txt" move /y "%~dp0erreur.txt" "%~dp0journaux\journal_%N%.txt" >nul
set SC3_TEXTURE_CACHE_GB=2
set SC3_TRACE_SCENE=1
set SC3_FIGHT_TRACE=1
set SC3_AUDIO_STATS=1
set SC3_SLOW_FRAME_MS=18
set PS2X_FRAME_STATS=1
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --quit-after 54000 %* 2> "%~dp0erreur.txt"
