"""The plugin interface (bozo/port/sc3_plugin.h) from a plugin's side: the example plugin builds as plain C with no
warnings, builds as C++ too with its entry unmangled, loads, and gets the text, events, focus and pads a host hands it (tests/plugin_host_stub.cpp)."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).parent.parent
C = shutil.which('gcc') or shutil.which('clang') or shutil.which('cc')
CXX = shutil.which('g++') or shutil.which('clang++')


class Plugins(unittest.TestCase):
    @unittest.skipUnless(C and CXX, 'requires a C and a C++ compiler')
    def test_example_plugin_through_a_host(self):
        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            plugin = folder / ('sc3_example_plugin' + ('.dll' if os.name == 'nt' else '.so'))
            stub = folder / ('plugin_host_stub' + ('.exe' if os.name == 'nt' else ''))
            subprocess.run([C, '-std=c99', '-Wall', '-Wextra', '-Werror', '-pedantic', '-shared'] +
                           ([] if os.name == 'nt' else ['-fPIC']) +
                           ['-I', ROOT / 'bozo/port', ROOT / 'examples/plugin/sc3_example_plugin.c', '-o', plugin], check=True)
            subprocess.run([CXX, '-std=c++20', '-Wall', ROOT / 'tests/plugin_host_stub.cpp', '-o', stub] +
                           ([] if os.name == 'nt' or sys.platform == 'darwin' else ['-ldl']), check=True)
            subprocess.run([stub, plugin], check=True)
            cxx_plugin = folder / ('sc3_example_plugin_cxx' + ('.dll' if os.name == 'nt' else '.so'))
            subprocess.run([CXX, '-x', 'c++', '-std=c++17', '-Wall', '-Werror', '-shared'] +
                           ([] if os.name == 'nt' else ['-fPIC']) +
                           ['-I', ROOT / 'bozo/port', ROOT / 'examples/plugin/sc3_example_plugin.c', '-o', cxx_plugin], check=True)
            subprocess.run([stub, cxx_plugin], check=True)


if __name__ == '__main__':
    unittest.main()
