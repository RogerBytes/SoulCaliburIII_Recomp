"""Check the panel's keyboard hold with no SDL window or game data."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[1]
PANEL = Path(os.environ.get('BOZO_ENGINE_DIR') or ROOT / 'BozoEngine') / 'runtime/app/panel.cpp'


class PanelInput(unittest.TestCase):
    @unittest.skipUnless(PANEL.exists(), 'requires BozoEngine')
    def test_settings_hold(self):
        compiler = shutil.which('g++') or shutil.which('clang++')
        if not compiler:
            self.skipTest('requires a C++20 compiler')
        with tempfile.TemporaryDirectory() as folder:
            source = Path(folder) / 'panel.cpp'
            subprocess.run([sys.executable, '-I', ROOT / 'scripts/sc3_engine_overlay.py', PANEL, source], check=True)
            panel = source.read_text(encoding='utf-8')
            methods = panel[panel.index('bool Panel::settingsOpen()'):panel.index('void Panel::setCursorHidden')]
            source.write_text('''
                #include <cassert>
                namespace ImGui {
                    struct IO { bool WantTextInput = false; };
                    IO &GetIO() { static IO io; return io; }
                }
                struct Panel {
                    struct Impl {
                        bool ready = false, settings = false, focusSettings = false, overlay = false;
                        int bindingAction = -1;
                    };
                    Impl *impl_;
                    bool settingsOpen() const;
                    void toggleSettings();
                    bool holdsKeyboard() const;
                    bool holdsMouse() const;
                    bool holdsGamepads() const;
                    bool overlayShown() const;
                };
            ''' + methods + '''
                int main() {
                    Panel::Impl state;
                    Panel panel{&state};
                    assert(!panel.holdsKeyboard());
                    state.ready = true;
                    state.overlay = true;
                    assert(!panel.holdsKeyboard());
                    panel.toggleSettings();
                    assert(panel.holdsKeyboard() && panel.holdsGamepads());
                    state.bindingAction = 1;
                    assert(panel.holdsKeyboard());
                    panel.toggleSettings();
                    assert(!panel.holdsKeyboard() && state.bindingAction == -1);
                }
            ''', encoding='utf-8')
            exe = Path(folder) / ('panel.exe' if os.name == 'nt' else 'panel')
            subprocess.run([compiler, '-std=c++20', source, '-o', exe], check=True)
            subprocess.run([exe], cwd=folder, check=True)


if __name__ == '__main__':
    unittest.main()
