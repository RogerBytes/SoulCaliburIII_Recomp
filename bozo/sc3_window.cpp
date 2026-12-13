// sc3: Soulcalibur III on BozoEngine in a window, in real time. The free host as sc3-headless runs it, on the host's
// clock, each frame presented in an SDL3 window through OpenGL 3.3 (bozo::app::runWindow). The pads: the PC's devices
// through input.ini (bozo::app::DevicePad), or the frame-keyed scripts given.
//
//   sc3 [--iso image] [--elf SLUS_212.16] [--card-dir dir] [--width w --height h] [--fullscreen] [--no-vsync]
//       [--render-scale s] [--capture-dir dir] [--capture-frames n,n,...] [--quit-after n] [--lockstep] [--pad-script [n=]file]...
//       [--print] [--no-sound] [--audio-latency ms] [--wav file] [--save-state file --save-state-at n]
//       [--load-state file [--load-state-at n]]  F5 saves, F7 loads, F6 / Shift+F6 pick the slot
//
// The user folder is SoulCaliburIII_Recomp (PS2X_USER_DIR overrides it): input.ini, video.ini, sc3.ini (the settings'
// Game tab, bozo/sc3_settings.h), the memory cards (mc0, mc1) and the logs.
#include "bozo/app/live_debug.h"
#include "sc3_log.h"
#include "sc3_main.h"
#include "sc3_settings.h"
// Built with the window here (rae-support: cmake/bozo.cmake left as it was, the packs not made again).
#include "sc3_settings.cpp"

#include "bozo/app/app.h"
#include "bozo/app/audio_device.h"
#include "bozo/app/determinism.h"
#include "bozo/app/device_pad.h"
#include "bozo/app/input_bindings.h"
#include "bozo/app/video_settings.h"
#include "bozo/app/window.h"
#include "bozo/audio/wav.h"
#include "bozo/ee/dispatcher.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#if defined(_WIN32)
#include <windows.h>
#endif

#include <SDL3/SDL.h>

#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "imstb_truetype.h"

namespace
{
    // SC3_BUTTONS=auto: the first controller's kind, as SDL names it (sc3_buttons.cpp).
    sc3::buttons::Kind padKind()
    {
        int count = 0;
        SDL_JoystickID *pads = SDL_GetGamepads(&count);
        SDL_GamepadType type = SDL_GAMEPAD_TYPE_UNKNOWN;
        if (pads && count > 0)
            type = SDL_GetGamepadTypeForID(pads[0]);
        SDL_free(pads);
        switch (type)
        {
        case SDL_GAMEPAD_TYPE_XBOX360:
        case SDL_GAMEPAD_TYPE_XBOXONE:
            return sc3::buttons::Kind::Xbox;
        case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
        case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
        case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
        case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
            return sc3::buttons::Kind::Switch;
        default:
            return sc3::buttons::Kind::PlayStation;
        }
    }

    // The loading screen's words ("Loading" in the game's language, options::language) drawn with the system's sans-serif font,
    // as Ludis's loading screen has them (sans-serif, regular, 16 pixels: here at 4 times that, 64), cut to their ink:
    // white, alpha 255 opaque. Nothing when no font is found (the spinner alone).
    std::vector<uint32_t> loadingWords(const char *words, uint32_t &width, uint32_t &height)
    {
        width = height = 0;
        std::vector<std::filesystem::path> fonts;
        if (const char *windir = std::getenv("WINDIR"))
            for (const char *name : {"arial.ttf", "segoeui.ttf", "tahoma.ttf"})
                fonts.push_back(std::filesystem::path(windir) / "Fonts" / name);
        for (const char *path : {"/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/usr/share/fonts/TTF/DejaVuSans.ttf",
                                 "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf"})
            fonts.emplace_back(path);
        std::vector<unsigned char> data;
        for (const auto &font : fonts)
        {
            std::ifstream in(font, std::ios::binary);
            if (in)
            {
                data.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
                break;
            }
        }
        stbtt_fontinfo info;
        if (data.empty() || !stbtt_InitFont(&info, data.data(), stbtt_GetFontOffsetForIndex(data.data(), 0)))
            return {};
        constexpr int kPixels = 64;
        const float scale = stbtt_ScaleForMappingEmToPixels(&info, static_cast<float>(kPixels));
        int ascent = 0, descent = 0, gap = 0;
        stbtt_GetFontVMetrics(&info, &ascent, &descent, &gap);
        const int base = static_cast<int>(std::lround(ascent * scale)), rows = base - static_cast<int>(std::lround(descent * scale)) + 2;
        float pen = 2.0f;
        for (const char *c = words; *c; ++c)
        {
            int advance = 0, bearing = 0;
            stbtt_GetCodepointHMetrics(&info, *c, &advance, &bearing);
            pen += advance * scale + (c[1] ? stbtt_GetCodepointKernAdvance(&info, *c, c[1]) * scale : 0.0f);
        }
        const int columns = static_cast<int>(std::ceil(pen)) + 4;
        std::vector<unsigned char> coverage(static_cast<size_t>(columns) * rows, 0);
        pen = 2.0f;
        for (const char *c = words; *c; ++c)
        {
            int advance = 0, bearing = 0, x0 = 0, y0 = 0, x1 = 0, y1 = 0;
            stbtt_GetCodepointHMetrics(&info, *c, &advance, &bearing);
            const float shift = pen - std::floor(pen);
            stbtt_GetCodepointBitmapBoxSubpixel(&info, *c, scale, scale, shift, 0.0f, &x0, &y0, &x1, &y1);
            const int x = static_cast<int>(std::floor(pen)) + x0, y = base + y0;
            if (x >= 0 && y >= 0 && x + (x1 - x0) <= columns && y + (y1 - y0) <= rows)
                stbtt_MakeCodepointBitmapSubpixel(&info, coverage.data() + static_cast<size_t>(y) * columns + x, x1 - x0, y1 - y0, columns, scale,
                                                  scale, shift, 0.0f, *c);
            pen += advance * scale + (c[1] ? stbtt_GetCodepointKernAdvance(&info, *c, c[1]) * scale : 0.0f);
        }
        // Cut to the ink (its box centred on the spinner, as Ludis centres the text's extents), a pixel of margin.
        int left = columns, right = -1, top = rows, bottom = -1;
        for (int y = 0; y < rows; ++y)
            for (int x = 0; x < columns; ++x)
                if (coverage[static_cast<size_t>(y) * columns + x] != 0u)
                    left = std::min(left, x), right = std::max(right, x), top = std::min(top, y), bottom = std::max(bottom, y);
        if (right < left)
            return {};
        left = std::max(0, left - 1), top = std::max(0, top - 1), right = std::min(columns - 1, right + 1), bottom = std::min(rows - 1, bottom + 1);
        width = static_cast<uint32_t>(right - left + 1), height = static_cast<uint32_t>(bottom - top + 1);
        std::vector<uint32_t> rgba(static_cast<size_t>(width) * height);
        for (uint32_t y = 0; y < height; ++y)
            for (uint32_t x = 0; x < width; ++x)
                rgba[static_cast<size_t>(y) * width + x] =
                    (static_cast<uint32_t>(coverage[static_cast<size_t>(top + y) * columns + left + x]) << 24) | 0x00FFFFFFu;
        return rgba;
    }
}

// A crash that skips the crash handler: std::terminate (an uncaught C++ exception) and abort() end the process without
// the unhandled-exception filter, no report, the log cut mid-line (seen at the end of a Tales of Souls ending). Both
// name what happened on stderr, then raise an exception the filter does catch: a report with the stack, in crashes/.
namespace
{
    [[noreturn]] void reportAndRaise()
    {
        std::fflush(stderr);
#if defined(_WIN32)
        RaiseException(0xE0530301u, EXCEPTION_NONCONTINUABLE, 0, nullptr);
#endif


        std::_Exit(3);
    }

    void onTerminate()
    {
        std::string what = "no exception";
        if (const std::exception_ptr current = std::current_exception())
        {
            try
            {
                std::rethrow_exception(current);
            }
            catch (const std::exception &e)
            {
                what = std::string("std::exception: ") + e.what();
            }
            catch (...)
            {
                what = "an exception that is no std::exception";
            }
        }
        std::fprintf(stderr, "\nsc3: std::terminate (%s)\n", what.c_str());
        reportAndRaise();
    }

    void onAbort(int)
    {
        std::fprintf(stderr, "\nsc3: abort()\n");
        reportAndRaise();
    }
}

namespace
{
    // Player 1's buttons written as a pad script while a person plays (SC3_PAD_RECORD): each press from the frame the game
    // first read it down to the frame it read it up.
    class PadRecorder final : public bozo::libs::PadInput
    {
    public:
        explicit PadRecorder(bozo::libs::PadInput *inner) : inner_(inner) {}
        ~PadRecorder() override { close(); }
        bool open()
        {
            const char *path = std::getenv("SC3_PAD_RECORD");
            if (!path || !*path)
                return false;
            file_ = std::fopen(path, "wb");
            if (!file_)
                std::fprintf(stderr, "sc3: cannot write the pad record %s\n", path);
            else
                std::fprintf(stderr, "sc3: player 1's buttons recorded in %s\n", path);
            return file_ != nullptr;
        }
        // Player 1's state is taken once a frame, at the frame's first read, and every read of that frame sees it: the game
        // reads the pad several times a frame, and a press the PC's device brought between two of them was seen by the
        // later ones only, while the script holds it from the frame's first read (the robot's run went one frame
        // apart at the character select, 09/12).
        void read(uint32_t frame, int player, bozo::libs::PadInputState &out) override
        {
            if (!file_)
            {
                inner_->read(frame, player, out);
                return;
            }
            // While recording, the game is given exactly what the script will give it again: player 1's buttons only,
            // the sticks centred (the D-pad pushing the left one to its end) and full pressure, no other player. The
            // device's own sticks (never quite centred) and pressures went into the game's memory with the pad's data:
            // the record and its replay parted from frame 60, before any press (09/12).
            if (player != 0)
            {
                out = bozo::libs::PadInputState{};
                return;
            }
            if (frame == last_ && sampled_)
            {
                out = latched_;
                return;
            }
            bozo::libs::PadInputState device;
            inner_->read(frame, player, device);
            latched_ = scripted(device.buttons);
            sampled_ = true;
            out = latched_;
            last_ = frame;
            const uint16_t now = out.buttons;
            for (int bit = 0; bit < 16; ++bit)
            {
                const uint16_t mask = static_cast<uint16_t>(1u << bit);
                if ((now & mask) && !(held_ & mask))
                    since_[bit] = frame;
                else if (!(now & mask) && (held_ & mask))
                    write(bit, frame);
            }
            held_ = now;
        }
        void rumble(int player, bool small, uint8_t large) override { inner_->rumble(player, small, large); }
        void close()
        {
            if (!file_)
                return;
            for (int bit = 0; bit < 16; ++bit)
                if (held_ & (1u << bit))
                    write(bit, last_ + 1u);
            std::fprintf(file_, "\n");
            std::fclose(file_);
            file_ = nullptr;
        }

    private:
        // What bozo::libs::ScriptInput gives for these buttons (pad.cpp).
        static bozo::libs::PadInputState scripted(uint16_t buttons)
        {
            using namespace bozo::libs;
            PadInputState out;
            out.connected = true;
            out.buttons = buttons;
            if (buttons & kPadLeft)
                out.lx = 0x00;
            if (buttons & kPadRight)
                out.lx = 0xFF;
            if (buttons & kPadUp)
                out.ly = 0x00;
            if (buttons & kPadDown)
                out.ly = 0xFF;
            for (int i = 0; i < 12; ++i)
                out.pressure[static_cast<size_t>(i)] = (buttons & kPadPressureOrder[i]) ? 0xFF : 0x00;
            return out;
        }
        void write(int bit, uint32_t until)
        {
            static const std::pair<uint16_t, const char *> names[] = {
                {bozo::libs::kPadSelect, "SELECT"}, {bozo::libs::kPadL3, "L3"}, {bozo::libs::kPadR3, "R3"},
                {bozo::libs::kPadStart, "START"}, {bozo::libs::kPadUp, "UP"}, {bozo::libs::kPadRight, "RIGHT"},
                {bozo::libs::kPadDown, "DOWN"}, {bozo::libs::kPadLeft, "LEFT"}, {bozo::libs::kPadL2, "L2"},
                {bozo::libs::kPadR2, "R2"}, {bozo::libs::kPadL1, "L1"}, {bozo::libs::kPadR1, "R1"},
                {bozo::libs::kPadTriangle, "TRIANGLE"}, {bozo::libs::kPadCircle, "CIRCLE"}, {bozo::libs::kPadCross, "CROSS"},
                {bozo::libs::kPadSquare, "SQUARE"}};
            const uint16_t mask = static_cast<uint16_t>(1u << bit);
            for (const auto &[m, name] : names)
                if (m == mask)
                {
                    const uint32_t frames = until > since_[bit] ? until - since_[bit] : 1u;
                    std::fprintf(file_, "%s%u:%s/%u", any_ ? "," : "", since_[bit], name, frames);
                    std::fflush(file_);
                    any_ = true;
                }
        }
        bozo::libs::PadInput *inner_;
        std::FILE *file_ = nullptr;
        uint16_t held_ = 0;
        uint32_t since_[16] = {};
        uint32_t last_ = 0;
        bool any_ = false, sampled_ = false;
        bozo::libs::PadInputState latched_{};
    };
}

int main(int argc, char **argv)
{
    bozo::app::Identity identity;
    identity.title = "Soulcalibur III";
    identity.folder = "SoulCaliburIII_Recomp";
    identity.xdgFolder = "soulcalibur3_recomp";
    identity.bootElf = sc3::region::kBootElf;
    identity.dataFolder = "game";
    bozo::app::setIdentity(identity);
    bozo::app::startLogging();
    // The engine's measures lines ([frame], [latency], [audio]) through the port's log thread, out of the game's way.
    bozo::app::debug::sink.store(&sc3::log::text, std::memory_order_release);
    // The Debug tab's measures and detection (debug.ini): their variables set before anything reads them.
    sc3::settings::applyDebug();
    bozo::app::installCrashHandler();
    std::set_terminate(onTerminate);
    std::signal(SIGABRT, onAbort);
#if defined(_WIN32)
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
#endif

    bozo::host::FreeOptions opt;
    opt.profileIo = true;
    opt.framePeriodCycles = sc3::clock::kNtscFieldCycles;
    opt.elf = BOZO_RUN_DEFAULT_ELF;
    sc3::useSymbolMap(opt, argv[0]);
    // PS2X_DETERMINISTIC=1 (the robot, Determinism.bat, later the netplay's checks): nothing the game sees follows the
    // PC's clock. In real time the mode menu's preview films do not wait for their decoder (the game reads which picture
    // is current), the sound's IOP clock follows the host's and a watcher thread hurries the sound work: two runs with
    // the same pad script parted at the mode menu (frame 1140, 09/12). Off them, the game runs on its own clock alone
    // (still paced to the screen); the sound may drift, which a test does not mind.
    const char *deterministic = std::getenv("PS2X_DETERMINISTIC");
    opt.realTime = !(deterministic && *deterministic == '1');
    opt.quiet = true;
    bozo::app::WindowOptions window;
    window.title = "Soulcalibur III (BozoEngine)";
    bozo::app::AudioOptions audio;
    // A slow disc read on the host (50 ms seen when the character select loads a fighter) stalls a frame; the frame after
    // charges that time and the sound of it comes at once. With the engine's 32 ms target and 64 ms limit the queue ran
    // dry during the stall (a crackle), then went past the limit and the sound pushed after it was dropped (the music
    // jumped ahead) while the ratio played it 1 % fast (a higher pitch). A 64 ms target rides out such a stall, and a
    // 250 ms limit keeps the burst: the ratio brings the queue back without anything dropped.
    audio.latencyMs = 64.0;
    audio.maxQueueMs = 250.0;
    // SC3_AUDIO_STATS=1: every 2 s in the log, the sound queue (level, ratio, underruns, dropped frames).
    if (const char *v = std::getenv("SC3_AUDIO_STATS"); v && *v && *v != '0')
        audio.stats = true;
    bool sound = true;
    std::string wavPath;
    int width = 0, height = 0;
    bool fullscreen = false;
    float renderScale = 0.0f;
    for (int k = 1; k < argc; ++k)
    {
        const std::string a = argv[k];
        auto value = [&]() -> std::string { return k + 1 < argc ? argv[++k] : ""; };
        if (a == "--elf")
            opt.elf = value();
        else if (a == "--iso")
            opt.iso = value();
        else if (a == "--card-dir")
            opt.cardDir = value();
        else if (a == "--pad-script")
        {
            std::string v = value();
            int player = 1;
            if (v.size() > 2 && v[1] == '=' && v[0] >= '1' && v[0] <= '4')
            {
                player = v[0] - '0';
                v = v.substr(2);
            }
            (player == 1 ? opt.padScript : opt.playerScripts[static_cast<size_t>(player - 2)]) = v;
        }
        else if (a == "--width")
            width = std::stoi(value());
        else if (a == "--height")
            height = std::stoi(value());
        else if (a == "--fullscreen")
            fullscreen = true;
        else if (a == "--no-vsync")
            window.vsync = false;
        else if (a == "--render-scale")
            renderScale = std::stof(value());
        else if (a == "--capture-dir")
            window.captureDir = value();
        else if (a == "--capture-frames")
        {
            std::stringstream list(value());
            for (std::string item; std::getline(list, item, ',');)
                if (!item.empty())
                    window.captureFrames.push_back(std::stoull(item));
        }
        else if (a == "--quit-after")
            window.quitAfterFrames = std::stoull(value());
        else if (a == "--lockstep")
            window.lockstep = true; // each game frame presented once, in order: --capture-frames named by the picture's own frame
        else if (a == "--hidden")
            window.hidden = true; // tests: the window never shown, the captures read the engine's own picture
        else if (a == "--print")
            opt.printGameOutput = true;
        else if (a == "--no-sound")
            sound = false;
        else if (a == "--audio-latency")
            audio.latencyMs = std::stod(value());
        else if (a == "--wav")
            wavPath = value();
        else if (!sc3::stateOption(a, value, opt))
        {
            std::fprintf(stderr, "usage: sc3 [--iso image] [--elf path] [--card-dir dir] [--width w] [--height h] [--fullscreen] "
                                 "[--no-vsync] [--render-scale s] [--capture-dir dir] [--capture-frames n,n,...] [--quit-after n] [--lockstep] [--hidden] "
                                 "[--pad-script [n=]file]... [--print] [--no-sound] [--audio-latency ms] [--wav file] "
                                 "[--save-state file --save-state-at n] [--load-state file [--load-state-at n]]\n");
            return 2;
        }
    }
    bozo::app::video::loadAtStartup(window.width, window.height);
    {
        bozo::app::video::Settings &v = bozo::app::video::edited();
        if (width > 0 && height > 0)
            v.width = width, v.height = height;
        if (fullscreen)
            v.mode = bozo::app::video::WindowMode::Borderless;
        if (renderScale > 0.0f)
            v.renderScale = renderScale;
    }
    window.videoSettings = true;
    // A texture pack on: the textures' upscaling off (the pack has them all in HD; the upscaling then only made copies of
    // what it lacks, 86 ms each on the game's thread, and the menus stuttered; 09/12). The Video tab greys it out too.
    {
        bozo::app::video::Settings &v = bozo::app::video::edited();
        if (v.textureUpscale.on() && !bozo::app::video::texturePackFolder(v.texturePack).empty())
        {
            v.textureUpscale.factor = 1;
            std::fprintf(stderr, "[sc3] texture upscaling off: a texture pack is on\n");
        }
    }
    sc3::settings::install();
    std::error_code ec;
    if (opt.elf.empty() || !std::filesystem::is_regular_file(opt.elf, ec))
    {
        std::string searched;
        const std::filesystem::path found = bozo::app::findGameData(&searched);
        if (found.empty())
        {
            std::fprintf(stderr, "sc3: no ELF (--elf); looked for the game data at\n%s", searched.c_str());
            return 2;
        }
        opt.elf = found.string();
    }
    if (opt.cardDir.empty() && !bozo::app::userDirectory().empty())
    {
        const std::string_view folder = sc3::region::kCardFolder;
        opt.cardDir = (folder.empty() ? bozo::app::userDirectory() : bozo::app::userDirectory() / folder).string();
    }
    sc3::twoD::setCardFolder(opt.cardDir);
    sc3::loading::setCard(opt.cardDir, sc3::twoD::saveOnCard());
    sc3::buttons::setDetector(padKind);
    {
        uint32_t width = 0, height = 0;
        const std::string code = sc3::options::language();
        std::vector<uint32_t> words = loadingWords(code == "fr"   ? "Chargement"
                                                   : code == "de" ? "Wird geladen"
                                                   : code == "es" ? "Cargando"
                                                   : code == "it" ? "Caricamento"
                                                                  : "Loading",
                                                   width, height);
        sc3::loading::setText(std::move(words), width, height);
        // The quick saves' words, under the spinner at the screen's middle while the card is busy.
        std::vector<uint32_t> wait = loadingWords(code == "fr"   ? "Veuillez patienter"
                                                  : code == "de" ? "Bitte warten"
                                                  : code == "es" ? "Espere, por favor"
                                                  : code == "it" ? "Attendere prego"
                                                                 : "Please wait",
                                                  width, height);
        sc3::loading::setWaitText(std::move(wait), width, height);
    }
    if (opt.iso.empty())
        opt.iso = sc3::findDiscImage(opt.elf);
    if (opt.iso.empty())
    {
        std::fprintf(stderr, "sc3: no disc image (--iso, SC3_ISO, or one .iso beside the ELF)\n");
        return 2;
    }
    bozo::det::setEnabled(false);

    sc3::useDefaultPacks(argv[0]);
    bozo::port::Registry registry;
    if (!sc3::installPort("sc3", registry))
        return 2;

    opt.gameTag = sc3::kGameTag;
    bozo::host::FreeHost host(opt);
    host.onStateMessage = [](bool, const std::string &message)
    {
        std::fprintf(stderr, "[state] %s\n", message.c_str());
        bozo::app::notify(message);
    };
#ifdef SC3_NATIVE_SOUND
    sc3::audio::attach(host.libraries());
#endif
    bozo::ee::Dispatcher d(host);
    sc3::addStateSection(host, &d.runtime());
    d.setFunctions(sc3_function_table, sc3_function_count, sc3_resume_table, sc3_resume_count);
    std::string error;
    if (!host.setUp(d, sc3_external_table, sc3_external_count, &registry, error))
    {
        std::fprintf(stderr, "sc3: %s\n", error.c_str());
        return 2;
    }
    // The processor, in the log (the determinism test on another PC compares runs by processor).
    {
        char brand[49] = {};
#if defined(__x86_64__) || defined(__i386__)
        // The cpuid instruction itself: <cpuid.h> clashes with MinGW's <intrin.h> (both declare __cpuid).
        const auto cpuid = [](unsigned int leaf, unsigned int r[4]) {
            __asm__ __volatile__("cpuid" : "=a"(r[0]), "=b"(r[1]), "=c"(r[2]), "=d"(r[3]) : "a"(leaf), "c"(0u));
        };
        unsigned int r[4] = {};
        cpuid(0x80000000u, r);
        if (r[0] >= 0x80000004u)
            for (unsigned int i = 0; i < 3; ++i)
            {
                cpuid(0x80000002u + i, r);
                std::memcpy(brand + i * 16, r, 16);
            }
#endif
        const char *b = brand;
        while (*b == ' ')
            ++b;
        std::fprintf(stderr, "[sc3] cpu %s\n", *b ? b : "unknown");
    }
    bozo::app::DevicePad pad;
    bool scripted = !opt.padScript.empty();
    for (const std::string &script : opt.playerScripts)
        scripted = scripted || !script.empty();
    // SC3_PAD_RECORD=<file> (Record.bat): player 1's buttons, as the game reads them, written as a pad script
    // ("frame:BUTTON/frames", the --pad-script format) for the robot to play the same run again. The D-pad and the
    // buttons only (not the sticks).
    PadRecorder recorder(&pad);
    if (!scripted)
        host.libraries().pad.input = recorder.open() ? static_cast<bozo::libs::PadInput *>(&recorder) : &pad;
    std::fprintf(stderr, "sc3: %s, %zu overrides, ELF %s, disc %s, user folder %s, memory cards in %s\n", bozo::port::port()->title,
                 registry.functions().size(), opt.elf.c_str(), opt.iso.c_str(), bozo::app::userDirectory().string().c_str(),
                 opt.cardDir.empty() ? "memory" : opt.cardDir.c_str());

    bozo::app::AudioDevice device(audio);
    bozo::audio::WavWriter wav;
    if (!wavPath.empty() && !wav.open(wavPath))
        std::fprintf(stderr, "sc3: cannot write %s\n", wavPath.c_str());
    if (sound)
        device.open();
    if (device.isOpen() || wav.isOpen())
        host.onAudio = [&](uint64_t, const int16_t *samples, size_t count) {
            // Nothing under the start-up loading screen (the memory card's screens' sounds, played fast).
            if (sc3::loading::active())
                return;
            device.push(samples, count);
            wav.write(samples, count);
        };

    // Captures by frame (--capture-frames with --lockstep: the bench, tools/bench): the game held at the end of each
    // capture frame until the window has saved its picture. Without it the game ran on while the window was about to
    // present, and a capture now and then was the picture of a frame or so later (14/12: one run in four or five had a
    // match's screenshot a frame off, the game's memory the same to the byte as the other runs').
    std::mutex captureMutex;
    std::condition_variable captureDone;
    uint64_t capturedFrames = 0;
    if (window.lockstep && !window.captureFrames.empty())
    {
        std::vector<uint64_t> holds = window.captureFrames;
        std::sort(holds.begin(), holds.end());
        window.onCaptured = [&](uint64_t frames) {
            {
                std::lock_guard<std::mutex> lock(captureMutex);
                capturedFrames = std::max(capturedFrames, frames);
            }
            captureDone.notify_all();
        };
        host.onFrame = [&, holds](uint64_t, const R5900Context *) {
            const uint64_t ended = host.framesEnded();
            if (!std::binary_search(holds.begin(), holds.end(), ended))
                return;
            std::unique_lock<std::mutex> lock(captureMutex);
            if (!captureDone.wait_for(lock, std::chrono::seconds(10), [&] { return capturedFrames >= ended; }))
                std::fprintf(stderr, "sc3: the capture of frame %llu did not come within 10 s\n",
                             static_cast<unsigned long long>(ended));
        };
    }

    bozo::app::Game game;
    game.run = [&] {
        const uint64_t frames = host.run();
        device.close();
        wav.close();
        sc3::reportAcknowledged(host.stats());
        sc3::reportEnd("sc3", host, frames);
        sc3::shutdown();
        return host.endReason().rfind("FAULT", 0) == 0 ? 1 : 0;
    };
    game.stop = [&] { host.requestStop(); };
    game.saveState = [&](int slot) { host.requestSave(bozo::app::stateSlotPath(slot)); };
    game.loadState = [&](int slot) { host.requestLoad(bozo::app::stateSlotPath(slot)); };
    game.memoryCards = opt.cardDir; // F2's Memory cards tab: saves from and to a PCSX2 card file (.ps2)
    game.framesEnded = [&] {
        // The game's 16:9 setting stretches the picture to 16:9 (the window reads its shape at each present).
        window.aspect = sc3::twoD::screenWide() ? 16.0f / 9.0f : 4.0f / 3.0f;
        return host.framesEnded();
    };
    return bozo::app::runWindow(window, game, &pad);
}
