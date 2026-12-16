"""scripts/sc3_determinism.py with a stand-in for the game (no disc): the reference a recording writes, the verdict a
check gives."""
import os
from pathlib import Path
import stat
import subprocess
import sys
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[1] / 'scripts' / 'sc3_determinism.py'

# The game's stand-in: in a recording, the pad record and two state hashes; in a check, the engine's verdict on the
# reference (BOZO_STATE_REFERENCE), "DIFFERENT" when the test asks for it.
FAKE_GAME = r'''#!{python}
import os, sys
if os.environ.get('SC3_PAD_RECORD'):
    assert os.environ.get('SC3_PACED') == '1' and os.environ.get('PS2X_DETERMINISTIC') == '1'
    open(os.environ['SC3_PAD_RECORD'], 'w').write('10:CROSS/3\n')
    sys.stderr.write('[state] hash frame 60 guest 00000000000000aa (4 bytes)\n')
    sys.stderr.write('[state] hash frame 120 guest 00000000000000bb (4 bytes)\n')
    sys.stderr.write('[window] 150 game frames in 2.50 s since the first picture: 60.00 frames/s\n')
    sys.stderr.write('sc3: the game ended after 153 frames: stopped\n')
else:
    assert '--pad-script' in sys.argv and sys.argv[sys.argv.index('--quit-after') + 1] == '153'
    reference = open(os.environ['BOZO_STATE_REFERENCE']).read()
    assert 'state 60 00000000000000aa' in reference and 'state 120 00000000000000bb' in reference
    sys.stderr.write('sc3: the game ended after 153 frames: stopped\n')
    if os.environ.get('FAKE_DIFFERENT'):
        sys.stderr.write('[state] reference: DIFFERENT from frame 120\n')
    else:
        sys.stderr.write('[state] reference: OK (2 of 2 checkpoints identical)\n')
'''


@unittest.skipIf(os.name == 'nt', 'the stand-in for the game is a script')
class Determinism(unittest.TestCase):
    def run_script(self, game, folder, mode, **env):
        return subprocess.run([sys.executable, '-I', str(SCRIPT), mode, '--game', str(game), '--folder', str(folder)],
                              env=dict(os.environ, PS2X_USER_DIR=str(folder.parent / 'user'), **env), capture_output=True, text=True)

    def test_record_then_check(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            game, folder = tmp / 'game', tmp / 'determinism'
            game.mkdir()
            (tmp / 'user').mkdir()
            (tmp / 'user' / 'sc3.ini').write_text('language = fr\n')
            fake = game / 'sc3'
            fake.write_text(FAKE_GAME.format(python=sys.executable))
            fake.chmod(fake.stat().st_mode | stat.S_IEXEC)
            (game / 'SCES_533.12').write_bytes(b'')
            (game / 'disc.iso').write_bytes(b'')

            done = self.run_script(game, folder, 'record')
            self.assertEqual(done.returncode, 0, done.stderr)
            reference = (folder / 'frozen' / 'reference.txt').read_text().splitlines()
            self.assertEqual(reference, ['sc3_determinism_reference', 'frames 153', 'state 60 00000000000000aa',
                                         'state 120 00000000000000bb'])
            self.assertEqual((folder / 'frozen' / 'user' / 'sc3.ini').read_text(), 'language = fr\n')

            done = self.run_script(game, folder, 'check')
            self.assertEqual(done.returncode, 0, done.stdout + done.stderr)
            self.assertTrue((folder / 'verdict.txt').read_text().startswith('OK:'))

            done = self.run_script(game, folder, 'check', FAKE_DIFFERENT='1')
            self.assertEqual(done.returncode, 1)
            self.assertIn('NOT OK', (folder / 'verdict.txt').read_text())

    def test_check_without_a_recording(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / 'game').mkdir()
            done = self.run_script(tmp / 'game', tmp / 'determinism', 'check')
            self.assertNotEqual(done.returncode, 0)
            self.assertIn('no frozen match', done.stderr)


if __name__ == '__main__':
    unittest.main()
