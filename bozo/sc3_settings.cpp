#include "sc3_settings.h"

#include "sc3_fonts.h"
#include "sc3_port.h"
#include "sc3_texture_dump.h"

#include "bozo/app/app.h"
#include "bozo/app/live_debug.h"
#include "bozo/app/settings_tabs.h"

#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>

namespace sc3::settings
{
    namespace
    {
        struct Saved
        {
            bool deflicker = true;
            bool mipmaps = true;
            int buttons = 0; // buttons::Choice
            bool buttonsFilled = false;
            bool wide2d = false;
            bool wideZoom = false;
            std::string language; // en, fr, de, es, it ("": the console's, English)
            bool modernStart = true;
            bool moviePack = true;
            bool logoFilm = false;
            bool quickSaves = true;
            int movieVolume = 100; // percent
            bool ttfFonts = false;
            bool lowLatency = true;
        };
        Saved g_saved;
        std::string g_status;

        // The Debug tab (debug.ini): applied at once while the game runs, and at the next launch.
        struct Debug
        {
            bool measures = false; // Bench.bat's measures
            bool detect = false;   // Detection.bat's detectors
            bool draws = false;    // F12's draw list (Stats.bat's SC3_2D_DUMP)
            bool dump = false;     // the textures missing from the export written (Stats.bat's SC3_TEXTURE_DUMP)
            bool captures = false; // F12's screenshots in the game's captures folder (PS2X_SCREENSHOT_DIR)
        };
        Debug g_debug;
        std::string g_debugStatus;

        constexpr const char *kNoDeflicker = "SC3_NO_DEFLICKER";
        constexpr const char *kMipmaps = "SC3_MIPMAPS";
        constexpr bool kEuropeanDisc = std::string_view(region::kBootElf) == "SCES_533.12";
        constexpr const char *kButtons = "SC3_BUTTONS";
        constexpr const char *kButtonNames[] = {"auto", "playstation", "xbox", "switch", "game"};
        constexpr const char *kWide2d = "SC3_WIDE_2D";
        constexpr const char *kWideZoom = "SC3_WIDE_ZOOM";
        constexpr const char *kLanguage = "SC3_LANGUAGE";
        constexpr const char *kLanguageCodes[] = {"en", "fr", "de", "es", "it"};
        constexpr const char *kLanguageNames[] = {"English", "Fran\xc3\xa7" "ais", "Deutsch", "Espa\xc3\xb1" "ol", "Italiano"};
        constexpr const char *kModernStart = "SC3_MODERN_START";
        constexpr const char *kMoviePack = "SC3_MOVIE_PACK";
        constexpr const char *kLogoFilm = "SC3_LOGO_FILM";
        constexpr const char *kQuickSaves = "SC3_QUICK_SAVES";
        constexpr const char *kLowLatency = "BOZO_LOW_LATENCY";
        constexpr const char *kMovieVolume = "SC3_MOVIE_VOLUME";
        constexpr const char *kTtfFonts = "SC3_TTF_FONTS";

        std::filesystem::path configPath()
        {
            const std::filesystem::path folder = bozo::app::userDirectory();
            return folder.empty() ? std::filesystem::path() : folder / "sc3.ini";
        }

        const char *environment(const char *name)
        {
            const char *value = std::getenv(name);
            return value && *value ? value : nullptr;
        }

        std::string trim(const std::string &text)
        {
            const size_t first = text.find_first_not_of(" \t\r\n");
            if (first == std::string::npos)
                return {};
            return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
        }

        bool parseOnOff(const std::string &value, bool &on)
        {
            if (value == "on" || value == "1" || value == "true")
                on = true;
            else if (value == "off" || value == "0" || value == "false")
                on = false;
            else
                return false;
            return true;
        }

        void load()
        {
            const std::filesystem::path path = configPath();
            if (path.empty())
                return;
            std::ifstream file(path);
            std::string line;
            while (std::getline(file, line))
            {
                line = trim(line.substr(0, line.find('#')));
                const size_t equal = line.find('=');
                if (line.empty() || line.front() == '[' || equal == std::string::npos)
                    continue;
                const std::string name = trim(line.substr(0, equal)), value = trim(line.substr(equal + 1));
                if (name == "deflicker")
                    parseOnOff(value, g_saved.deflicker);
                else if (name == "mipmaps")
                    parseOnOff(value, g_saved.mipmaps);
                else if (name == "buttons_filled")
                    parseOnOff(value, g_saved.buttonsFilled);
                else if (name == "buttons")
                {
                    for (int i = 0; i < 5; ++i)
                        if (value == kButtonNames[i])
                            g_saved.buttons = i;
                }
                else if (name == "wide_2d")
                    parseOnOff(value, g_saved.wide2d);
                else if (name == "wide_zoom")
                    parseOnOff(value, g_saved.wideZoom);
                else if (name == "language")
                {
                    for (const char *code : kLanguageCodes)
                        if (value == code)
                            g_saved.language = code;
                }
                else if (name == "modern_start")
                    parseOnOff(value, g_saved.modernStart);
                else if (name == "movie_pack")
                    parseOnOff(value, g_saved.moviePack);
                else if (name == "logo_film")
                    parseOnOff(value, g_saved.logoFilm);
                else if (name == "quick_saves")
                    parseOnOff(value, g_saved.quickSaves);
                else if (name == "movie_volume")
                    g_saved.movieVolume = std::clamp(std::atoi(value.c_str()), 0, 100);
                else if (name == "ttf_fonts")
                    parseOnOff(value, g_saved.ttfFonts);
                else if (name == "low_latency")
                    parseOnOff(value, g_saved.lowLatency);
            }
        }

        bool save()
        {
            const std::filesystem::path path = configPath();
            if (path.empty())
                return false;
            std::ofstream file(path, std::ios::trunc);
            if (!file)
                return false;
            file << "# Soulcalibur III's own settings: the Game tab of the settings window (F2) writes this file, the environment\n"
                    "# variables of the same settings override it at launch (README). deflicker: on (the PS2's anti-flicker filter,\n"
                    "# each line blurred over three as for a TV) or off (a sharper picture). mipmaps: on (stage textures sampled with\n"
                    "# the game's own mip levels) or off (level 0 only).\n"
                    "# buttons: auto (the first controller's kind), playstation, xbox, switch or game (the game's own). buttons_filled:\n"
                    "# on (PlayStation's and Xbox's face buttons in colour, the symbol cut out) or off (dark, the symbol in colour).\n"
                    "# wide_2d: on (the Modern interface: the 2D at its own proportions in 16:9, the port's retouches) or off (Standard). wide_zoom: on (the fights' 3D zoomed\n"
                    "# 1.1 in 16:9) or off.\n"
                    "# language, the European disc only: en, fr, de, es or it (at the next launch; none: English).\n"
                    "# modern_start: on (with a save, the memory card's screens hidden under a loading screen) or off (the game's own).\n"
                    "# movie_pack: on (the HD movies of movie_pack/, when there are some) or off (the disc's), the Video tab's.\n"
                    "# logo_film: on (the publisher's logo film played at start-up) or off (left out).\n"
                    "# quick_saves: on (the memory card's messages that only tell not shown, not waited on, silent) or off.\n"
                    "# movie_volume: the films' sound, 0 to 100 (percent; 100 as the game has it).\n"
                    "# low_latency: on (each frame started as late as the screen allows: a press shows sooner) or off.\n"
                    "\n[sc3]\n"
                 << "deflicker = " << (g_saved.deflicker ? "on" : "off") << "\n"
                 << "mipmaps = " << (g_saved.mipmaps ? "on" : "off") << "\n"
                 << "buttons = " << kButtonNames[g_saved.buttons] << "\n"
                 << "buttons_filled = " << (g_saved.buttonsFilled ? "on" : "off") << "\n"
                 << "wide_2d = " << (g_saved.wide2d ? "on" : "off") << "\n"
                 << "wide_zoom = " << (g_saved.wideZoom ? "on" : "off") << "\n"
                 << "language = " << g_saved.language << "\n"
                 << "modern_start = " << (g_saved.modernStart ? "on" : "off") << "\n"
                 << "movie_pack = " << (g_saved.moviePack ? "on" : "off") << "\n"
                 << "logo_film = " << (g_saved.logoFilm ? "on" : "off") << "\n"
                 << "quick_saves = " << (g_saved.quickSaves ? "on" : "off") << "\n"
                 << "movie_volume = " << g_saved.movieVolume << "\n"
                 << "ttf_fonts = " << (g_saved.ttfFonts ? "on" : "off") << "\n"
                 << "low_latency = " << (g_saved.lowLatency ? "on" : "off") << "\n";
            return static_cast<bool>(file);
        }

        std::filesystem::path debugPath()
        {
            const std::filesystem::path folder = bozo::app::userDirectory();
            return folder.empty() ? std::filesystem::path() : folder / "debug.ini";
        }

        void loadDebug()
        {
            const std::filesystem::path path = debugPath();
            if (path.empty())
                return;
            std::ifstream file(path);
            std::string line;
            while (std::getline(file, line))
            {
                line = trim(line.substr(0, line.find('#')));
                const size_t equal = line.find('=');
                if (line.empty() || line.front() == '[' || equal == std::string::npos)
                    continue;
                const std::string name = trim(line.substr(0, equal)), value = trim(line.substr(equal + 1));
                if (name == "measures")
                    parseOnOff(value, g_debug.measures);
                else if (name == "detect")
                    parseOnOff(value, g_debug.detect);
                else if (name == "draws" || name == "releve") // releve: its name before 10/12
                    parseOnOff(value, g_debug.draws);
                else if (name == "dump")
                    parseOnOff(value, g_debug.dump);
                else if (name == "captures")
                    parseOnOff(value, g_debug.captures);
            }
        }

        void saveDebug()
        {
            const std::filesystem::path path = debugPath();
            bool written = false;
            if (!path.empty())
            {
                std::ofstream file(path, std::ios::trunc);
                file << "# Soulcalibur III's debug settings: the Debug tab of the settings window (F2) writes this file (applied at once,\n"
                        "# and at each launch). measures: on (Bench.bat's measures in the log: the frames, where their time goes, the fights'\n"
                        "# slow frames, the sound queue, the screens and their loads, the reactivity) or off. detect: on (Detection.bat's\n"
                        "# detectors: the pages not found and the textures with no HD replacement, written in debug/no_hd;\n"
                        "# they slow the game) or off. draws: on (F12 also writes every draw of its frame in the log) or off. dump: on\n"
                        "# (each texture the game decodes written once in debug/dump) or off.\n"
                        "# captures: on (F12's screenshots in debug/captures) or off (the user folder's screenshots).\n"
                        "\n[debug]\n"
                     << "measures = " << (g_debug.measures ? "on" : "off") << "\n"
                     << "detect = " << (g_debug.detect ? "on" : "off") << "\n"
                     << "draws = " << (g_debug.draws ? "on" : "off") << "\n"
                     << "dump = " << (g_debug.dump ? "on" : "off") << "\n"
                     << "captures = " << (g_debug.captures ? "on" : "off") << "\n";
                written = static_cast<bool>(file);
            }
            g_debugStatus = written ? "saved to " + path.string() : "could not write " + path.string();
        }

        // The measures on or off at once: the engine's (the frames, the reactivity, the sound queue) and the port's (the
        // screens, the fights, the slow frames, where the time goes).
        void applyMeasures(bool on)
        {
            const int value = on ? 1 : 0;
            bozo::app::debug::frameStats.store(value);
            bozo::app::debug::latency.store(value);
            bozo::app::debug::audioStats.store(value);
            bozo::app::debug::measures.store(value);
            std::fprintf(stderr, "[sc3:debug] measures %s\n", on ? "on" : "off");
        }

        // What the Debug tab's options write: the user folder's debug folder (beside logs and screenshots; nothing written
        // beside the game). Its launchers (Bench.bat, Determinism.bat, Robot.bat) write theirs in debug/bench.
        std::filesystem::path debugFolder() { return bozo::app::userDirectory() / "debug"; }
        std::string detectFolder() { return (debugFolder() / "no_hd").string(); }
        std::string dumpFolder() { return (debugFolder() / "dump").string(); }

        // F12's screenshots in debug/captures, or the engine's own (the user folder's screenshots):
        // its variable, read at each F12.
        void applyCaptures(bool on)
        {
            const std::string folder = on ? (debugFolder() / "captures").string() : std::string();
#if defined(_WIN32)
            _putenv_s("PS2X_SCREENSHOT_DIR", folder.c_str());
#else
            if (on)
                setenv("PS2X_SCREENSHOT_DIR", folder.c_str(), 1);
            else
                unsetenv("PS2X_SCREENSHOT_DIR");
#endif
        }

        void saved()
        {
            const std::string path = configPath().string();
            g_status = save() ? "saved to " + path : "could not write " + path;
        }

        void launchValue(const char *variable)
        {
            if (const char *value = environment(variable))
            {
                ImGui::SameLine();
                ImGui::TextDisabled("(%s=%s at launch)", variable, value);
            }
        }

        void help(const char *text)
        {
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("%s", text);
            ImGui::PopTextWrapPos();
        }

        void option(const char *label, const char *variable, bool (*get)(), void (*set)(bool), bool Saved::*field, const char *text)
        {
            bool on = get();
            if (ImGui::Checkbox(label, &on))
            {
                set(on);
                g_saved.*field = on;
                saved();
            }
            launchValue(variable);
            help(text);
        }

        void draw()
        {
            ImGui::SeparatorText("Picture");
            option("Anti-flicker filter", kNoDeflicker, &options::deflicker, &options::setDeflicker, &Saved::deflicker,
                   "The PS2's blur of each line over three, made for a TV (applies at once). Off: a sharper picture.");
            option("Mip levels", kMipmaps, &options::mipmaps, &options::setMipmaps, &Saved::mipmaps,
                   "Stage textures sampled with the game's own smaller copies in the distance (applies at once). Off: level 0 only.");
            ImGui::SeparatorText("16:9");
            {
                const char *modes[] = {"Standard (the game's own)", "Modern (retouched)"};
                int mode = twoD::wide2d() > 0.0f ? 1 : 0;
                if (ImGui::Combo("Interface", &mode, modes, 2))
                {
                    twoD::setWide2d(mode == 1 ? 1.0f : 0.0f);
                    g_saved.wide2d = mode == 1;
                    saved();
                }
                launchValue(kWide2d);
                help("Modern: with the game's 16:9 setting, the menus, the HUD and the buttons at their own shape and placed for "
                     "16:9, and the port's other retouches. Standard: the game as it draws itself (stretched in 16:9). Each "
                     "mode's corrections are its own (applies at once).");
                bool zoom = twoD::wideZoom() > 1.0f;
                if (ImGui::Checkbox("Fight zoom", &zoom))
                {
                    twoD::setWideZoomOn(zoom);
                    g_saved.wideZoom = zoom;
                    saved();
                }
                launchValue(kWideZoom);
                help("With the game's 16:9 setting, the fights' 3D zoomed in a little (1.1), the fighters brought back towards "
                     "the sides (applies at once).");
            }
            option("Modern fonts (test)", kTtfFonts, &sc3::fonts::on, &sc3::fonts::setOn, &Saved::ttfFonts,
                   "Modern interface: on the mode menu and its books, the menus' letters written with EB Garamond SemiBold and the help's (the help "
                   "band, the descriptions) with BIZ UDPMincho Regular; on the title screen and in fights (names, PAUSE J1, the pause menu), EB Garamond SemiBold; a fight's timer, Cinzel (applies "
                   "at once). Off: the game's letters.");
            ImGui::SeparatorText("Controller");
            {
                const char *names[] = {"Auto (the controller plugged in)", "PlayStation", "Xbox", "Nintendo Switch", "The game's own"};
                int choice = static_cast<int>(buttons::choice());
                if (ImGui::Combo("Buttons on screen", &choice, names, 5))
                {
                    buttons::setChoice(static_cast<buttons::Choice>(choice));
                    g_saved.buttons = choice;
                    saved();
                }
                launchValue(kButtons);
                help("The buttons the game shows, in HD (applies at once). Auto: the first controller's kind, PlayStation's "
                     "when it is none of the three.");
                bool filledButtons = buttons::filled();
                if (ImGui::Checkbox("Coloured buttons", &filledButtons))
                {
                    buttons::setFilled(filledButtons);
                    g_saved.buttonsFilled = filledButtons;
                    saved();
                }
                help("PlayStation's and Xbox's face buttons filled with their colour, the symbol cut out of them. Off: dark "
                     "buttons, the symbol in colour, as on the controllers.");
            }
            ImGui::SeparatorText("Boot");
            if (kEuropeanDisc)
            {
                int current = 0;
                for (int i = 0; i < 5; ++i)
                    if (options::language() == kLanguageCodes[i])
                        current = i;
                if (ImGui::Combo("Language", &current, kLanguageNames, 5))
                {
                    options::setLanguage(kLanguageCodes[current]);
                    g_saved.language = kLanguageCodes[current];
                    saved();
                }
                launchValue(kLanguage);
                help("The game's language, the disc's own (applies at the next launch).");
            }
            option("Modern start-up", kModernStart, &loading::modernStart, &loading::setModernStart, &Saved::modernStart,
                   "With a save on the card, its checks hidden under a loading screen, the logos skipped at a press (applies at "
                   "the next launch). Off: the game's own start-up.");
            option("Publisher's logo", kLogoFilm, &options::logoFilm, &options::setLogoFilm, &Saved::logoFilm,
                   "The publisher's logo film played at start-up (applies at the next launch). Off: left out, the game goes on to "
                   "the title.");
            ImGui::SeparatorText("Sound");
            {
                int volume = options::movieVolume();
                if (ImGui::SliderInt("Movie volume", &volume, 0, 100, "%d %%"))
                {
                    options::setMovieVolume(volume);
                    g_saved.movieVolume = volume;
                }
                if (ImGui::IsItemDeactivatedAfterEdit())
                    saved();
                launchValue(kMovieVolume);
                help("The films' sound (the intro, the endings, the Chronicles'), against the rest of the game's (applies at "
                     "once). 100: as the game has it.");
            }
            ImGui::SeparatorText("Controls");
            {
                bool on = bozo::app::debug::lowLatencyOn();
                if (ImGui::Checkbox("Low latency", &on))
                {
                    bozo::app::debug::lowLatency.store(on ? 1 : 0);
                    g_saved.lowLatency = on;
                    saved();
                }
                launchValue(kLowLatency);
                help("Each frame started as late as the screen allows, so a press reaches the screen sooner (applies at once). "
                     "The game itself is unchanged. Off: frames on the game's own schedule.");
            }
            ImGui::SeparatorText("Memory card");
            option("Quick saves", kQuickSaves, &options::quickSaves, &options::setQuickSaves, &Saved::quickSaves,
                   "The memory card's messages that only tell (checking, loading, saving) not shown, their waits and sounds "
                   "left out (applies at once). Its questions and errors shown as ever. Off: the game's own.");
            if (!g_status.empty())
                ImGui::TextDisabled("%s", g_status.c_str());
        }

        // The Debug tab: the measures, the textures' tools and F12's, at once (kept in debug.ini); the detection's counts
        // live; where the logs and the debug folder are.
        void copyablePath(const char *button, const std::string &path)
        {
            ImGui::TextWrapped("%s", path.c_str());
            if (ImGui::Button(button))
                ImGui::SetClipboardText(path.c_str());
        }

        void drawDebug()
        {
            ImGui::TextDisabled("Each option applies at once and is kept for the next launches (debug.ini). Off, it costs nothing.");

            ImGui::SeparatorText("Measures");
            // On: the tab's, or a launcher's (Bench.bat's variables) until the tab says otherwise.
            static const bool launcher = environment("PS2X_FRAME_STATS") != nullptr;
            bool measures = bozo::app::debug::on(bozo::app::debug::frameStats, launcher);
            if (ImGui::Checkbox("Measures (as Bench.bat)", &measures))
            {
                applyMeasures(measures);
                g_debug.measures = measures;
                saveDebug();
            }
            help("In the log, every 2 s: the frames (smoothness), where their time goes, the fights' slow frames, the sound "
                 "queue, the screens and the loads between them, the reactivity. Light: the game plays as ever.");

            ImGui::SeparatorText("Textures");
            bool detect = sc3::texture_dump::detecting();
            if (ImGui::Checkbox("Texture detection", &detect))
            {
                sc3::texture_dump::setDetecting(detect, detectFolder());
                g_debug.detect = detect;
                saveDebug();
            }
            help("The pages the port does not find and the textures shown with no HD replacement: in the log, and as images in "
                 "debug/no_hd, ready for the upscale. The textures already on screen: when the game loads them again. Slows the "
                 "game: not with the measures.");
            if (sc3::texture_dump::detecting())
            {
                const sc3::texture_dump::Counts c = sc3::texture_dump::counts();
                const ImVec4 good(0.55f, 1.0f, 0.55f, 1.0f), bad(1.0f, 0.55f, 0.45f, 1.0f);
                ImGui::Indent();
                ImGui::TextColored(c.missing[0] + c.missing[1] ? bad : good, "Missing: %llu 2D page(s), %llu 3D texture(s)", c.missing[0],
                                   c.missing[1]);
                ImGui::TextColored(c.noHd[0] + c.noHd[1] + c.noHd[2] ? bad : good, "Without HD: %llu 2D, %llu 3D, %llu cut-out part(s)",
                                   c.noHd[0], c.noHd[1], c.noHd[2]);
                ImGui::TextDisabled("This session's new ones (those an earlier session found are not counted again).");
                ImGui::Unindent();
            }
            bool dump = sc3::texture_dump::dumping();
            if (ImGui::Checkbox("Dump the textures the game decodes", &dump))
            {
                sc3::texture_dump::setDumping(dump, dumpFolder());
                g_debug.dump = dump;
                saveDebug();
            }
            help("Each texture the game decodes, written once in debug/dump as <identity>.png (the "
                 "texture pack's names; those already there are not written again). The textures already on screen: when the game loads them again.");

            ImGui::SeparatorText("F12");
            bool draws = twoD::dump2d();
            if (ImGui::Checkbox("Draw list", &draws))
            {
                twoD::setDump2d(draws);
                g_debug.draws = draws;
                saveDebug();
            }
            help("F12 (or F10) also writes in the log every 2D draw and 3D part of its frame and the next (place, size, texture): "
                 "what a fix for a screen is made from. While on, F3 and F4 hide a kind of 3D part (tests).");
            static const bool capturesLauncher = environment("PS2X_SCREENSHOT_DIR") != nullptr;
            bool captures = g_debug.captures || capturesLauncher;
            if (ImGui::Checkbox("Screenshots in debug/captures", &captures))
            {
                applyCaptures(captures);
                g_debug.captures = captures;
                saveDebug();
            }
            help("F12's screenshots kept with the debugging's. Off: the user folder's screenshots.");

            ImGui::SeparatorText("Folders");
            copyablePath("Copy the logs folder's path", (bozo::app::userDirectory() / "logs").string());
            help("This session's log is SoulCaliburIII_Recomp.log, the two before it .1.log and .2.log (written as the game "
                 "plays, whatever launched it).");
            copyablePath("Copy the debug folder's path", debugFolder().string());
            help("no_hd (the detection), dump (the textures dumped), captures (F12), bench (Bench.bat's, "
                 "Determinism.bat's and Robot.bat's logs and pictures).");
            if (!g_debugStatus.empty())
                ImGui::TextDisabled("%s", g_debugStatus.c_str());
        }

        // The Cheats tab: for going through the game fast (one player only), and the mark they leave.
        void drawCheats()
        {
            {
                bool on = options::cheats();
                if (ImGui::Checkbox("Fights: I can't lose, the opponent falls at a blow", &on))
                    options::setCheats(on);
                help("In a fight, the fighter on the left can't lose and the one on the right falls at one blow; a blow the left takes "
                     "knocks the right out, a ring out of the left's is the right's (applies at "
                     "once, off again at each launch). Nothing in versus (player 2's controller playing).");
                bool forts = options::cheatForts();
                if (ImGui::Checkbox("Chronicle: enemy fortresses fall at a blow", &forts))
                    options::setCheatForts(forts);
                help("Chronicles of the Sword's map: every enemy fortress's durability kept at 1, it falls at the first blow "
                     "(applies at once, off again at each launch; on with Cheats.bat).");
                bool own = options::cheatOwnForts();
                if (ImGui::Checkbox("Chronicle: my fortresses can't be taken", &own))
                    options::setCheatOwnForts(own);
                help("Chronicles of the Sword's map: your fortresses' durability kept at its most (applies at once, off again at each "
                     "launch; on with Cheats.bat).");
                bool ownUnits = options::cheatOwnUnits();
                if (ImGui::Checkbox("Chronicle: my units lose no health", &ownUnits))
                    options::setCheatOwnUnits(ownUnits);
                help("Chronicles of the Sword's map: your units' health kept at its most when enemies attack them on the map "
                     "(applies at once, off again at each launch; on with Cheats.bat).");
                bool enemyUnits = options::cheatEnemyUnits();
                if (ImGui::Checkbox("Chronicle: enemy units fall at a blow", &enemyUnits))
                    options::setCheatEnemyUnits(enemyUnits);
                help("Chronicles of the Sword's map: the enemy units' health kept at 1, they fall at the first blow (applies at "
                     "once, off again at each launch; on with Cheats.bat).");
            }
        }
    }

    namespace
    {
        // The debugging's folders and files had French names before 10/12: renamed once to the English ones (nothing
        // lost; a name already taken is left alone).
        void renameOldDebugNames()
        {
            namespace fs = std::filesystem;
            std::error_code ec;
            const auto move = [&ec](const fs::path &from, const fs::path &to) {
                if (fs::exists(from, ec) && !fs::exists(to, ec))
                    fs::rename(from, to, ec);
            };
            const fs::path debug = debugFolder(), bench = debug / "bench";
            move(debug / "banc", bench);
            for (int i = 1; i <= 64; ++i)
                move(bench / ("banc_" + std::to_string(i) + ".txt"), bench / ("bench_" + std::to_string(i) + ".txt"));
            move(bench / "fige", bench / "frozen");
            move(bench / "frozen" / "journal.txt", bench / "frozen" / "log.txt");
            move(bench / "cartes", bench / "cards");
            move(bench / "utilisateur", bench / "user_run");
            move(bench / "enregistrement.txt", bench / "recording.txt");
            move(bench / "enregistrement_journal.txt", bench / "recording_log.txt");
            for (const char *n : {"1", "2"})
            {
                move(bench / (std::string("combat_") + n + ".txt"), bench / (std::string("fight_") + n + ".txt"));
                move(bench / (std::string("combat_captures_") + n), bench / (std::string("fight_captures_") + n));
                move(bench / (std::string("determinisme_") + n + ".txt"), bench / (std::string("determinism_") + n + ".txt"));
            }
            move(bench / "robot_captures" / "precedente", bench / "robot_captures" / "previous");
            move(bench / "robot_captures" / "derniere", bench / "robot_captures" / "latest");
            move(bench / "robot_precedent.txt", bench / "robot_previous.txt");
            move(debug / "no_hd" / "autres", debug / "no_hd" / "other");
        }
    }

    void applyDebug()
    {
        renameOldDebugNames();
        loadDebug();
        // debug.ini's choices at the launch; a launcher's own variables (Bench.bat, Detection.bat) when it says off.
        if (g_debug.measures)
            applyMeasures(true);
        if (g_debug.detect)
            sc3::texture_dump::setDetecting(true, detectFolder());
        if (g_debug.draws)
            twoD::setDump2d(true);
        if (g_debug.dump)
            sc3::texture_dump::setDumping(true, dumpFolder());
        if (g_debug.captures)
            applyCaptures(true);
    }

    void install()
    {
        load();
        if (!bozo::app::userDirectory().empty())
            sc3::fonts::setHistoryFile((bozo::app::userDirectory() / "fonts_seen.txt").string());
        if (!environment(kNoDeflicker))
            options::setDeflicker(g_saved.deflicker);
        if (!environment(kMipmaps))
            options::setMipmaps(g_saved.mipmaps);
        if (!environment(kButtons))
            buttons::setChoice(static_cast<buttons::Choice>(g_saved.buttons));
        buttons::setFilled(g_saved.buttonsFilled);
        if (!environment(kWide2d))
            twoD::setWide2d(g_saved.wide2d ? 1.0f : 0.0f);
        if (!environment(kWideZoom))
            twoD::setWideZoomOn(g_saved.wideZoom);
        if (!environment(kLanguage) && !g_saved.language.empty())
            options::setLanguage(g_saved.language);
        if (!environment(kModernStart))
            loading::setModernStart(g_saved.modernStart);
        if (!environment(kMoviePack))
            options::setMoviePack(g_saved.moviePack);
        if (!environment(kLogoFilm))
            options::setLogoFilm(g_saved.logoFilm);
        if (!environment(kQuickSaves))
            options::setQuickSaves(g_saved.quickSaves);
        if (!environment(kMovieVolume))
            options::setMovieVolume(g_saved.movieVolume);
        if (!environment(kTtfFonts))
            sc3::fonts::setOn(g_saved.ttfFonts);
        if (!environment(kLowLatency))
            bozo::app::debug::lowLatency.store(g_saved.lowLatency ? 1 : 0);
        bozo::app::ui::registerTab("Game", &draw);
        bozo::app::ui::registerTab("Cheats", &drawCheats);
        bozo::app::ui::registerTab("Debug", &drawDebug);
        // The texture pack has every texture in HD: the Video tab's texture upscaling off and greyed out while it is on
        // (bozoengine-upscale-pack.patch; at the launch too: sc3_window.cpp).
        bozo::app::ui::setUpscaleOffWithTexturePack(true);
        // The Video tab's: the HD movies, after the texture pack.
        bozo::app::ui::registerVideoOptions([] {
            option("HD movies", kMoviePack, &options::moviePack, &options::setMoviePack, &Saved::moviePack,
                   "The upscaled movies of the movie_pack folder, in place of the disc's (from the next movie). Off: the "
                   "disc's.");
        });
    }
}
