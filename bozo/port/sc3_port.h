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
        void stateLoaded();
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
        // The game's 16:9 setting (*(ScreenMode) +0x50), as the frame shows it (false before the game runs).
        bool wideSetting();
        // Context 2's XYOFFSET against the frame's origin (0x6C00, 0x7200), in pixels, as the game last set it (0 when the
        // same): a context 2 draw lands at its coordinates minus this.
        void contextOffset(float &dx, float &dy);
    }
    namespace meshes { void install(Registry &runtime); void shutdown(); }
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
        bool picture(PS2Runtime *runtime, uint32_t handle, uint32_t known, std::vector<uint32_t> &rgba, uint32_t &width, uint32_t &height, uint32_t &number);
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
        bool palDialog();
        void setPalDialog(bool on);
    }
    void statsLine(const char *format, ...) __attribute__((format(printf, 1, 2)));
    // The console language the game reads from the OSD settings: SC3_LANGUAGE (en, fr, de, es, it; the PAL disc has all
    // five), English when unset. Set at _InitSys, before the game reads it.
    void applyLanguage(PS2Runtime *runtime);
    // After the game's last frame, while the renderer still exists: players stopped, every texture and draw the port keeps released.
    void shutdown();
    void state(bozo::state::Archive &a, Runtime *runtime);
    std::string unsaveable();
}
