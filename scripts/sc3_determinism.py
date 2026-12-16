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
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

CARD_ROOTS = ('', 'resurrected-arcade-edition')
CONFIG_PATHS = {'input.ini': 'PS2X_INPUT_CONFIG', 'video.ini': 'PS2X_VIDEO_CONFIG'}


def user_folder():
    forced = os.environ.get('PS2X_USER_DIR')
    if forced:
        return Path(forced)
    if os.name == 'nt':
        return Path(os.environ['APPDATA']) / 'SoulCaliburIII_Recomp'
    data = os.environ.get('XDG_DATA_HOME') or Path.home() / '.local' / 'share'
    return Path(data) / 'soulcalibur3_recomp'


def program(game):
    for name in ('sc3.exe', 'sc3'):
        path = game / name
        if path.is_file():
            return path
    sys.exit(f'no sc3 program in {game}')


def executable(game, given):
    if given:
        return given
    for path in sorted(game.iterdir()):
        if re.fullmatch(r'S[A-Z]{3}_\d{3}\.\d{2}', path.name) and path.is_file():
            return path
    sys.exit(f'no game executable (SCES_533.12, SLUS_212.16...) in {game}: --elf')


def snapshot(user, target):
    target.mkdir()
    settings = {'sc3.ini': user / 'sc3.ini'}
    for name, key in CONFIG_PATHS.items():
        settings[name] = Path(os.environ.get(key) or user / name)
    for name, path in settings.items():
        if path.is_file():
            shutil.copy2(path, target / name)
    for root in CARD_ROOTS:
        for slot in ('mc0', 'mc1'):
            card = user / root / slot
            if card.is_dir():
                if card.resolve() in target.resolve().parents:
                    sys.exit(f'choose a recording folder outside the memory card: {card}')
                shutil.copytree(card, target / root / slot)


def run(game, args, frozen, log, quit_after=None):
    env = dict(os.environ, PS2X_DETERMINISTIC='1', BOZO_STATE_HASH='60')
    for key in (*CONFIG_PATHS.values(), 'SC3_PAD_RECORD', 'SC3_PACED', 'BOZO_STATE_REFERENCE', 'PS2X_LOG_FILE'):
        env.pop(key, None)
    command = [program(game), '--elf', executable(game, args.elf), '--iso', game / 'disc.iso']
    replay = frozen / 'replay.txt'
    if quit_after is None:
        env.update(SC3_PACED='1', SC3_PAD_RECORD=str(replay))
    else:
        env['BOZO_STATE_REFERENCE'] = str(frozen / 'reference.txt')
        command.extend(['--pad-script', replay, '--quit-after', str(quit_after)])
    with tempfile.TemporaryDirectory(dir=log.parent) as tmp:
        env['PS2X_USER_DIR'] = str(shutil.copytree(frozen / 'user', Path(tmp) / 'user'))
        with log.open('wb') as out:
            result = subprocess.run(command, cwd=game, env=env, stderr=out)
    text = log.read_text(encoding='utf-8', errors='replace')
    frames = re.search(r'^sc3: the game ended after (\d+) frames:', text, re.M)
    if result.returncode or not frames:
        sys.exit(f'game failed to finish (exit {result.returncode}), see {log}')
    return int(frames[1]), text


def record(args, game, folder):
    frozen = folder / 'frozen'
    if frozen.exists():
        reference = frozen / 'reference.txt'
        if not reference.is_file() or not reference.read_text(encoding='utf-8').startswith('sc3_determinism_reference\n'):
            sys.exit(f'refusing to overwrite an unrelated folder: {frozen}')
    with tempfile.TemporaryDirectory(dir=folder) as tmp:
        staging = Path(tmp) / 'frozen'
        staging.mkdir()
        snapshot(user_folder(), staging / 'user')
        log = folder / 'record.txt'
        print('Play a match, then close the game.', flush=True)
        frames, text = run(game, args, staging, log)
        hashes = re.findall(r'^\[state\] hash frame (\d+) guest ([0-9a-f]{16}) ', text, re.M)
        replay = staging / 'replay.txt'
        if not hashes or not replay.is_file() or not replay.read_bytes().endswith(b'\n'):
            sys.exit(f'missing state hashes or pad recording, see {log}')
        with (staging / 'reference.txt').open('w', encoding='utf-8') as out:
            out.write(f'sc3_determinism_reference\nframes {frames}\n')
            for frame, value in hashes:
                out.write(f'state {frame} {value}\n')
        previous = Path(tmp) / 'previous'
        if frozen.exists():
            frozen.rename(previous)
        try:
            staging.rename(frozen)
        except OSError:
            if previous.exists():
                previous.rename(frozen)
            raise
    print(f'Match recorded in {frozen} ({frames} frames, {len(hashes)} hashes).')


def check(args, game, folder):
    frozen = folder / 'frozen'
    reference = frozen / 'reference.txt'
    if not reference.is_file():
        sys.exit(f'no frozen match in {frozen}: record one first (record)')
    if not (frozen / 'user').is_dir() or not (frozen / 'replay.txt').is_file():
        sys.exit(f'incomplete recording in {frozen}')
    lines = reference.read_text(encoding='utf-8').splitlines()
    if (len(lines) < 3 or lines[0] != 'sc3_determinism_reference' or not re.fullmatch(r'frames [1-9]\d*', lines[1])
            or not all(re.fullmatch(r'state [1-9]\d* [0-9a-f]{16}', line) for line in lines[2:])):
        sys.exit(f'invalid reference: {reference}')
    quit_after = int(lines[1].split()[1])
    checkpoints = len(lines) - 2
    expected = f'[state] reference: OK ({checkpoints} of {checkpoints} checkpoints identical)'
    failed = []
    for n in range(1, args.runs + 1):
        print(f'Replay {n} of {args.runs}...', flush=True)
        log = folder / f'check_{n}.txt'
        frames, text = run(game, args, frozen, log, quit_after)
        found = re.findall(r'^\[state\] reference: .*', text, re.M)
        line = found[-1] if found else '[state] reference: no verdict'
        print(f'  {line}')
        if frames < quit_after or line != expected:
            failed.append(str(log))
    verdict = (f'NOT OK: see {", ".join(failed)}' if failed
               else f'OK: all {checkpoints} recorded checkpoints matched in {args.runs} replays')
    print(f'\n{verdict}')
    (folder / 'verdict.txt').write_text(verdict + '\n', encoding='utf-8')
    return int(bool(failed))


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('mode', choices=('record', 'check'))
    parser.add_argument('--game', default='.', help='the folder of sc3(.exe), the executable and disc.iso')
    parser.add_argument('--elf', help="the game's executable (default: the one in --game)")
    parser.add_argument('--folder', help='where the frozen match lives (default: <user folder>/debug/determinism)')
    parser.add_argument('--runs', type=int, default=2, help='replays in a check (2 by default)')
    args = parser.parse_args()
    game = Path(args.game).resolve()
    folder = (Path(args.folder) if args.folder else user_folder() / 'debug' / 'determinism').resolve()
    folder.mkdir(parents=True, exist_ok=True)
    (folder / 'verdict.txt').unlink(missing_ok=True)
    if args.runs < 1:
        parser.error('--runs must be at least 1')
    if args.mode == 'record':
        record(args, game, folder)
        return 0
    return check(args, game, folder)


if __name__ == '__main__':
    sys.exit(main())
