"""Replay R-AE's first Chronicle from a fresh process and check fortress ownership."""
import argparse
import os
from pathlib import Path
import struct
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('build', type=Path, help='R-AE build directory containing sc3-headless and packs/')
    parser.add_argument('game', type=Path, help='prepared game directory containing SCES_533.12 and disc.iso')
    args = parser.parse_args()
    exe = args.build.resolve() / ('sc3-headless.exe' if os.name == 'nt' else 'sc3-headless')
    game = args.game.resolve()
    with tempfile.TemporaryDirectory() as folder:
        root = Path(folder)
        pad = root / 'route.txt'
        state = root / 'character.state'
        pad.write_text('1560:START/12,1740:START/12,1920:START/12,2100:START/12,2640:CROSS/12,2880:DOWN/12,'
                       '3300:CROSS/12,3540:CROSS/12,3780:CROSS/12,4020:CROSS/12,' +
                       ','.join(f'{frame}:CROSS/9' for frame in range(4140, 5170, 90)) +
                       ',5260:CIRCLE/8,5400:CIRCLE/8,5540:START/8,5720:CROSS/9,5820:LEFT/9,5920:CROSS/9,'
                       '6200:CROSS/9,6520:START/9,6720:LEFT/9,6820:CROSS/9,7120:START/9,7320:CROSS/9,7620:CROSS/9',
                       encoding='ascii')
        cmd = [exe, '--elf', game / 'SCES_533.12', '--iso', game / 'disc.iso', '--pad-script', pad,
               '--card-dir', root / 'cards', '--quiet']
        env = dict(os.environ, PS2X_USER_DIR=folder, SC3_WIDE_START='1', SC3_CHRONICLE_UNITS='0',
                   SC3_CHRONICLE_FORTS='0', SC3_TRACE_SCENE='1')
        subprocess.run([*cmd, '--frames', '5200', '--save-state', state, '--save-state-at', '5170'],
                       cwd=root, env=env, check=True, timeout=180)
        for setting in ('0', '12'):
            dump = root / setting
            dump.mkdir()
            result = subprocess.run([*cmd, '--load-state', state, '--frames', '8030', '--dump-ram', dump, '7950'],
                                    cwd=root, env=dict(env, SC3_CHRONICLE_FORTS=setting), check=True,
                                    stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=180)
            if b'[state] loaded' not in result.stdout or b'scene 0x2c' not in result.stdout:
                raise SystemExit(result.stdout.decode(errors='replace'))
            ram = (dump / 'ram_7950.bin').read_bytes()
            for index, owner in enumerate((7, 7, 7, 1, 1, 7)):
                address = 0x539394 + 0x4C * index
                current, maximum = struct.unpack_from('<ii', ram, address + 8)
                side, = struct.unpack_from('<I', ram, address + 0x28)
                expected = 1 if setting == '12' and owner == 7 else maximum
                if side != owner or maximum <= 1 or current != expected:
                    raise SystemExit(f'fortress {index} with {setting=}: {side=}, {current=}, {maximum=}, {expected=}')
            print(f'Fortresses verified with SC3_CHRONICLE_FORTS={setting}')


if __name__ == '__main__':
    main()
