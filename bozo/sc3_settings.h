// sc3's own settings (the window only): sc3.ini in the user folder, the environment over it, and the settings window's
// Game tab (F2). After setIdentity, before the game runs.
#pragma once

namespace sc3::settings
{
    void install();
    // The Debug tab's choices (debug.ini in the user folder): the measures (Banc.bat's) and the texture detection
    // (Detection.bat's), given to the game as their environment variables. At the start of main, after setIdentity and
    // before anything reads them; a variable already set (a launcher's) is left as it is.
    void applyDebug();
}
