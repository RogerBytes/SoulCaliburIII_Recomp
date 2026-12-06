#include "sc3_settings.h"

#include "sc3_port.h"

#include "bozo/app/app.h"
#include "bozo/app/settings_tabs.h"

#include <imgui.h>
#include <SDL3/SDL.h>

#include <algorithm>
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
        };
        Saved g_saved;
        std::string g_status;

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
                    "# wide_2d: on (the 2D at its own proportions in 16:9) or off (stretched). wide_zoom: on (the fights' 3D zoomed\n"
                    "# 1.1 in 16:9) or off.\n"
                    "# language, the European disc only: en, fr, de, es or it (at the next launch; none: English).\n"
                    "# modern_start: on (with a save, the memory card's screens hidden under a loading screen) or off (the game's own).\n"
                    "\n[sc3]\n"
                 << "deflicker = " << (g_saved.deflicker ? "on" : "off") << "\n"
                 << "mipmaps = " << (g_saved.mipmaps ? "on" : "off") << "\n"
                 << "buttons = " << kButtonNames[g_saved.buttons] << "\n"
                 << "buttons_filled = " << (g_saved.buttonsFilled ? "on" : "off") << "\n"
                 << "wide_2d = " << (g_saved.wide2d ? "on" : "off") << "\n"
                 << "wide_zoom = " << (g_saved.wideZoom ? "on" : "off") << "\n"
                 << "language = " << g_saved.language << "\n"
                 << "modern_start = " << (g_saved.modernStart ? "on" : "off") << "\n";
            return static_cast<bool>(file);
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

        // Quit the game from the window (a controller opens it with its Home button): at the top right, asked once more.
        void quitButton()
        {
            const char *label = "Quit game";
            const float width = ImGui::CalcTextSize(label).x + ImGui::GetStyle().FramePadding.x * 2.0f;
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, ImGui::GetContentRegionAvail().x - width));
            if (ImGui::Button(label))
                ImGui::OpenPopup("Quit Soulcalibur III?");
            if (ImGui::BeginPopupModal("Quit Soulcalibur III?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
            {
                ImGui::TextUnformatted("The game ends now (what is not saved on the memory card is lost).");
                if (ImGui::Button("Quit"))
                {
                    SDL_Event event{};
                    event.type = SDL_EVENT_QUIT;
                    SDL_PushEvent(&event);
                    ImGui::CloseCurrentPopup();
                }
                ImGui::SameLine();
                if (ImGui::Button("Cancel"))
                    ImGui::CloseCurrentPopup();
                ImGui::SetItemDefaultFocus();
                ImGui::EndPopup();
            }
        }

        void draw()
        {
            quitButton();
            ImGui::SeparatorText("Picture");
            option("Anti-flicker filter", kNoDeflicker, &options::deflicker, &options::setDeflicker, &Saved::deflicker,
                   "The PS2's blur of each line over three, made for a TV (applies at once). Off: a sharper picture.");
            option("Mip levels", kMipmaps, &options::mipmaps, &options::setMipmaps, &Saved::mipmaps,
                   "Stage textures sampled with the game's own smaller copies in the distance (applies at once). Off: level 0 only.");
            ImGui::SeparatorText("16:9");
            {
                bool on = twoD::wide2d() > 0.0f;
                if (ImGui::Checkbox("2D at its own proportions", &on))
                {
                    twoD::setWide2d(on ? 1.0f : 0.0f);
                    g_saved.wide2d = on;
                    saved();
                }
                launchValue(kWide2d);
                help("With the game's 16:9 setting, the menus, the HUD and the buttons drawn at their own shape instead of stretched "
                     "(applies at once).");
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
            if (!g_status.empty())
                ImGui::TextDisabled("%s", g_status.c_str());
        }
    }

    void install()
    {
        load();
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
        bozo::app::ui::registerTab("Game", &draw);
    }
}
