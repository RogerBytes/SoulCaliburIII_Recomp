// sc3's own settings (the window only): sc3.ini in the user folder, the environment over it, and the settings window's
// Game tab (F2). After setIdentity, before the game runs.
#pragma once

namespace sc3::settings
{
    void install();
    // The Debug tab's choices saved in debug.ini (the user folder): the measures (Bench.bat's) and the texture detection
    // (Detection.bat's) turned on at the launch (the tab turns them on and off while the game runs). After setIdentity.
    void applyDebug();
}
