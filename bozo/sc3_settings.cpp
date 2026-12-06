#include "sc3_settings.h"

#include "sc3_port.h"

#include "bozo/app/app.h"
#include "bozo/app/settings_tabs.h"

#include <imgui.h>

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
            bool palDialog = false;
            std::string language; // en, fr, de, es, it ("": the console's, English)
        };
        Saved g_saved;
        std::string g_status;

        constexpr const char *kNoDeflicker = "SC3_NO_DEFLICKER";
        constexpr const char *kMipmaps = "SC3_MIPMAPS";
        constexpr const char *kPalDialog = "SC3_PAL_DIALOG";
        constexpr bool kEuropeanDisc = std::string_view(region::kBootElf) == "SCES_533.12";
        constexpr const char *kLanguage = "SC3_LANGUAGE";
        constexpr const char *kLanguageCodes[] = {"en", "fr", "de", "es", "it"};
        constexpr const char *kLanguageNames[] = {"English", "Fran\xc3\xa7" "ais", "Deutsch", "Espa\xc3\xb1" "ol", "Italiano"};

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
                else if (name == "pal_dialog")
                    parseOnOff(value, g_saved.palDialog);
                else if (name == "language")
                {
                    for (const char *code : kLanguageCodes)
                        if (value == code)
                            g_saved.language = code;
                }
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
                    "# pal_dialog, the European disc only: on (its PAL50 / PAL60 question at boot) or off (PAL60 without asking).\n"
                    "# language, the European disc only: en, fr, de, es or it (at the next launch; none: English).\n"
                    "\n[sc3]\n"
                 << "deflicker = " << (g_saved.deflicker ? "on" : "off") << "\n"
                 << "mipmaps = " << (g_saved.mipmaps ? "on" : "off") << "\n"
                 << "pal_dialog = " << (g_saved.palDialog ? "on" : "off") << "\n"
                 << "language = " << g_saved.language << "\n";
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

        void draw()
        {
            ImGui::SeparatorText("Picture");
            option("Anti-flicker filter", kNoDeflicker, &options::deflicker, &options::setDeflicker, &Saved::deflicker,
                   "The PS2's blur of each line over three, made for a TV (applies at once). Off: a sharper picture.");
            option("Mip levels", kMipmaps, &options::mipmaps, &options::setMipmaps, &Saved::mipmaps,
                   "Stage textures sampled with the game's own smaller copies in the distance (applies at once). Off: level 0 only.");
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
            if (kEuropeanDisc)
                option("PAL50 / PAL60 question", kPalDialog, &options::palDialog, &options::setPalDialog, &Saved::palDialog,
                       "The disc's question at boot, 50 or 60 Hz, made for a TV that could not show 60 (applies at the next "
                       "boot). Off: the game starts in PAL60 without asking.");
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
        if (!environment(kPalDialog))
            options::setPalDialog(g_saved.palDialog);
        if (!environment(kLanguage) && !g_saved.language.empty())
            options::setLanguage(g_saved.language);
        bozo::app::ui::registerTab("Game", &draw);
    }
}
