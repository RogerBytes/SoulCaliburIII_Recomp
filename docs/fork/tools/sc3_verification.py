#!/usr/bin/env python3
"""Soulcalibur III (port): the determinism test for other PCs.

  python3 sc3_verification.py package "<game folder>" "<test folder>" [--with-disc]
      Makes the folder to send, on its own and in English: sc3.exe, sc3_symbols.txt, packs
      (hard links: no extra space on the same disk), the match (replay.txt), the starting memory card (card), the
      settings (user), the reference (reference.txt: SHA-256 of the files, the match's length, its state hashes),
      Verification.bat (two replays; the game itself compares each replay with the reference, BOZO_STATE_REFERENCE:
      VERDICT OK / NOT OK, and RESULT.txt to send back; Windows and Wine) and README.txt.
      The match, its card and its settings come from debug/bench/frozen (Record.bat freezes them before the match is
      played), never from the player's card of the moment.
      (18/12) The tester's own disc: disc.iso and SCES_533.12 are no longer in the folder (no game data sent); the
      tester copies his own (the same R-AE 0.3 PAL disc: reference.txt holds their SHA-256). --with-disc: put in as
      before (a check here). The replays run in fast forward (as fast as the PC goes) at the lowest render scale: the
      verdict rests on the game's state hashes, not on the pictures. A short match (one round, Record.bat) makes a test
      of a minute or two.
"""
import hashlib
import os
import re
import shutil
import sys

HASH_LINE = re.compile(r'\[state\] hash frame (\d+) guest ([0-9a-f]{16})')


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            h.update(block)
    return h.hexdigest().upper()


def state_hashes(path):
    out = {}
    if os.path.exists(path):
        with open(path, encoding='utf-8', errors='replace') as f:
            for line in f:
                m = HASH_LINE.search(line)
                if m:
                    out[int(m.group(1))] = m.group(2)
    return out


def card_folder(game):
    # The prefix's user folder: <prefix>/drive_c/users/<user>/AppData/Roaming/SoulCaliburIII_Recomp/resurrected-arcade-edition
    drive_c = os.path.abspath(os.path.join(game, '..', '..'))
    users = os.path.join(drive_c, 'users')
    if os.path.isdir(users):
        for user in sorted(os.listdir(users)):
            p = os.path.join(users, user, 'AppData', 'Roaming', 'SoulCaliburIII_Recomp', 'resurrected-arcade-edition')
            if os.path.isdir(p):
                return p
    return None


def record_folder(game):
    # Record.bat writes the match in the user folder's debug/bench (09/12; before, beside the game).
    card = card_folder(game)
    if card:
        bench = os.path.join(os.path.dirname(card), 'debug', 'bench')
        if os.path.exists(os.path.join(bench, 'recording.txt')) or os.path.isdir(os.path.join(bench, 'frozen')):
            return bench
    return game


TEST_BAT = r"""@echo off
rem Soulcalibur III R-AE (PC port) - determinism test. Double-click; touch nothing until it says DONE.
rem The game itself compares each replay with the reference match (BOZO_STATE_REFERENCE): works on Windows and Wine.
cd /d "%~dp0"
echo.
echo Soulcalibur III R-AE - determinism test
echo The game replays a recorded match twice by itself, in fast forward (a minute or two). Do not touch anything.
echo.
if not exist "%~dp0disc.iso" goto nodisc
if not exist "%~dp0SCES_533.12" goto nodisc
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set BOZO_STATE_HASH=60
set BOZO_STATE_REFERENCE=%~dp0reference.txt
set SC3_TRACE_SCENE=1
set PS2X_USER_DIR=%~dp0user
rem Fast forward the whole time, as fast as the PC goes, at the lowest render scale: the verdict is the game's state
rem hashes, not the pictures (deterministic mode: no real time in the game, whatever its speed).
set PS2X_FAST_FORWARD=unlimited
set PS2X_FAST_FORWARD_AT=0-100000
set PS2X_RENDER_SCALE=1
for %%P in (1 2) do (
  echo Replay %%P of 2...
  if exist "%~dp0card_copy" rmdir /s /q "%~dp0card_copy"
  xcopy /e /i /q /y "%~dp0card" "%~dp0card_copy" >nul
  "%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%~dp0card_copy" --pad-script "%~dp0replay.txt" --quit-after QUIT 2> "%~dp0run_%%P.txt"
)
set VERDICT=VERDICT NOT OK - see RESULT.txt
find "[state] reference: OK" "%~dp0run_1.txt" >nul && find "[state] reference: OK" "%~dp0run_2.txt" >nul && set VERDICT=VERDICT OK - same match, bit for bit, on this PC
echo %VERDICT%> "%~dp0RESULT.txt"
echo Please send this file (RESULT.txt) back. Thank you!>> "%~dp0RESULT.txt"
echo.>> "%~dp0RESULT.txt"
find "[sc3] cpu" "%~dp0run_1.txt">> "%~dp0RESULT.txt"
find "[state] reference:" "%~dp0run_1.txt">> "%~dp0RESULT.txt"
find "[state] reference:" "%~dp0run_2.txt">> "%~dp0RESULT.txt"
find "[state] hash" "%~dp0run_1.txt">> "%~dp0RESULT.txt"
find "[state] hash" "%~dp0run_2.txt">> "%~dp0RESULT.txt"
find "sc3:" "%~dp0run_1.txt">> "%~dp0RESULT.txt"
echo.
find "[state] reference:" "%~dp0run_1.txt"
find "[state] reference:" "%~dp0run_2.txt"
echo.
echo ======================================================
echo %VERDICT%
echo ======================================================
echo.
if exist "%~dp0RESULT.txt" (echo DONE. Please send back the file RESULT.txt from this folder.) else (echo DONE. Please send back run_1.txt and run_2.txt from this folder.)
rem The verdict shown in a window everywhere (Lutris and other launchers run this script with no console window).
if exist "%~dp0RESULT.txt" start "" notepad "%~dp0RESULT.txt"
pause
exit /b 0
:nodisc
echo disc.iso and SCES_533.12 are missing from this folder.
echo Copy them here from your own Soulcalibur III R-AE 0.3 PAL recomp folder, then run this file again.
pause
exit /b 1
"""

TEST_README = """Soulcalibur III - Resurrected Arcade Edition, native PC port: determinism test
==============================================================================

Thank you for helping! This checks that the game computes exactly the same match on your PC
as on mine, which online play with rollback needs.

1. Unzip this folder anywhere.
2. Copy your own disc.iso and SCES_533.12 (Soulcalibur III R-AE 0.3 PAL, the files your recomp
   uses) into this folder. They are not included: no game data is shared.
3. Double-click Verification.bat.
   The game opens and replays a recorded match by itself, twice, in fast forward (a minute or two).
   Do not touch anything while it runs. It closes by itself.
4. At the end, RESULT.txt opens in Notepad: its first line is VERDICT OK or VERDICT NOT OK.
5. Send me back that file, RESULT.txt (it is in this folder), whatever the verdict.

Nothing is installed and nothing is written outside this folder.
"""


def link_or_copy(src, dst):
    try:
        os.link(src, dst)
    except OSError:
        shutil.copy2(src, dst)


def frozen_folder(game):
    # Record.bat (10/12) freezes the card and the settings of the recording's day in debug/bench/frozen, with the
    # match (replay.txt) and its log (log.txt): the package takes them from there.
    folder = os.path.join(record_folder(game), 'frozen')
    return folder if os.path.exists(os.path.join(folder, 'log.txt')) else None


def package(game, out, with_disc=False):
    frozen = frozen_folder(game)
    record = os.path.join(frozen, 'replay.txt') if frozen else os.path.join(record_folder(game), 'recording.txt')
    log = os.path.join(frozen, 'log.txt') if frozen else os.path.join(record_folder(game), 'recording_log.txt')
    if not os.path.exists(record) or not os.path.exists(log):
        sys.exit('no recorded match (Record.bat: debug/bench/frozen, or recording.txt and recording_log.txt)')
    hashes = state_hashes(log)
    if not hashes:
        sys.exit('the recording log has no hashes ([state] hash)')
    frames = 0
    with open(log, encoding='utf-8', errors='replace') as f:
        for line in f:
            m = re.search(r'\[window\] (\d+) game frames in', line)
            if m:
                frames = int(m.group(1))
    quit_after = max(frames, max(hashes)) + 3
    card = os.path.join(frozen, 'card') if frozen else card_folder(game)
    if not card:
        sys.exit('no memory card found in the prefix')
    if os.path.exists(out):
        shutil.rmtree(out)
    os.makedirs(os.path.join(out, 'packs'))
    # the symbol map: the game stops without it; the disc and its ELF only with --with-disc (the tester's own otherwise)
    for name in ('sc3.exe', 'sc3_symbols.txt') + (('SCES_533.12', 'disc.iso') if with_disc else ()):
        link_or_copy(os.path.join(game, name), os.path.join(out, name))
    for name in sorted(os.listdir(os.path.join(game, 'packs'))):
        link_or_copy(os.path.join(game, 'packs', name), os.path.join(out, 'packs', name))
    shutil.copy2(record, os.path.join(out, 'replay.txt'))
    shutil.copytree(card, os.path.join(out, 'card'))
    # The player's settings (sc3.ini: language, interface mode, cheats…; video.ini; input.ini): some port options
    # change what the game keeps in memory, so the test runs with the recording's. Not the HD packs.
    os.makedirs(os.path.join(out, 'user'))
    for name in ('sc3.ini', 'video.ini', 'input.ini'):
        src = os.path.join(frozen, 'user', name) if frozen else os.path.join(os.path.dirname(card), name)
        if os.path.exists(src):
            shutil.copy2(src, os.path.join(out, 'user', name))
            print(f'settings: {name}')
    with open(os.path.join(out, 'reference.txt'), 'w', encoding='ascii', newline='\n') as ref:
        ref.write('sc3_determinism_reference\n')
        for name in ('sc3.exe', 'SCES_533.12', 'disc.iso', 'replay.txt'):
            print(f'hashing {name}...', flush=True)
            src = os.path.join(out, name) if name in ('sc3.exe', 'replay.txt') or with_disc else os.path.join(game, name)
            ref.write(f'sha256 {name} {sha256(src)}\n')
        ref.write(f'frames {quit_after}\n')
        for frame in sorted(hashes):
            ref.write(f'state {frame} {hashes[frame]}\n')
    with open(os.path.join(out, 'Verification.bat'), 'w', newline='\r\n', encoding='ascii') as f:
        f.write(TEST_BAT.replace('QUIT', str(quit_after)))
    with open(os.path.join(out, 'README.txt'), 'w', newline='\r\n', encoding='ascii') as f:
        f.write(TEST_README)
    size = sum(os.path.getsize(os.path.join(r, n)) for r, _, ns in os.walk(out) for n in ns)
    print(f'test folder: {out} ({size / 1e9:.1f} GB, {len(hashes)} hashes, a match of {quit_after} frames)')
    print('Zip it and send it as it is. To check it here first: copy disc.iso and SCES_533.12 into it and run '
          'Verification.bat (remove them before zipping).' if not with_disc else
          'Zip it and send it as it is. To check it here first: run Verification.bat in that folder.')


def main():
    args = [a for a in sys.argv[1:] if a != '--with-disc']
    if len(args) == 3 and args[0] == 'package':
        package(args[1], args[2], with_disc='--with-disc' in sys.argv)
        return
    sys.exit(__doc__)


if __name__ == '__main__':
    main()
