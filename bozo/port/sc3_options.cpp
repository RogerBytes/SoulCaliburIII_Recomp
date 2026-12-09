// The picture's options the player sets: the PS2's anti-flicker filter on the display copy and the stage materials' mip
// levels, both on as the console draws them. Read on the game's thread, set from the settings window's.
#include "sc3_port.h"

#include <atomic>
#include <cstdio>
#include <algorithm>
#include <cstdlib>
#include <mutex>
#include <string>

namespace sc3::options
{
    namespace
    {
        std::atomic<bool> g_deflicker = []
        {
            const char *setting = std::getenv("SC3_NO_DEFLICKER");
            return !(setting && *setting != '\0' && *setting != '0');
        }();
        std::atomic<bool> g_mipmaps = []
        {
            const char *setting = std::getenv("SC3_MIPMAPS");
            return !(setting && *setting == '0');
        }();
    }

    namespace
    {
        std::atomic<bool> g_moviePack = []
        {
            const char *setting = std::getenv("SC3_MOVIE_PACK");
            return !(setting && *setting == '0');
        }();
    }

    namespace
    {
        std::atomic<bool> g_logoFilm = []
        {
            const char *setting = std::getenv("SC3_LOGO_FILM");
            return setting && *setting != '\0' && *setting != '0';
        }();
    }

    namespace
    {
        std::atomic<bool> g_quickSaves = []
        {
            const char *setting = std::getenv("SC3_QUICK_SAVES");
            return !(setting && *setting == '0');
        }();
    }

    namespace
    {
        std::atomic<bool> g_cheats = []
        {
            const char *setting = std::getenv("SC3_CHEAT");
            return setting && *setting != '\0' && *setting != '0';
        }();
        std::atomic<bool> g_cheatsUsed{false};
        // The Chronicle's enemy fortresses at a blow (SC3_CHEAT too, or the Cheats tab's).
        std::atomic<bool> g_cheatOwnUnits = []
        {
            const char *setting = std::getenv("SC3_CHEAT");
            return setting && *setting != '\0' && *setting != '0';
        }();
        std::atomic<bool> g_cheatEnemyUnits = []
        {
            const char *setting = std::getenv("SC3_CHEAT");
            return setting && *setting != '\0' && *setting != '0';
        }();
        std::atomic<bool> g_cheatOwnForts = []
        {
            const char *setting = std::getenv("SC3_CHEAT");
            return setting && *setting != '\0' && *setting != '0';
        }();
        std::atomic<bool> g_cheatForts = []
        {
            const char *setting = std::getenv("SC3_CHEAT");
            return setting && *setting != '\0' && *setting != '0';
        }();
        // The films' sound, in percent (SC3_MOVIE_VOLUME, else the Game tab's): 100 as the game has it.
        std::atomic<int> g_movieVolume = []
        {
            const char *setting = std::getenv("SC3_MOVIE_VOLUME");
            return setting && *setting ? std::clamp(std::atoi(setting), 0, 100) : 100;
        }();
        std::atomic<void (*)()> g_cheatsMarked{nullptr};
    }

    int movieVolume() { return g_movieVolume.load(std::memory_order_relaxed); }
    void setMovieVolume(int percent) { g_movieVolume.store(std::clamp(percent, 0, 100), std::memory_order_relaxed); }
    bool cheats() { return g_cheats.load(std::memory_order_relaxed); }
    void setCheats(bool on) { g_cheats.store(on, std::memory_order_relaxed); }
    bool cheatOwnUnits() { return g_cheatOwnUnits.load(std::memory_order_relaxed); }
    void setCheatOwnUnits(bool on) { g_cheatOwnUnits.store(on, std::memory_order_relaxed); }
    bool cheatEnemyUnits() { return g_cheatEnemyUnits.load(std::memory_order_relaxed); }
    void setCheatEnemyUnits(bool on) { g_cheatEnemyUnits.store(on, std::memory_order_relaxed); }
    bool cheatOwnForts() { return g_cheatOwnForts.load(std::memory_order_relaxed); }
    void setCheatOwnForts(bool on) { g_cheatOwnForts.store(on, std::memory_order_relaxed); }
    bool cheatForts() { return g_cheatForts.load(std::memory_order_relaxed); }
    void setCheatForts(bool on) { g_cheatForts.store(on, std::memory_order_relaxed); }
    bool cheatsUsed() { return g_cheatsUsed.load(std::memory_order_relaxed); }
    void setCheatsUsed(bool used) { g_cheatsUsed.store(used, std::memory_order_relaxed); }
    void onCheatsUsed(void (*marked)()) { g_cheatsMarked.store(marked, std::memory_order_relaxed); }
    void noteCheatUsed()
    {
        if (g_cheatsUsed.exchange(true, std::memory_order_relaxed))
            return;
        std::fprintf(stderr, "[sc3:cheat] cheats used: marked for good (sc3.ini, cheats_used)\n");
        if (void (*marked)() = g_cheatsMarked.load(std::memory_order_relaxed))
            marked();
    }

    bool quickSaves() { return g_quickSaves.load(std::memory_order_relaxed); }
    void setQuickSaves(bool on) { g_quickSaves.store(on, std::memory_order_relaxed); }
    bool logoFilm() { return g_logoFilm.load(std::memory_order_relaxed); }
    void setLogoFilm(bool on) { g_logoFilm.store(on, std::memory_order_relaxed); }
    bool moviePack() { return g_moviePack.load(std::memory_order_relaxed); }
    void setMoviePack(bool on) { g_moviePack.store(on, std::memory_order_relaxed); }
    bool deflicker() { return g_deflicker.load(std::memory_order_relaxed); }
    void setDeflicker(bool on) { g_deflicker.store(on, std::memory_order_relaxed); }
    bool mipmaps() { return g_mipmaps.load(std::memory_order_relaxed); }
    void setMipmaps(bool on) { g_mipmaps.store(on, std::memory_order_relaxed); }

    namespace
    {
        std::mutex g_languageMutex;
        std::string g_language = []
        {
            const char *setting = std::getenv("SC3_LANGUAGE");
            return std::string(setting ? setting : "");
        }();
    }

    std::string language()
    {
        std::lock_guard<std::mutex> lock(g_languageMutex);
        return g_language;
    }
    void setLanguage(const std::string &code)
    {
        std::lock_guard<std::mutex> lock(g_languageMutex);
        g_language = code;
    }
}
