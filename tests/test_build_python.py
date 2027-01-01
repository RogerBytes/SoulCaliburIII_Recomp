"""The packs are build steps BozoEngine runs (bozo_add_build_script: PyPy when there); the kit carries PyPy for Windows
(scripts/make_build_kit.py) and sc3_build.py gives it to the engine (BOZO_PYPY_DIR)."""
import os
import re
import sys
import tempfile
import unittest
from types import SimpleNamespace
from unittest import mock

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'scripts'))

import make_build_kit
import sc3_build


def read(*parts):
    with open(os.path.join(ROOT, *parts), encoding='utf-8') as f:
        return f.read()


class BuildPythonTests(unittest.TestCase):
    def test_packs_run_by_the_engine(self):
        cmake = read('cmake', 'bozo.cmake')
        for script in sc3_build.PACK_SCRIPTS:
            if script.endswith('_pack.py'):
                call = re.search(r'bozo_add_build_script\(\s*OUTPUT [^)]*?SCRIPT "\$\{CMAKE_SOURCE_DIR\}/scripts/%s"' %
                                 re.escape(script), cmake)
                self.assertIsNotNone(call, script)
                self.assertNotRegex(cmake, r'Python3_EXECUTABLE\}? -I "\$\{CMAKE_SOURCE_DIR\}/scripts/%s"' % re.escape(script))

    def test_kit_pins_pypy(self):
        self.assertIn('pypy', make_build_kit.STEPS)
        self.assertLess(make_build_kit.STEPS.index('pypy'), make_build_kit.STEPS.index('manifest'))
        self.assertRegex(make_build_kit.PYPY['url'], r'^https://downloads\.python\.org/pypy/pypy3\.\d+-v[\d.]+-win64\.zip$')
        self.assertRegex(make_build_kit.PYPY['sha256'], r'^[0-9a-f]{64}$')
        self.assertIn(make_build_kit.PYPY['version'], make_build_kit.PYPY['url'])
        self.assertGreaterEqual(make_build_kit.KIT_VERSION, 3)

    def build(self, kit):
        build = sc3_build.Build.__new__(sc3_build.Build)
        build.kit = kit
        return build

    def test_kit_pypy_named_to_the_engine(self):
        with tempfile.TemporaryDirectory() as kit:
            self.assertEqual(self.build(kit).build_python(), '')
            os.makedirs(os.path.join(kit, 'pypy'))
            exe = os.path.join(kit, 'pypy', 'pypy3' + sc3_build.EXE)
            open(exe, 'w').close()
            self.assertEqual(self.build(kit).build_python(), exe)
        self.assertEqual(self.build(None).build_python(), '')

    def test_pypy_configures_again(self):
        def key(pypy):
            build = SimpleNamespace(
                args=SimpleNamespace(build_type='Release', debug_info=None, no_input_assist=False, fetch_cache=None),
                state={}, ffmpeg_root=None, find_toolchain=lambda: 'toolchain', toolchain_key=lambda: 'key', kit=pypy)
            return sc3_build.Build.key(build, 'configure')
        with tempfile.TemporaryDirectory() as kit:
            os.makedirs(os.path.join(kit, 'pypy'))
            without = key(kit)
            open(os.path.join(kit, 'pypy', 'pypy3' + sc3_build.EXE), 'w').close()
            self.assertNotEqual(without, key(kit))
            self.assertEqual(key(kit), key(kit))


if __name__ == '__main__':
    unittest.main()
