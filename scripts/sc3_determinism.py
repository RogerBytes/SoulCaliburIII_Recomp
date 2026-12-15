#!/usr/bin/env python3
"""Soulcalibur III's determinism test: a match played once, replayed twice, the same bit for bit (Windows and Linux).

usage:
  scripts/sc3_determinism.py record [--game DIR] [--folder DIR]
  scripts/sc3_determinism.py check  [--game DIR] [--folder DIR] [--runs N]

record: the game in deterministic mode at normal speed (SC3_PACED=1). The memory card and the settings of the moment are
frozen first in <folder>/frozen (the replays always start again from them: never the card of the moment, which every game
changes); player 1's buttons are written frame by frame (SC3_PAD_RECORD) and a hash of the game's state every 60 frames
(BOZO_STATE_HASH). Play a match, then close the game: the reference (frozen/reference.txt) is written.

check: the recorded match replayed (--pad-script) N times (2 by default) from the frozen card and settings, each hash
compared with the reference by the engine (BOZO_STATE_REFERENCE). Verdict: "OK: the same match, bit for bit, as the
recording", or not, with the first frame apart (<folder>/check_N.txt). A test to run before merging a change: it needs
the user's disc, so it cannot run in CI.

--game: the folder of sc3(.exe), the executable and disc.iso (default: the current folder). The executable is the one
found there (SCES_533.12, SLUS_212.16...) unless --elf is given. --folder: where the frozen match lives (default
<user folder>/debug/determinism).
"""

import argparse
import os
import re
import shutil
import subprocess
import sys

CARD_FOLDERS = ('resurrected-arcade-edition',)  # a region's own card folder, when it has one (sc3_region.h kCardFolder)


def user_folder():
    forced = os.environ.get('PS2X_USER_DIR')
    if forced:
        return forced
    if os.name == 'nt':
        return os.path.join(os.environ.get('APPDATA', ''), 'SoulCaliburIII_Recomp')
    data = os.environ.get('XDG_DATA_HOME') or os.path.join(os.path.expanduser('~'), '.local', 'share')
    return os.path.join(data, 'soulcalibur3_recomp')


def program(game):
    for name in ('sc3.exe', 'sc3'):
        path = os.path.join(game, name)
        if os.path.isfile(path):
            return path
    sys.exit(f'no sc3 program in {game}')


def executable(game, given):
    if given:
        return given
    for name in sorted(os.listdir(game)):
        if re.fullmatch(r'S[A-Z]{3}_\d{3}\.\d{2}', name):
            return os.path.join(game, name)
    sys.exit(f'no game executable (SCES_533.12, SLUS_212.16...) in {game}: --elf')


def copy_tree(source, target):
    if os.path.isdir(target):
        shutil.rmtree(target)
    shutil.copytree(source, target)


def run(game, args, env_extra, log, extra):
    env = dict(os.environ, **env_extra)
    command = [program(game), '--elf', executable(game, args.elf), '--iso', os.path.join(game, 'disc.iso')] + extra
    with open(log, 'wb') as out:
        return subprocess.call(command, cwd=game, env=env, stderr=out)


def record(args, game, folder):
    user = user_folder()
    frozen = os.path.join(folder, 'frozen')
    if os.path.isdir(frozen):
        shutil.rmtree(frozen)
    os.makedirs(os.path.join(frozen, 'user'))
    card = next((os.path.join(user, f) for f in CARD_FOLDERS if os.path.isdir(os.path.join(user, f))), None)
    os.makedirs(os.path.join(frozen, 'card'), exist_ok=True)
    if card:
        copy_tree(card, os.path.join(frozen, 'card'))
    for name in ('sc3.ini', 'video.ini', 'input.ini'):
        if os.path.isfile(os.path.join(user, name)):
            shutil.copy2(os.path.join(user, name), os.path.join(frozen, 'user', name))
    cards = os.path.join(folder, 'cards')
    copy_tree(os.path.join(frozen, 'card'), cards)
    log = os.path.join(frozen, 'log.txt')
    print('Play a match, then close the game.')
    run(game, args, {'PS2X_DETERMINISTIC': '1', 'SC3_PACED': '1', 'BOZO_STATE_HASH': '60',
                     'SC3_PAD_RECORD': os.path.join(frozen, 'replay.txt')}, log, ['--card-dir', cards])
    text = open(log, encoding='utf-8', errors='replace').read()
    frames = re.search(r'(\d+) game frames in', text)
    hashes = re.findall(r'\[state\] hash frame (\d+) guest ([0-9a-f]+)', text)
    if not frames or not hashes:
        sys.exit(f'no frame count or no state hash in {log}: the match not recorded')
    quit_after = int(frames.group(1)) + 3
    with open(os.path.join(frozen, 'reference.txt'), 'w', encoding='utf-8') as out:
        out.write('sc3_determinism_reference\n')
        out.write(f'frames {quit_after}\n')
        for frame, value in hashes:
            out.write(f'state {frame} {value}\n')
    print(f'Match recorded and frozen in {frozen} ({quit_after} frames, {len(hashes)} hashes).')


def check(args, game, folder):
    frozen = os.path.join(folder, 'frozen')
    reference = os.path.join(frozen, 'reference.txt')
    if not os.path.isfile(reference):
        sys.exit(f'no frozen match in {frozen}: record one first (record)')
    quit_after = re.search(r'^frames (\d+)', open(reference, encoding='utf-8').read(), re.M).group(1)
    results = []
    for n in range(1, args.runs + 1):
        print(f'Replay {n} of {args.runs}...', flush=True)
        cards, user = os.path.join(folder, 'cards'), os.path.join(folder, 'user_run')
        copy_tree(os.path.join(frozen, 'card'), cards)
        copy_tree(os.path.join(frozen, 'user'), user)
        log = os.path.join(folder, f'check_{n}.txt')
        run(game, args, {'PS2X_DETERMINISTIC': '1', 'BOZO_STATE_HASH': '60', 'BOZO_STATE_REFERENCE': reference,
                         'PS2X_USER_DIR': user},
            log, ['--card-dir', cards, '--pad-script', os.path.join(frozen, 'replay.txt'), '--quit-after', quit_after])
        found = re.findall(r'\[state\] reference: .*', open(log, encoding='utf-8', errors='replace').read())
        line = found[-1] if found else '[state] reference: no verdict (see the log)'
        print(f'  {line}')
        results.append(line.startswith('[state] reference: OK'))
    verdict = ('OK: the same match, bit for bit, as the recording' if all(results)
               else f'NOT OK: see {os.path.join(folder, "check_N.txt")}')
    print(f'\n{verdict}')
    with open(os.path.join(folder, 'verdict.txt'), 'w', encoding='utf-8') as out:
        out.write(verdict + '\n')
    return 0 if all(results) else 1


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('mode', choices=('record', 'check'))
    parser.add_argument('--game', default='.', help='the folder of sc3(.exe), the executable and disc.iso')
    parser.add_argument('--elf', help="the game's executable (default: the one in --game)")
    parser.add_argument('--folder', help='where the frozen match lives (default: <user folder>/debug/determinism)')
    parser.add_argument('--runs', type=int, default=2, help='replays in a check (2 by default)')
    args = parser.parse_args()
    game = os.path.abspath(args.game)
    folder = os.path.abspath(args.folder or os.path.join(user_folder(), 'debug', 'determinism'))
    os.makedirs(folder, exist_ok=True)
    if args.mode == 'record':
        record(args, game, folder)
        return 0
    return check(args, game, folder)


if __name__ == '__main__':
    sys.exit(main())
