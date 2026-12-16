import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest


class TextureDump(unittest.TestCase):
    def test_toggle_and_retry(self):
        root = Path(__file__).resolve().parents[1]
        engine = Path(os.environ.get('BOZO_ENGINE_DIR') or root / 'BozoEngine') / 'runtime'
        compiler = shutil.which('g++') or shutil.which('clang++')
        if not compiler or not (engine / 'render/png_write.cpp').is_file():
            self.skipTest('requires BozoEngine and a C++20 compiler')
        with tempfile.TemporaryDirectory() as folder:
            exe = Path(folder) / ('checkdump.exe' if os.name == 'nt' else 'checkdump')
            subprocess.run([compiler, '-std=c++20', '-I', root / 'bozo/port', '-I', engine / 'include',
                            root / 'tests/texture_dump_lifecycle.cpp', root / 'bozo/port/sc3_texture_dump.cpp',
                            engine / 'render/png_write.cpp', '-pthread', '-o', exe], check=True)
            env = os.environ.copy()
            env.pop('SC3_TEXTURE_DUMP', None)
            env.pop('SC3_TEXTURE_EXPORT', None)
            subprocess.run([exe], cwd=folder, env=env, check=True, timeout=15)
