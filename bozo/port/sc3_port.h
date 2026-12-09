// SC3's port on BozoEngine: what every port file includes. The context helpers (bozo/context.h), the generated
// functions by name (sc3_functions.h, made by bozo-recomp from the disc's ELF with SC3's externals), the game's
// addresses for that disc (sc3_region.h: sc3::addr and sc3::fn, from sc3_addresses.txt) and the port API
// (bozo/port.h). Each subsystem registers its overrides from its own install(), called by applySc3 (sc3_port.cpp).
#pragma once

#include "bozo/context.h"
#include "bozo/port.h"
#include "bozo/recomp.h"
#include "sc3_functions.h"
#include "sc3_region.h"

#include <memory>
#include <string>
#include <vector>

using PS2Runtime = Runtime;

namespace bozo::render
{
    struct Texture;
}

namespace sc3
{
    using Registry = bozo::port::Registry;

    constexpr uint32_t kEntry = 0x100008u;

    namespace frame
    {
        void install(Registry &runtime);
        void state(bozo::state::Archive &a);
    }
    namespace clock
    {
        void install(Registry &runtime);
        void state(bozo::state::Archive &a);
        // The horizontal blanks so far, 16 bits; reading the same count again charges a line (a poll takes time).
        uint32_t lines(PS2Runtime *runtime, R5900Context *ctx);
        uint32_t linesSinceVblank(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
        // In real time, the frame's start on the EE clock and on the host's (each frame end): the polls of the lines
        // and of the frame clock keep the EE no further ahead of the host than it is here.
        void anchor(PS2Runtime *runtime);
        // A field in EE cycles and in seconds, at the rate the game set the display to (PAL 50 Hz, NTSC and PAL60
        // 59.94 Hz).
        constexpr uint64_t kNtscFieldCycles = bozo::port::kEeClockHz * 1001u / 60000u;
        uint64_t fieldCycles(PS2Runtime *runtime);
        double fieldSeconds(PS2Runtime *runtime);
    }
    namespace packet
    {
        void install(Registry &runtime);
        void copyScratchpad(PS2Runtime *runtime, uint32_t ram, uint32_t scratchpad, uint32_t quadwords, bool toScratchpad);
        void closeDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
        void closeFixed(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
    }
    namespace ot
    {
        void install(Registry &runtime);
        void kick(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
        void dropFrame(uint8_t *rdram);
        void stateLoaded();
        // A frame with no kick (a movie's): presents what the renderer holds.
        void presentAlone();
        void holdStill();
        bool hidden(uint32_t address);
        // The frame being built draws the full-screen movie's picture last, over GS rectangle (x0, y0)-(x1, y1).
        void drawMovie(uint8_t *rdram, float x0, float y0, float x1, float y1);
        void shutdown();
    }
    namespace twoD
    {
        void install(Registry &runtime);
        void shutdown();
        // The game's 16:9 setting (*(ScreenMode) +0x50): the window stretches its picture to 16:9 while it is on.
        bool screenWide();
        // The card folder (the one holding mc0 and mc1): the start-up screens' 16:9 from the setting last seen with a save there.
        void setCardFolder(const std::string &folder);
        // This game's save on the card (setCardFolder's folder).
        bool saveOnCard();
        // Context 2's XYOFFSET against context 1's (0x6C00, 0x7200), in pixels, as the game last set it (0 when the same): a
        // context 2 draw lands at its coordinates minus this.
        void contextOffset(float &dx, float &dy);
        // The scene the game is in (*(Scene)): 0xB the character select, 0x8 a fight; ~0 before the game runs.
        uint32_t scene();
        // 16:9 adjustments, read once from the environment. SC3_WIDE_ZOOM: the 3D (meshes and their effects) zoomed about
        // the centre in a fight, 1 none (the 16:9 view shows more at the sides: a little zoom brings the fighters back
        // towards them). SC3_WIDE_2D: the 2D the window stretches to 16:9 brought back towards its own proportions, 0 none,
        // 1 its 4:3 shape (narrower, its height kept), about the screen's centre so that pieces stay together, a draw against a
        // side of the screen held against it (the pillars); full-width pictures (backgrounds, fades) stay stretched.
        float wideZoom();
        float wide2d();
        // From the settings window (Game tab, sc3.ini): applied from the next frame. Any thread. The fight zoom on (1.1) or off.
        void setWide2d(float amount);
        constexpr float kWideZoomOn = 1.1f;
        void setWideZoomOn(bool on);
        // SC3_2D_DUMP=1: every 2D draw of one frame, two seconds into each scene, written to stderr (its place, size,
        // texture): what the 16:9 rules for a screen are made from.
        bool dump2d();
    }
    namespace meshes
    {
        void install(Registry &runtime);
        void shutdown();
        // The character select's move out to a side (16:9) for something drawn about this x (GS coordinates): a fighter's
        // models, and the 2D the scene projects with them (the fog a fighter comes out of). 0 elsewhere.
        // ownSide: by its own middle's side (a fighter's smoke: it lay on the other fighter's sword, and went with it).
        float selectShift(float centreX, bool ownSide = false);
        // The arena select's preview drawn lately (scene 0xB, no fighter drawn lately).
        bool arenaPreview();
        // The screen origin's move the game gave the GS's 2D (ScreenOffset with 0x4000), as the frame's playback is at.
        void gifOffset(float &x, float &y);
        // The weapon select's weapon drawn lately (the screen origin moved to -160 -94 in the last frames).
        bool weaponShown();
    }
    // The start-up loading screen (sc3_loading.cpp): over the memory card's screens and the first loads, with a save on the card.
    namespace loading
    {
        // The card folder, and whether this game's save is on it (else the game's own screens). SC3_MODERN_START=0: the
        // game's own start-up, no loading screen.
        void setCard(const std::string &folder, bool saveOnCard);
        // The settings window's choice (Game tab, sc3.ini; SC3_MODERN_START at launch), taken by setCard: at the next launch.
        bool modernStart();
        void setModernStart(bool on);
        // The words under it ("Loading" in the game's language), white on transparent, alpha 255 opaque.
        void setText(std::vector<uint32_t> rgba, uint32_t width, uint32_t height);
        // The quick saves' words ("Please wait" in the game's language), under the spinner at the screen's middle.
        void setWaitText(std::vector<uint32_t> rgba, uint32_t width, uint32_t height);
        // The screen shown now (the sound is muted while it is).
        bool active();
        // namcoStep: the Namco logo's loads, 0 to 8 (8 done: the logo can be passed), ~0 not known.
        void frame(uint32_t scene, uint32_t namcoStep);
        void noteDiscRead();
        // A film's picture drawn this frame (ot::kick): the modern start-up's wait for the intro film ends at its first.
        void noteFilm(bool shown);
        // A skip of the logos going on: its frames not shown (the screens it goes through not seen), the last picture held.
        void setCurtain(bool on);
        bool curtain();
    }
    namespace buttons
    {
        enum class Kind : uint8_t
        {
            PlayStation = 0,
            Xbox = 1,
            Switch = 2
        };
        // The settings window's choice (Game tab, sc3.ini; SC3_BUTTONS at launch): Auto the first controller's kind, Game
        // the game's own page. Any thread.
        enum class Choice : uint8_t
        {
            Auto = 0,
            PlayStation = 1,
            Xbox = 2,
            Switch = 3,
            Game = 4
        };
        Choice choice();
        void setChoice(Choice choice);
        // PlayStation's and Xbox's face buttons filled with their colour, the symbol cut out (else dark, the symbol in colour).
        bool filled();
        void setFilled(bool on);
        // The kind of the first controller plugged in (the window's, SDL's), for Auto.
        void setDetector(Kind (*detect)());
        // The button page to draw instead of the game's (null: the game's own), the controller's kind looked at again every second.
        std::shared_ptr<const bozo::render::Texture> page();
        // The font's 8 d-pads in the same kind (null: the game's own), in a row: all lit, up and down, left and right, up,
        // down, left, right, none.
        std::shared_ptr<const bozo::render::Texture> dpads();
    }
    namespace textures { void install(Registry &runtime); void shutdown(); }
    namespace vu0 { void install(Registry &runtime); }
    namespace movies
    {
        void install(Registry &runtime);
        // At every frame end: the movies' clocks, pictures and soundtracks.
        void tick(PS2Runtime *runtime);
        // A smaller movie's current picture by Sofdec handle, for the 2D builders: RGBA rows (alpha 0x80 = 1.0), nothing copied while `known` is
        // its number.
        bool picture(PS2Runtime *runtime, uint32_t handle, uint32_t known, std::vector<uint32_t> &rgba, uint32_t &width, uint32_t &height, uint32_t &number,
                     uint32_t &scale);
        std::shared_ptr<const bozo::render::Texture> fullScreenPicture();
        // The part of the full-screen film shown, u0 v0 u1 v1 of its picture: with the game's 16:9 setting on, its black
        // bands left out, kept in proportion and centred (else, or when it has none, the whole picture).
        void filmView(float view[4]);
        void shutdown();
        std::string unsaveable();
        void stateLoaded();
    }
    namespace audio { void install(Registry &runtime); }
    namespace options
    {
        // The display copy's 1, 2, 1 blur over three lines, the TV's anti-flicker filter (SC3_NO_DEFLICKER=1: off).
        bool deflicker();
        // Textures sampled with the mip levels TEX1 asks for (SC3_MIPMAPS=0: level 0 only).
        bool mipmaps();
        // Any thread; the next frame draws with it (sc3's settings window, bozo/sc3_settings.h).
        void setDeflicker(bool on);
        void setMipmaps(bool on);
        // The movie pack's HD movies (movie_pack/) played in place of the disc's (SC3_MOVIE_PACK=0: the disc's): from the
        // next movie opened.
        bool moviePack();
        void setMoviePack(bool on);
        // The publisher's logo film at start-up played (SC3_LOGO_FILM=1, else the Game tab's; off: left out): taken at the
        // film's start.
        bool logoFilm();
        void setLogoFilm(bool on);
        // Quick saves (SC3_QUICK_SAVES=0: off, else the Game tab's; on by default): the memory card's messages that only
        // tell (checking, loading, saving) not shown, not waited on, their sounds not played; its questions and errors as
        // the game has them.
        bool quickSaves();
        void setQuickSaves(bool on);
        // The films' sound volume in percent, 0 to 100 (SC3_MOVIE_VOLUME, else the Game tab's slider; 100 by default).
        int movieVolume();
        void setMovieVolume(int percent);
        // Cheats (SC3_CHEAT=1 or the Game tab's, off at each launch): in a fight, the fighter on the left can't lose, the
        // one on the right falls at one blow; nothing when player 2's controller plays (versus).
        bool cheats();
        void setCheats(bool on);
        // The Chronicle's map (Cheats tab, also SC3_CHEAT; off at each launch): the enemy fortresses' durability kept at 1,
        // they fall at the first blow.
        bool cheatForts();
        void setCheatForts(bool on);
        // The player's own fortresses kept at their most durability (can't be taken).
        bool cheatOwnForts();
        void setCheatOwnForts(bool on);
        // The Chronicle's units on the map: the player's keep their health; the enemy's fall at the first blow.
        bool cheatOwnUnits();
        void setCheatOwnUnits(bool on);
        bool cheatEnemyUnits();
        void setCheatEnemyUnits(bool on);
        // Marked for good (sc3.ini, cheats_used) as soon as a cheat has acted in a fight: the netplay and the like to come
        // read it (a game played with cheats refused).
        bool cheatsUsed();
        void setCheatsUsed(bool used);
        // Called once when the mark is first made (the settings save it).
        void onCheatsUsed(void (*marked)());
        void noteCheatUsed();
        // The European disc's language (en, fr, de, es, it; "" the console's, English): SC3_LANGUAGE, else the settings
        // window's (Game tab, sc3.ini). Taken at the game's start (applyLanguage): a change is for the next launch.
        std::string language();
        void setLanguage(const std::string &code);
    }
    void statsLine(const char *format, ...) __attribute__((format(printf, 1, 2)));
    // The console language the game reads from the OSD settings: options::language (SC3_LANGUAGE or the Game tab: en, fr,
    // de, es, it; the PAL disc has all five), English when unset. Set at _InitSys, before the game reads it.
    void applyLanguage(PS2Runtime *runtime);
    // The console set to 16:9, before the game reads it.
    void applyAspect(PS2Runtime *runtime);
    // After the game's last frame, while the renderer still exists: players stopped, every texture and draw the port keeps released.
    void shutdown();
    void state(bozo::state::Archive &a, Runtime *runtime);
    std::string unsaveable();
}
