@echo off
rem Soulcalibur III (portage) : le banc de mesure. Ne rien toucher : le jeu reste a l ecran titre et joue ses demonstrations (des combats CPU contre CPU dans des arenes differentes, avec leurs chargements) et mesure chaque image.
rem 4 passages de 15 minutes a la suite (1 heure), le jeu relance tout seul a chaque fois (meme apres un plantage) : chaque passage a son journal (journaux\journal_N.txt, le dernier dans erreur.txt), comparables entre eux et d une version a l autre. Pour arreter avant : fermer cette fenetre noire.
rem Dans les journaux : [frame] [window] (fluidite), [sc3:cost] (ou part le temps), [sc3:fight] (images lentes en combat), [latency] (reactivite), [state] bench (sauvegardes d etat, 4e passage), [sc3:scene] (les ecrans : la duree des chargements entre deux).
rem A lancer quand le PC ne fait rien d autre (pas pendant un upscale : la carte graphique occupee fausse les mesures).
cd /d "%~dp0"
if not exist "%~dp0journaux" mkdir "%~dp0journaux"
set SC3_TEXTURE_CACHE_GB=2
set SC3_TRACE_SCENE=1
set SC3_FIGHT_TRACE=1
set SC3_AUDIO_STATS=1
set SC3_SLOW_FRAME_MS=18
set PS2X_FRAME_STATS=1
rem La reactivite : le temps entre la lecture de la manette par le jeu et la fin de l image qu il en fait ([latency])
set BOZO_LATENCY=1
set PASSAGE=0
:passage
set /a PASSAGE+=1
set N=1
:cherche
if exist "%~dp0journaux\journal_%N%.txt" (set /a N+=1 & goto cherche)
if exist "%~dp0erreur.txt" move /y "%~dp0erreur.txt" "%~dp0journaux\journal_%N%.txt" >nul
(echo [banc] passage %PASSAGE% sur 4)> "%~dp0erreur.txt"
rem Le 4e passage mesure aussi les sauvegardes d etat en memoire (pour le rollback : leur temps, leur taille, ce qui change d une image a l autre), toutes les 30 s : ses petites saccades ne faussent pas les 3 premiers
if %PASSAGE%==4 set BOZO_STATE_BENCH=1800
"%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --quit-after 54000 %* 2>> "%~dp0erreur.txt"
if %PASSAGE% lss 4 goto passage
