"""scripts/sc3_determinism.py with a stand-in for the game (no disc): the reference a recording writes, the verdict a
check gives."""
import contextlib
import io
import os
from pathlib import Path
import stat
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

SCRIPT = Path(__file__).resolve().parents[1] / 'scripts' / 'sc3_determinism.py'
sys.path.insert(0, str(SCRIPT.parent))
import sc3_determinism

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


class ReplayTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.user = self.root / 'user'
        self.folder = self.root / 'recording'
        self.frozen = self.folder / 'frozen'
        self.verdict = self.folder / 'verdict.txt'
        self.user.mkdir()
        (self.root / 'sc3.exe').touch()
        (self.root / 'SLUS_212.16').touch()
        self.status = 0
        self.frames = 200
        self.result = 'OK (2 of 2 checkpoints identical)'
        self.write_pad = True
        self.users = []

    def game(self, command, *, cwd, env, stderr):
        self.assertEqual(env['PS2X_DETERMINISTIC'], '1')
        self.assertNotIn('--card-dir', command)
        self.assertNotIn('PS2X_INPUT_CONFIG', env)
        user = Path(env['PS2X_USER_DIR'])
        self.assertNotEqual(user, self.user)
        self.users.append({file.relative_to(user).as_posix(): file.read_bytes()
                           for file in user.rglob('*') if file.is_file()})
        (user / 'sc3.ini').write_bytes(b'changed')
        if 'SC3_PAD_RECORD' in env:
            self.assertNotIn('BOZO_STATE_REFERENCE', env)
            if self.write_pad:
                Path(env['SC3_PAD_RECORD']).write_bytes(b'10:CROSS/3\n')
            stderr.write(b'[state] hash frame 60 guest 0123456789abcdef (4 bytes)\n'
                         b'[state] hash frame 180 guest 0000000000000012 (4 bytes)\n'
                         b'[window] 166 game frames in 2.8 s since the first picture: 60 frames/s\n')
        else:
            self.assertNotIn('SC3_PACED', env)
            self.assertEqual(command[command.index('--quit-after') + 1], '200')
            stderr.write(f'[state] reference: {self.result}\n'.encode())
        stderr.write(f'sc3: the game ended after {self.frames} frames: stopped\n'.encode())
        return subprocess.CompletedProcess(command, self.status)

    def invoke(self, mode, *args):
        env = dict(PS2X_USER_DIR=str(self.user), PS2X_INPUT_CONFIG=str(self.root / 'custom.ini'),
                   SC3_PACED='1', BOZO_STATE_REFERENCE='inherited', SC3_PAD_RECORD='inherited')
        argv = [str(SCRIPT), mode, '--game', str(self.root), '--folder', str(self.folder), *args]
        with mock.patch.dict(os.environ, env, clear=True), mock.patch.object(sys, 'argv', argv), \
                mock.patch.object(subprocess, 'run', self.game), contextlib.redirect_stdout(io.StringIO()), \
                contextlib.redirect_stderr(io.StringIO()):
            return sc3_determinism.main()

    def test_isolated_cards_and_settings(self):
        files = {'mc0/save': b'normal', 'mc1/save': b'second', 'resurrected-arcade-edition/mc0/save': b'rae',
                 'resurrected-arcade-edition/mc1/save': b'rae2', 'sc3.ini': b'original'}
        for name, data in files.items():
            path = self.user / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        (self.root / 'custom.ini').write_bytes(b'custom')
        (self.user / 'input.ini').write_bytes(b'unused')
        self.assertEqual(self.invoke('record'), 0)
        self.assertEqual((self.user / 'sc3.ini').read_bytes(), b'original')
        (self.user / 'mc0/save').write_bytes(b'later')
        (self.root / 'custom.ini').unlink()
        self.assertEqual(self.invoke('check'), 0)
        self.assertEqual(self.users, [{**files, 'input.ini': b'custom'}] * 3)
        self.assertEqual((self.user / 'mc0/save').read_bytes(), b'later')

    def test_no_replays_cannot_pass(self):
        self.invoke('record')
        for count in ('0', '-1'):
            with self.subTest(count=count), self.assertRaises(SystemExit) as error:
                self.invoke('check', '--runs', count)
            self.assertEqual(error.exception.code, 2)
        self.assertEqual(len(self.users), 1)

    def test_crash_after_ok_clears_previous_verdict(self):
        self.invoke('record')
        self.assertEqual(self.invoke('check'), 0)
        self.status = 1
        with self.assertRaisesRegex(SystemExit, 'exit 1'):
            self.invoke('check')
        self.assertFalse(self.verdict.exists())

    def test_replay_needs_every_checkpoint_and_the_full_run(self):
        self.invoke('record')
        self.frames = 190
        self.assertEqual(self.invoke('check', '--runs', '1'), 1)
        self.frames = 200
        for result in ('OK (1 of 1 checkpoints identical)', 'INCOMPLETE', 'DIFFERENT from frame 180', ''):
            with self.subTest(result=result):
                self.result = result
                self.assertEqual(self.invoke('check', '--runs', '1'), 1)
                self.assertIn('check_1.txt', self.verdict.read_text())

    def test_failed_record_preserves_previous_snapshot(self):
        self.invoke('record')
        original = (self.frozen / 'reference.txt').read_bytes()
        self.status = 1
        with self.assertRaisesRegex(SystemExit, 'exit 1'):
            self.invoke('record')
        self.status = 0
        self.write_pad = False
        with self.assertRaisesRegex(SystemExit, 'pad recording'):
            self.invoke('record')
        self.assertEqual((self.frozen / 'reference.txt').read_bytes(), original)

    def test_existing_unrelated_folders_are_untouched(self):
        for name in ('cards', 'user_run', 'frozen'):
            (self.folder / name).mkdir(parents=True)
            (self.folder / name / 'keep').write_bytes(b'original')
        with self.assertRaisesRegex(SystemExit, 'refusing to overwrite'):
            self.invoke('record')
        (self.folder / 'frozen').rename(self.folder / 'saved')
        self.invoke('record')
        self.invoke('check')
        for name in ('cards', 'user_run', 'saved'):
            self.assertEqual((self.folder / name / 'keep').read_bytes(), b'original')

    def test_malformed_reference_does_not_launch(self):
        self.invoke('record')
        (self.frozen / 'reference.txt').write_bytes(b'sc3_determinism_reference\nframes 0\n')
        with self.assertRaisesRegex(SystemExit, 'invalid reference'):
            self.invoke('check')
        self.assertEqual(len(self.users), 1)


if __name__ == '__main__':
    unittest.main()
