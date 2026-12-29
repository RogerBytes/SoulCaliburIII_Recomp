import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest


class NativeMemory(unittest.TestCase):
    def test_fighter_input(self):
        root = Path(__file__).resolve().parents[1]
        compiler = shutil.which('g++') or shutil.which('clang++')
        if not compiler:
            self.skipTest('requires a C++20 compiler')
        with tempfile.TemporaryDirectory() as folder:
            exe = Path(folder) / 'input.exe'
            for native in (False, True):
                with self.subTest(native=native):
                    flags = ['-DSC3_NATIVE_MEMORY'] if native else []
                    subprocess.run([compiler, '-std=c++20', *flags, root / 'tests/input_assist_test.cpp',
                                    '-o', exe], check=True)
                    subprocess.run([exe], cwd=folder, check=True, timeout=30)

    def test_scene_task_layout(self):
        self.check_region_layout('native_scene_task.cpp')

    def test_scene_layout(self):
        self.check_region_layout('native_scene.cpp')

    def test_fight_layout(self):
        self.check_region_layout('native_fight.cpp')

    def test_display_layout(self):
        self.check_region_layout('native_display.cpp')

    def test_movie_layout(self):
        self.check_region_layout('native_movie.cpp')

    def test_hook_records(self):
        self.check_region_layout('native_hooks.cpp')

    def test_frame_layout(self):
        self.check_region_layout('native_frame.cpp')

    def test_shadow_layout(self):
        self.check_region_layout('native_shadows.cpp')

    def test_mesh_inputs(self):
        self.check_region_layout('native_mesh_input.cpp')

    def test_offscreen_layout(self):
        self.check_region_layout('native_offscreen.cpp')

    def test_texture_file_layout(self):
        self.check_region_layout('native_texture_file.cpp')

    def test_draw_input_layout(self):
        self.check_region_layout('native_draw_input.cpp')

    def test_draw_item_layout(self):
        self.check_region_layout('native_draw_item.cpp')

    def test_view_layout(self):
        self.check_region_layout('native_view.cpp')

    def test_renderer_layout(self):
        self.check_region_layout('native_renderer.cpp')

    def test_text_frame(self):
        self.check_region_layout('native_text_frame.cpp')

    def test_text_layout(self):
        self.check_region_layout('native_text.cpp')

    def check_region_layout(self, source):
        root = Path(__file__).resolve().parents[1]
        compiler = shutil.which('g++') or shutil.which('clang++')
        if not compiler:
            self.skipTest('requires a C++20 compiler')
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            (out / 'sc3_functions.h').write_text('struct R5900Context; struct Runtime;\n')
            exe = out / 'layout.exe'
            for column, elf in [('ntsc', 'SLUS_212.16'), ('pal', 'SCES_533.12'), ('kor', 'SCKA_200.59')]:
                with self.subTest(column=column):
                    subprocess.run([sys.executable, '-I', root / 'scripts/sc3_region_map.py', 'header',
                                    out / 'sc3_region.h', '--title', 'test', '--elf', elf, '--column', column,
                                    '--table', root / 'bozo/port/sc3_addresses.txt'], check=True)
                    flags = ['-DSC3_NATIVE_MEMORY'] if column == 'ntsc' else []
                    subprocess.run([compiler, '-std=c++20', *flags, '-I', root / 'bozo/port', '-I', out,
                                    root / 'tests' / source, '-o', exe], check=True)
                    subprocess.run([exe], cwd=out, check=True, timeout=30)

    def test_storage(self):
        root = Path(__file__).resolve().parents[1]
        compiler = shutil.which('g++') or shutil.which('clang++')
        if not compiler:
            self.skipTest('requires a C++20 compiler')
        with tempfile.TemporaryDirectory() as folder:
            exe = Path(folder) / ('memory.exe' if os.name == 'nt' else 'memory')
            subprocess.run([compiler, '-std=c++20', '-DSC3_NATIVE_MEMORY', '-I', root / 'bozo/port',
                            root / 'tests/native_memory.cpp', '-o', exe], check=True)
            subprocess.run([exe], cwd=folder, check=True, timeout=30)

    def test_flat_ram_sizes(self):
        root = Path(__file__).resolve().parents[1]
        engine = Path(os.environ.get('BOZO_ENGINE_DIR') or root / 'BozoEngine') / 'runtime'
        compiler = shutil.which('g++') or shutil.which('clang++')
        if not compiler or not (engine / 'include/bozo/ram_size.h').is_file():
            self.skipTest('requires BozoEngine and a C++20 compiler')
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            (out / 'sc3_functions.h').write_text('')
            (out / 'sc3_region.h').write_text('namespace sc3::region { inline constexpr char kBootElf[] = "SCES_533.12"; }\n')
            exe = out / 'flat.exe'
            for size in (32, 64, 128):
                for source in ('chronicle_test.cpp', 'rae_ram.cpp', 'native_load_requests.cpp'):
                    with self.subTest(megabytes=size, source=source):
                        subprocess.run([compiler, '-std=c++20', f'-DBOZO_EE_RAM_MB={size}',
                                        '-I', out, '-I', root / 'bozo/port', '-I', engine / 'include',
                                        root / 'tests' / source, '-o', exe], check=True)
                        subprocess.run([exe], cwd=out, check=True, timeout=30)

    def test_engine_views(self):
        root = Path(__file__).resolve().parents[1]
        engine = Path(os.environ.get('BOZO_ENGINE_DIR') or root / 'BozoEngine') / 'runtime'
        compiler = shutil.which('g++') or shutil.which('clang++')
        if not compiler or not (engine / 'include/bozo/decomp/call.h').is_file():
            self.skipTest('requires BozoEngine and a C++20 compiler')
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            exe = out / ('views.exe' if os.name == 'nt' else 'views')
            for name in ('include/bozo/runtime.h', 'include/bozo/ops_mem.h',
                         'include/bozo/decomp/call.h', 'core/runtime_core.cpp',
                         'include/bozo/libs/libraries.h', 'include/bozo/libs/guest.h',
                         'include/bozo/libs/sif.h', 'libs/libraries.cpp'):
                subprocess.run([sys.executable, '-I', root / 'scripts/sc3_engine_overlay.py',
                                engine / name, out / name], check=True)
            for size in (32, 64, 128):
                with self.subTest(megabytes=size):
                    subprocess.run([compiler, '-std=c++20', '-DSC3_NATIVE_MEMORY', f'-DBOZO_EE_RAM_MB={size}',
                                    '-I', root / 'bozo/port', '-I', out / 'include', '-I', engine / 'include',
                                    '-I', root / 'bozo/decomp', root / 'bozo/decomp/sc3_decomp.cpp',
                                    root / 'tests/native_views.cpp', out / 'core/runtime_core.cpp', '-o', exe], check=True)
                    subprocess.run([exe], cwd=out, check=True, timeout=30)
                    if size == 64:
                        for storage, mode, expected in [('native', None, 'on'), ('flat', None, 'off'),
                                                        ('native', 'off', 'off'), ('flat', 'on', 'on'),
                                                        ('native', 'check', 'check')]:
                            with self.subTest(storage=storage, mode=mode):
                                env = os.environ.copy()
                                env.pop('SC3_DECOMP', None)
                                if mode:
                                    env['SC3_DECOMP'] = mode
                                subprocess.run([exe, storage, expected], cwd=out, env=env, check=True, timeout=30)

            if sys.platform.startswith('linux'):
                for size in (64, 128):
                    subprocess.run([compiler, '-std=c++20', '-ffunction-sections', '-fdata-sections', '-Wl,--gc-sections',
                                    '-DSC3_NATIVE_MEMORY', f'-DBOZO_EE_RAM_MB={size}', '-I', root / 'bozo/port',
                                    '-I', out / 'include', '-I', engine / 'include', root / 'tests/native_guest.cpp',
                                    out / 'core/runtime_core.cpp', out / 'libs/libraries.cpp', '-o', exe], check=True)
                    subprocess.run([exe], cwd=out, check=True, timeout=30)
