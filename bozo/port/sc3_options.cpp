// The picture's options the player sets: the PS2's anti-flicker filter on the display copy and the stage materials' mip
// levels, both on as the console draws them. Read on the game's thread, set from the settings window's.
#include "sc3_port.h"

#include <atomic>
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
