// A frame on BozoEngine with no GS: the kick 0x10F098 in C++ (the draws go to the renderer, the state the GS handler
// 0x10E658 leaves behind is written at once), the game's DMA driver answered at its own functions so no chain is ever
// linked or sent, and the frame ends in the main loop's Timer 3 wait.
#include "bozo/app/live_debug.h"
#include "sc3_log.h"
#include "sc3_port.h"
#include "sc3_draw.h"

#include "bozo/app/frame_pacer.h"
#include "bozo/app/app.h"
#include "bozo/audio/trace.h"
#include "bozo/libs/libraries.h"
#include "bozo/app/window.h"
#include "bozo/ee/dispatcher.h"

#include <string_view>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <vector>
#include <algorithm>
#include <deque>
#include <filesystem>
#include <fstream>
#include <string>
#include <memory>
#include <thread>

namespace sc3::draw
{
    bool markKeyDown(); // sc3_dump_key.cpp
}

namespace sc3::audio
{
    void noteFrame(const uint8_t *rdram, uint32_t scene); // bozo/sound/sc3_audio_modules.cpp
}

namespace sc3::frame
{
    namespace
    {
        // Where recomp/sc3_patches.txt points the game's CSR FIELD reads: the kernel's unused pages, below the image.
        constexpr uint32_t kFieldWord = 0x000FFFF0u;
        // And the handler's read of the lines.
        constexpr uint32_t kVblankLinesWord = 0x000FFFF8u;
        // And the camera's zoom in 16:9 (recomp/pal/sc3_patches.txt scales the screen distance by it): 1 none.
        constexpr uint32_t kCameraZoomWord = 0x000FFFE8u;

        bool g_frameOpen = false;
        bozo::app::FramePacer g_pacer;
        uint64_t g_lastFrameEnd = 0;

        template <typename T>
        T get(const uint8_t *rdram, uint32_t address)
        {
            T v;
            std::memcpy(&v, rdram + address, sizeof(T));
            return v;
        }

        template <typename T>
        void put(uint8_t *rdram, uint32_t address, T v) { std::memcpy(rdram + address, &v, sizeof(T)); }

        void answered(uint8_t *, R5900Context *ctx, PS2Runtime *) { ctx->pc = getRegU32(ctx, 31); }

        // The start-up logos cut short by any button (PAL and R-AE: SCES-53312's addresses). Namco's logo (scene 0x2, which
        // also loads the game's data) and the square logos after it (0x1D) are scenes whose task counts its frames at
        // +0x40 and changes scene once the count reaches its end (0x78 for 0x2, once its loads are done; 0xB5 for 0x1D).
        // A press sets the count to its end, in the scene and in the logos after it: the game fades out as it would, to
        // the intro film (the publisher's logo film between them is left out, sc3_movies.cpp).
        struct LogoScene
        {
            uint32_t scene, init, update, end, last;
        };
        // And the two screens between them and the intro film: 0x32 (a wait, its end read from the game's settings) and 0x31
        // (a screen of text, 0xF0 frames).
        constexpr LogoScene kLogoScenes[] = {{0x2u, 0x00198FC8u, 0x00199078u, 0x00199070u, 0x78u},
                                             {0x1Du, 0x0019A258u, 0x0019A2F0u, 0x0019A3D8u, 0xB5u},
                                             {0x32u, 0x0019A8F8u, 0x0019A918u, 0x0019A9C0u, 0x10000u},
                                             {0x31u, 0x00199558u, 0x00199568u, 0x00199560u, 0xF0u}};

        // The scene's task: in the scratchpad or main memory, the one whose functions are the scene's (+0x10..+0x18). Not
        // the game's table of scenes (0x4F3FC8: id, init, update, end by 16 bytes), whose entry has the same three in a
        // row: the count written there instead went into the table.
        uint8_t *findTask(uint8_t *memory, uint32_t base, uint32_t size, const LogoScene &logo)
        {
            constexpr uint32_t kSceneTable = 0x004F3FC8u, kSceneTableEnd = kSceneTable + 0x1000u;
            for (uint32_t at = 0; at + 0x60u <= size; at += 4u)
                if (get<uint32_t>(memory, at + 0x14u) == logo.update && get<uint32_t>(memory, at + 0x10u) == logo.init &&
                    get<uint32_t>(memory, at + 0x18u) == logo.end && !(base + at + 0x60u > kSceneTable && base + at < kSceneTableEnd))
                    return memory + at;
            return nullptr;
        }

        // The Namco logo's loads (scene 0x2, PAL and R-AE: SCES-53312's addresses): its update (0x199078) steps its task's
        // +0x5C through them, 0 to 8; at 8 they are done and the logo can end (at its count's 0x78, or at a press).
        // ~0: not in that scene, or another release (the loading screen then goes by the disc's reads).
        uint32_t namcoStep(uint8_t *rdram, PS2Runtime *runtime)
        {
            if (addr::Scene != 0x004F3808u || get<uint32_t>(rdram, addr::Scene) != 0x2u)
                return ~0u;
            uint32_t task = 0;
            std::memcpy(&task, bozo::port::scratchpad(runtime) + 0x24u, 4u);
            if ((task & 0xF0000000u) == 0x70000000u && (task & 0x3FFFu) + 0x60u <= 0x4000u)
                return get<uint32_t>(bozo::port::scratchpad(runtime), (task & 0x3FFFu) + 0x5Cu);
            if (task != 0u && (task & 0x01FFFFFFu) + 0x60u <= 0x2000000u)
                return get<uint32_t>(rdram, (task & 0x01FFFFFFu) + 0x5Cu);
            return ~0u;
        }

        // A skip's fades: the scene changer's fade (0x4F3808 + 0x54, by its step 0x4F44C4 each frame while 0x4F44C0 is set,
        // -1 / frames out and 1 / frames in: 60 frames from a logo) finished in one frame, so that a press goes on at once.
        void fadeAtOnce(uint8_t *rdram)
        {
            if (get<uint32_t>(rdram, 0x004F44C0u) == 0u)
                return;
            const float step = get<float>(rdram, 0x004F44C4u);
            if (step < 0.0f && step > -1.0f)
                put<float>(rdram, 0x004F44C4u, -1.0f);
            else if (step > 0.0f && step < 1.0f)
                put<float>(rdram, 0x004F44C4u, 1.0f);
        }

        void skipLogos(uint8_t *rdram, PS2Runtime *runtime)
        {
            static bool before = true, skipping = false; // a button already down when the logos come does not count
            const uint32_t scene = get<uint32_t>(rdram, addr::Scene);
            const LogoScene *logo = nullptr;
            for (const LogoScene &l : kLogoScenes)
                if (l.scene == scene)
                    logo = &l;
            if (addr::Scene != 0x004F3808u || logo == nullptr)
            {
                before = true;
                if (scene != 0x1Eu) // the publisher's film between the logos and the screens after
                    skipping = false;
                else if (skipping && addr::Scene == 0x004F3808u)
                    fadeAtOnce(rdram);
                // The screens a skip goes through, under black: from the press to the intro film (no flash of each).
                loading::setCurtain(skipping);
                return;
            }
            bozo::libs::Libraries &libraries = bozo::port::libraries(runtime);
            if (libraries.pad.input == nullptr)
                return;
            bozo::libs::PadInputState state;
            libraries.pad.input->read(libraries.framesEnded, 0, state);
            const bool down = state.buttons != 0u;
            if (down && !before && !skipping)
            {
                skipping = true;
                sc3::log::printf("[sc3:logos] button pressed in scene 0x%x: the logos cut short\n", scene);
                // No line over the game: the start-up loading screen's spinner shows the loads still going (sc3_loading.cpp).
            }
            before = down;
            // The modern start-up: all of them passed by themselves, as at a press, from the Namco logo on (its loads done
            // under black with the spinner, sc3_loading.cpp): the intro film at once, its own Namco logo first (the logo
            // before it, Sofdec and ADX, the publisher's film, the wait and "Produced by NAMCO" said it again).
            if (loading::modernStart() && !skipping)
            {
                skipping = true;
                sc3::log::printf("[sc3:logos] modern start-up: the logos passed from scene 0x%x\n", scene);
            }
            loading::setCurtain(skipping);
            if (!skipping)
                return;
            static uint8_t *task = nullptr;
            static uint32_t taskScene = ~0u;
            if (taskScene != scene || task == nullptr || get<uint32_t>(task, 0x14u) != logo->update)
            {
                task = findTask(bozo::port::scratchpad(runtime), 0x70000000u, 0x4000u, *logo);
                if (task == nullptr)
                    task = findTask(rdram, 0u, 0x2000000u, *logo);
                if (task != nullptr)
                    sc3::log::printf("[sc3:logos] scene 0x%x: its task at %s+0x%x, count %u\n", scene,
                                 task >= rdram && task < rdram + 0x2000000u ? "ram" : "scratchpad",
                                 static_cast<unsigned>(task >= rdram && task < rdram + 0x2000000u ? task - rdram : task - bozo::port::scratchpad(runtime)),
                                 get<uint32_t>(task, 0x40u));
                taskScene = scene;
                if (task == nullptr)
                {
                    sc3::log::printf("[sc3:logos] scene 0x%x: its task not found\n", scene);
                    return;
                }
            }
            if (get<uint32_t>(task, 0x40u) < logo->last)
                put<uint32_t>(task, 0x40u, logo->last);
            fadeAtOnce(rdram);
        }

        // The intermittent fault at 0x117808 (STATUS.md, not reproduced on demand): a file with no entries says who passed it.
        void fileUpload(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t file = getRegU32(ctx, 5);
            if (file >= 0x100000u && file < 0x2000000u && rdram[file + 5u] == 0u && rdram[file + 7u] == 0u)
                sc3::log::printf("[sc3:frame] 0x1177E0 file 0x%x has no entries: index %u, packet 0x%x, ra 0x%x, frame %u, words %08x %08x %08x %08x\n", file,
                             getRegU32(ctx, 6), getRegU32(ctx, 4), getRegU32(ctx, 31), get<uint32_t>(rdram, addr::FrameNumber), get<uint32_t>(rdram, file),
                             get<uint32_t>(rdram, file + 4u), get<uint32_t>(rdram, file + 8u), get<uint32_t>(rdram, file + 12u));
            fn::FileUpload(rdram, ctx, runtime);
        }

        void noteField(uint8_t *rdram, PS2Runtime *runtime)
        {
            put<uint64_t>(rdram, kFieldWord, (bozo::port::vblankCount(runtime) & 1u) << 13);
        }

        void vblankHandler(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            noteField(rdram, runtime);
            put<uint32_t>(rdram, kVblankLinesWord, clock::lines(runtime, ctx));
            put<float>(rdram, kCameraZoomWord, draw::cameraZoom());
            fn::VblankHandler(rdram, ctx, runtime);
        }

        void traceScene(const uint8_t *rdram, PS2Runtime *runtime)
        {
            // SC3_TRACE_SCENE, or the Debug tab's measures (F2, while the game runs).
            static const bool fromEnvironment = std::getenv("SC3_TRACE_SCENE") != nullptr;
            const bool on = bozo::app::debug::on(bozo::app::debug::measures, fromEnvironment);
            static const std::vector<uint32_t> clocks = [] {
                std::vector<uint32_t> list;
                if (const char *text = std::getenv("SC3_TRACE_CLOCKS"))
                    for (const char *p = text; *p;)
                    {
                        char *end = nullptr;
                        list.push_back(static_cast<uint32_t>(std::strtoul(p, &end, 16)) & 0x1FFFFFCu);
                        p = *end ? end + 1 : end;
                    }
                return list;
            }();
            static std::vector<uint32_t> values(clocks.size(), 0u);
            static uint32_t last = 0xFFFFFFFFu;
            if (!on)
                return;
            const uint32_t frame = get<uint32_t>(rdram, addr::FrameNumber);
            if (get<uint32_t>(rdram, addr::Scene) != last)
            {
                last = get<uint32_t>(rdram, addr::Scene);
                // "ended": the engine's frames ended (the count pad scripts, --capture-frames and PS2X_RAM_DUMP are keyed
                // on), which is not the game's own counter (FrameNumber): the comparison bench places its presses and
                // captures by it (12/12: about 25 frames apart on the menus, the captures were off by that much).
                sc3::log::printf("[sc3:scene] frame %u scene 0x%x ended %u\n", frame, last,
                                 static_cast<unsigned>(bozo::port::libraries(runtime).framesEnded));
            }
            for (size_t i = 0; i < clocks.size(); ++i)
            {
                const uint32_t v = get<uint32_t>(rdram, clocks[i]);
                if (v != 0u && (values[i] == 0u || v < values[i]))
                    sc3::log::printf("[sc3:scene] frame %u clock 0x%x starts\n", frame, clocks[i]);
                values[i] = v;
            }
        }

        // SC3_FIGHT_TRACE=1 (test): during a fight (scene 0x8), the frames later than a field and a half and the sound's
        // events (voices keyed on, off and ended, the input started and stopped) noted in memory, F1 a mark; written to the
        // log in one go when the fight scene is left (nothing written while it plays, so as not to slow it).
        // SC3_TIMER=<hex address>[:16] (the round's timer, a 32-bit word or a 16-bit one): the frames counted only while it
        // runs (the players in control: not the round's start, a KO, the pause between rounds); without it, a search for it
        // (the words that went down by one a second, or by about 60 frames a second, through the fight), its candidates
        // written with the trace.
        struct FightTrace
        {
            bool active = false;
            uint64_t frames = 0, slow = 0, fights = 0, skipped = 0;
            double total = 0.0, worst = 0.0;
            std::vector<float> times;
            std::chrono::steady_clock::time_point paceEnd{};
            bool keyBefore = false;
            // The timer: its last value, the frames since it changed, whether the players are in control.
            uint32_t timerLast = 0, sinceChange = 1000;
            bool playing = false;
            // The search: a snapshot each second of 0x100000..0x2000000 (16-bit), each halfword's steps down by one
            // (seconds) and by 50..70 (frames).
            std::vector<uint16_t> snapshot;
            std::vector<uint8_t> bySecond, byFrames;
            uint64_t searchFrame = 0;
        };
        FightTrace g_fight;
        constexpr uint32_t kSearchFrom = 0x100000u, kSearchTo = 0x2000000u;

        void searchTimer(const uint8_t *rdram, FightTrace &f)
        {
            const size_t n = (kSearchTo - kSearchFrom) / 2u;
            const uint16_t *now = reinterpret_cast<const uint16_t *>(rdram + kSearchFrom);
            if (f.snapshot.empty())
            {
                f.snapshot.assign(now, now + n);
                f.bySecond.assign(n, 0u);
                f.byFrames.assign(n, 0u);
                return;
            }
            for (size_t i = 0; i < n; ++i)
            {
                const uint16_t before = f.snapshot[i], v = now[i];
                if (before == v)
                    continue;
                if (before == v + 1u && v < 100u && f.bySecond[i] < 255u)
                    ++f.bySecond[i];
                else if (before > v && before - v >= 50u && before - v <= 70u && v < 6000u && f.byFrames[i] < 255u)
                    ++f.byFrames[i];
                f.snapshot[i] = v;
            }
        }

        void searchReport(const uint8_t *rdram, const FightTrace &f)
        {
            if (f.snapshot.empty())
                return;
            for (int kind = 0; kind < 2; ++kind)
            {
                const std::vector<uint8_t> &counts = kind == 0 ? f.bySecond : f.byFrames;
                std::vector<size_t> best;
                for (size_t i = 0; i < counts.size(); ++i)
                    if (counts[i] >= 10u)
                        best.push_back(i);
                std::sort(best.begin(), best.end(), [&](size_t x, size_t y) { return counts[x] > counts[y]; });
                if (best.size() > 20u)
                    best.resize(20u);
                for (size_t i : best)
                {
                    const uint32_t address = kSearchFrom + static_cast<uint32_t>(i) * 2u;
                    sc3::log::printf("[sc3:fight] timer candidate (%s) %#x:16 steps %u value now %u\n", kind == 0 ? "seconds" : "frames",
                                 address, counts[i], get<uint16_t>(rdram, address));
                }
            }
        }

        void fightFrame(const uint8_t *rdram, std::chrono::steady_clock::time_point workEnd, double field)
        {
            // SC3_FIGHT_TRACE=1, or the Debug tab's measures (F2, while the game runs).
            static const bool fromEnvironment = [] {
                const char *v = std::getenv("SC3_FIGHT_TRACE");
                return v && *v == '1';
            }();
            const bool on = bozo::app::debug::on(bozo::app::debug::measures, fromEnvironment);
            static uint32_t timerAddress = 0;
            static bool timer16 = false;
            // SC3_TIMER=<address>[:16], or the European disc's (0x4F2F54, 16 bits: found by the search below, 05/12); the
            // search for it (a 31 MB scan once a second) only with SC3_TIMER=search: run in each fight's trace without a
            // timer, it made a frame of 10 to 36 ms every second (the bench of 09/12, `end` in the slow frames).
            static bool searching = false;
            static const bool timerKnown = [] {
                const char *v = std::getenv("SC3_TIMER");
                if (v && std::strcmp(v, "search") == 0)
                {
                    searching = true;
                    return false;
                }
                if (!v || !*v)
                {
                    if (std::string_view(region::kBootElf) != "SCES_533.12")
                        return false;
                    timerAddress = 0x4F2F54u, timer16 = true;
                    return true;
                }
                char *end = nullptr;
                timerAddress = static_cast<uint32_t>(std::strtoul(v, &end, 16)) & 0x1FFFFFEu;
                timer16 = end && std::strcmp(end, ":16") == 0;
                return timerAddress != 0u;
            }();
            if (!on)
            {
                // Turned off during a fight (the Debug tab): its trace stopped, nothing kept.
                if (g_fight.active)
                {
                    bozo::audio::trace::stop();
                    g_fight.active = false;
                }
                return;
            }
            FightTrace &f = g_fight;
            const bool fight = get<uint32_t>(rdram, addr::Scene) == 0x8u;
            if (fight && !f.active)
            {
                const uint64_t fights = f.fights;
                f = FightTrace{};
                f.active = true;
                f.fights = fights;
                bozo::audio::trace::start();
            }
            else if (fight)
            {
                bool counted = true;
                if (timerKnown)
                {
                    const uint32_t v = timer16 ? get<uint16_t>(rdram, timerAddress) : get<uint32_t>(rdram, timerAddress);
                    f.sinceChange = v != f.timerLast ? 0u : f.sinceChange + 1u;
                    f.timerLast = v;
                    // Running: changed within the last second and a half (it changes once a second, or every frame).
                    const bool playing = f.sinceChange <= 90u;
                    if (playing != f.playing)
                        bozo::audio::trace::note(playing ? "== play (timer %u) ==" : "== stop (timer %u) ==", v);
                    f.playing = playing;
                    counted = playing;
                }
                else if (searching && ++f.searchFrame % 60u == 0u)
                    searchTimer(rdram, f);
                if (counted && f.paceEnd != std::chrono::steady_clock::time_point{})
                {
                    const double ms = std::chrono::duration<double, std::milli>(workEnd - f.paceEnd).count();
                    ++f.frames;
                    f.total += ms;
                    f.worst = std::max(f.worst, ms);
                    f.times.push_back(static_cast<float>(ms));
                    if (ms > field * 1500.0)
                    {
                        ++f.slow;
                        bozo::audio::trace::note("late frame %.1f ms (a field is %.1f)", ms, field * 1000.0);
                    }
                }
                else
                    ++f.skipped;
                const bool key = draw::markKeyDown();
                if (key && !f.keyBefore)
                {
                    // Written at once (in one go, a moment): kept if the game stops before the fight is over.
                    bozo::audio::trace::note("---- F1 ----");
                    // Where the text the Perfect's sound came out as lies in the game's memory now, with what is around it.
                    for (uint32_t at = 0; at + 16u < 0x02000000u && at < 0x02000000u; ++at)
                        if (rdram[at] == 'w' && std::memcmp(rdram + at, "waouh, waouh!", 13) == 0)
                        {
                            char around[97];
                            for (uint32_t i = 0; i < 96u; ++i)
                            {
                                const uint8_t c = at >= 48u ? rdram[at - 48u + i] : 0u;
                                around[i] = c >= 32u && c < 127u ? static_cast<char>(c) : '.';
                            }
                            around[96] = 0;
                            bozo::audio::trace::note("text at %#x: %s", at, around);
                        }
                    searchReport(rdram, f);
                    {
                        // Queued for the log's own thread (sc3_log.h): a long fight's trace (MBs) held the frame that wrote it.
                        const std::string trace = bozo::audio::trace::take("[sc3:fight]");
                        sc3::log::text(trace.data(), trace.size());
                    }
                }
                f.keyBefore = key;
            }
            else if (!fight && f.active)
            {
                bozo::audio::trace::stop();
                std::vector<float> sorted = f.times;
                std::sort(sorted.begin(), sorted.end());
                const auto at = [&](double p) { return sorted.empty() ? 0.0 : sorted[static_cast<size_t>(p * (sorted.size() - 1))]; };
                sc3::log::printf("[sc3:fight] fight %llu: %llu frames counted (%s), %llu not; time per frame mean %.2f ms, median %.2f, 99%% %.2f, worst %.2f; %llu over a field and a half (a field is %.1f ms)\n",
                             static_cast<unsigned long long>(++g_fight.fights), static_cast<unsigned long long>(f.frames),
                             timerKnown ? "the timer running" : "all: no SC3_TIMER", static_cast<unsigned long long>(f.skipped),
                             f.frames ? f.total / f.frames : 0.0, at(0.5), at(0.99), f.worst, static_cast<unsigned long long>(f.slow), field * 1000.0);
                searchReport(rdram, f);
                {
                        // Queued for the log's own thread (sc3_log.h): a long fight's trace (MBs) held the frame that wrote it.
                        const std::string trace = bozo::audio::trace::take("[sc3:fight]");
                        sc3::log::text(trace.data(), trace.size());
                    }
                f.active = false;
                f.snapshot.clear(), f.bySecond.clear(), f.byFrames.clear();
            }
        }

        // The screen position setting (Options, display settings, PAL and R-AE: SCES-53312's addresses): a CRT's, the PC's
        // picture is never cut at its edges. Its values held at 0: the page's own (floats at 0x50D730, X and Y in half
        // lines, shown halved: 0x36F048; the next two pairs are the interfaces' (top, bottom), left alone) and the display's (0x46E8C8, twice).
        // Its line of help in the game's own words saying so, in place of "Set the screen position." (the display
        // settings' texts, block 3 of the table at 0x4B7DC0, its lines 62 and 179; written in their own room, a shorter
        // line when the language's would not fit).
        void screenPosition(uint8_t *rdram)
        {
            if (addr::Scene != 0x004F3808u)
                return;
            for (const uint32_t at : {0x0050D730u, 0x0050D734u})
                if (get<uint32_t>(rdram, at) != 0u)
                    put<uint32_t>(rdram, at, 0u);
            for (const uint32_t at : {0x0046E8C8u, 0x0046E8CCu, 0x0046E9D8u, 0x0046E9DCu})
                if (get<int32_t>(rdram, at) != 0)
                    put<int32_t>(rdram, at, 0);
            const uint32_t block = get<uint32_t>(rdram, 0x004B7DCCu);
            if (block < 0x00100000u || block + 0x2000u > 0x02000000u || get<uint32_t>(rdram, block + 4u) != 252u)
                return;
            const std::string code = options::language();
            // Latin-1, as the game's texts.
            const char *full = code == "fr"   ? "D\xe9sactiv\xe9 sur PC (TV \xe0 tube)."
                               : code == "de" ? "Am PC deaktiviert (R\xf6hren-TV)."
                               : code == "es" ? "Desactivado en PC (TV CRT)."
                               : code == "it" ? "Disattivato su PC (TV CRT)."
                                              : "Disabled on PC (CRT TVs).";
            const char *brief = code == "fr" ? "Inactif sur PC." : code == "de" ? "Am PC aus." : code == "es" ? "Inactivo en PC."
                                : code == "it" ? "Inattivo su PC." : "Off on PC.";
            const uint32_t strings = block + 8u + 252u * 4u;
            for (const uint32_t index : {62u, 179u})
            {
                const uint32_t line = strings + get<uint32_t>(rdram, block + 8u + index * 4u);
                const uint32_t next = strings + get<uint32_t>(rdram, block + 8u + (index + 1u) * 4u);
                if (line >= next || next - line > 128u || next + 4u > 0x02000000u)
                    continue;
                const size_t room = next - line - 1u; // its letters, its 0 after
                const char *text = std::strlen(full) <= room ? full : std::strlen(brief) <= room ? brief : nullptr;
                if (text != nullptr && std::memcmp(rdram + line, text, std::strlen(text) + 1u) != 0)
                    std::memcpy(rdram + line, text, std::strlen(text) + 1u);
            }
        }

        // The screen position page (PAL: written at its opening, 0x36E6EC, and again as it changes, 0x36F0B4; its three
        // kinds by their title: 0x3000017 the screen position's, the interfaces' others) asks the texts (0x18CD48, an id:
        // the block in its top byte, the line + 1 in its low ones) for its lines one after the other; its last, START:
        // DEFAULT (0x300001B), is given the help line instead (line 62, saying the setting is off on a PC: screenPosition).
        constexpr uint32_t kTextById = 0x0018CD48u;
        constexpr uint32_t kPageTitleReturn[] = {0x0036E6F4u, 0x0036F0BCu}, kPageStartReturn[] = {0x0036E75Cu, 0x0036F120u};
        uint32_t g_pageTitle = 0;

        // Quick saves: a memory card message that only tells (the texts' block 0) held as briefly as the game allows. Its
        // state machine (PAL: 0x209C20, its object in s1) sets the object's timer (+0x64) as it puts a message up: 60
        // frames for checking, loading, saving, formatting (the table at 0x50AF08), 120 for their ends (0x20A89C,
        // 0x20AB24); the card itself answers at once. Its timer cut to a frame when the message's text is asked for from
        // there (the text wrapper 0x204B68 called from inside the state machine: its return address on the stack).
        void cardWait(uint8_t *rdram, R5900Context *ctx, uint32_t id)
        {
            constexpr uint32_t kTelling[] = {0x11u, 0x12u, 0x13u, 0x14u, 0x15u, 0x1Au, 0x1Bu, 0x1Cu, 0x1Du, 0x45u, 0x46u};
            if (!options::quickSaves() || std::find(std::begin(kTelling), std::end(kTelling), id) == std::end(kTelling))
                return;
            const uint32_t sp = getRegU32(ctx, 29) & 0x01FFFFFFu;
            if (sp + 4u > 0x02000000u)
                return;
            const uint32_t caller = get<uint32_t>(rdram, sp);
            if (caller < 0x00209C20u || caller >= 0x0020AD00u)
                return;
            const uint32_t object = getRegU32(ctx, 17);
            if (object < 0x00100000u || object + 0x68u > 0x02000000u)
                return;
            const int32_t timer = get<int32_t>(rdram, object + 0x64u);
            if (timer > 1 && timer <= 120)
                put<int32_t>(rdram, object + 0x64u, 1);
        }
        void textById(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t returnTo = getRegU32(ctx, 31), id = getRegU32(ctx, 4);
            if ((id >> 16) == 0u)
            {
                draw::cardMessage(id, returnTo);
                cardWait(rdram, ctx, id);
            }
            if (returnTo == kPageTitleReturn[0] || returnTo == kPageTitleReturn[1])
                g_pageTitle = id;
            else if ((returnTo == kPageStartReturn[0] || returnTo == kPageStartReturn[1]) && g_pageTitle == 0x03000017u && id == 0x0300001Bu)
                setRegU32(ctx, 4, 0x0300003Fu);
            if (const RecompiledFunction original = runtime->functions.generated(kTextById))
                original(rdram, ctx, runtime);
        }

        // START pressed by player 1 or 2 (from up to down): told to the 2D (the band under APPUYEZ ... START, cut at once).
        void startPresses(PS2Runtime *runtime)
        {
            bozo::libs::Libraries &libraries = bozo::port::libraries(runtime);
            if (libraries.pad.input == nullptr)
                return;
            static bool before[2] = {};
            for (int player = 0; player < 2; ++player)
            {
                bozo::libs::PadInputState state;
                libraries.pad.input->read(libraries.framesEnded, player, state);
                const bool down = (state.buttons & bozo::libs::kPadStart) != 0u;
                if (down && !before[player])
                    draw::startPressed();
                before[player] = down;
            }
        }

        // Quick saves: the memory card's sounds as it checks, loads, saves or formats (the menus' sounds, 0x2AF128, its id in a0):
        // its access sound (0xE, from its state machine, 0x209C20 to 0x20AD00) and its closing click, not played (the
        // message hidden, a click over nothing).
        constexpr uint32_t kMenuSound = 0x002AF128u;
        void menuSound(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t returnTo = getRegU32(ctx, 31);
            // And its closing click (0xF) as a telling message ends (asked from these, after the card's 0x275800; not the
            // 0xF a question's answer plays, from 0x207EF0 and the like).
            constexpr uint32_t kCardClose[] = {0x00208190u, 0x00208650u, 0x002087E4u, 0x00208C90u, 0x002094B8u, 0x00209678u, 0x0020983Cu};
            const uint32_t sound = getRegU32(ctx, 4);
            const bool access = sound == 0xEu && returnTo >= 0x00209C20u && returnTo < 0x0020AD00u;
            const bool close = sound == 0xFu && std::find(std::begin(kCardClose), std::end(kCardClose), returnTo) != std::end(kCardClose);
            if (options::quickSaves() && (access || close))
            {
                setReturnS32(ctx, -1);
                ctx->pc = returnTo;
                return;
            }
            if (const RecompiledFunction original = runtime->functions.generated(kMenuSound))
                original(rdram, ctx, runtime);
        }

        // R-AE (an alpha) only: Astaroth's 8th costume brings down the game at the character select (seen twice: 0x1B4460
        // writing at 0xFFFD3EC4). 0x1B4460 (a0: a fighter, a1: a motion slot, read signed from the fighter, a2: the motion,
        // its bank in the top 4 bits) sets the slot at a0 + a1 * 0xB0 + 0x1740 from the bank's table at a0 + bank * 4 +
        // 0x403C: with that costume a1 or a0 is out of the fighter, the slot out of the memory. Such a call left out (the
        // slot set nowhere: on the PS2 the write goes to no memory either), written once; the PAL's own code untouched.
        constexpr uint32_t kSetMotion = 0x001B4460u;
        void setMotion(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t fighter = getRegU32(ctx, 4), motion = getRegU32(ctx, 6);
            const int32_t slot = static_cast<int32_t>(getRegU32(ctx, 5));
            const uint32_t at = fighter + static_cast<uint32_t>(slot) * 0xB0u + 0x1740u;
            // What the calls from 0x1DD3C8 (the one that breaks) ask, each (fighter, slot, motion) once, the first 120: with a
            // costume that works, the slot its mouth's motion goes to (for the 8th costume's, to put it there).
            if (getRegU32(ctx, 31) == 0x001DD3C8u)
            {
                static std::vector<uint64_t> seen;
                const uint64_t key = (static_cast<uint64_t>(fighter) << 32) ^ (static_cast<uint64_t>(static_cast<uint16_t>(slot)) << 16) ^ (motion & 0xFFFFu);
                if (seen.size() < 120u && std::find(seen.begin(), seen.end(), key) == seen.end())
                {
                    seen.push_back(key);
                    sc3::log::printf("[sc3:rae] motion asked from 0x1DD3C8: fighter %#x slot %d motion %#x (frame %u)\n", fighter, slot,
                                 motion, get<uint32_t>(rdram, addr::FrameNumber));
                }
            }
            const uint32_t table = fighter + ((motion & 0xF000u) >> 10) + 0x403Cu;
            constexpr uint32_t kRam = 0x02000000u;
            if ((at & 0x1FFFFFFFu) >= kRam || (table & 0x1FFFFFFFu) >= kRam || slot < 0)
            {
                static int told = 0;
                if (told < 8)
                {
                    ++told;
                    sc3::log::printf("[sc3:rae] 0x1B4460 left out (would write at %#x): fighter %#x slot %d motion %#x, from %#x\n", at,
                                 fighter, slot, motion, getRegU32(ctx, 31));
                }
                ctx->pc = getRegU32(ctx, 31);
                return;
            }
            if (const RecompiledFunction original = runtime->functions.generated(kSetMotion))
                original(rdram, ctx, runtime);
        }

        // R-AE: a blow on the Chronicle's map (0x2D0098, a0: the unit, a1: the health it loses; the game's own, through
        // 0x2D0040 (health plus a1, at least 0) and 0x2CFFF8 (its setter): the unit's +0x48 not 0, one of the player's,
        // its health by its character at +0x36 (0x2C1D00); else the enemy's, at +0x38 (0x2C6FF8), 09/12). With the cheats,
        // the player's lose nothing; the enemy's lose a million: one blow ends any of them, whatever its health.
        constexpr uint32_t kMapDamage = 0x002D0098u;
        void mapDamage(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t unit = getRegU32(ctx, 4);
            const int32_t lost = static_cast<int32_t>(getRegU32(ctx, 5));
            if (get<uint32_t>(rdram, addr::Scene) == 0x2Cu && lost > 0 && (unit & 0x1FFFFFFFu) < 0x02000000u)
            {
                const bool mine = get<uint32_t>(rdram, unit + 0x48u) != 0u;
                if (mine && options::cheatOwnUnits())
                    setRegU32(ctx, 5, 0u);
                else if (!mine && options::cheatEnemyUnits())
                    setRegU32(ctx, 5, 1000000u);
            }
            if (const RecompiledFunction original = runtime->functions.generated(kMapDamage))
                original(rdram, ctx, runtime);
        }

        // Cheats (the Cheats tab of F2, all off at each start), for going through the game fast while the detectors look.
        // Each fighter's health: three floats, at h, h+4 and h+0xC (h+0xC: the gauge's, going down after). In R-AE (seen in
        // a Chronicles fight): the left's at 0x4BB724 (the PAL code's 0x4BB6A4 moved), the right's at 0x4D8EA4. The left's kept
        // at its most (it can't lose), the right's at 1.0 (one blow fells him).
        // The Chronicle's map (scene 0x2C) with the cheats (Cheats.bat): the game's memory written every 2 seconds
        // (chronique_ram/<launch>/ram_<frame>.bin, 32 MB each, the first 180: 6 minutes), to find where it keeps its fortresses' durability and
        // its units' health (the cheats to come: fortresses at 0, enemies falling at a touch). Written in the background.
        [[maybe_unused]] void chronicleMemory(const uint8_t *rdram) // (off: replaced by chronicleUnits, 09/12)
        {
            constexpr uint32_t kChronicleMap = 0x2Cu, kEvery = 120u, kMost = 180u, kSize = 0x2000000u; // 6 minutes (45 stopped at 90 s, 09/12)
            static uint32_t written = 0u, last = 0u;
            if (written >= kMost || get<uint32_t>(rdram, addr::Scene) != kChronicleMap)
                return;
            const uint32_t frame = get<uint32_t>(rdram, addr::FrameNumber);
            if (last != 0u && frame - last < kEvery)
                return;
            last = frame;
            ++written;
            auto copy = std::make_shared<std::vector<uint8_t>>(rdram, rdram + kSize);
            static const long long launch = static_cast<long long>(std::time(nullptr));
            sc3::log::printf("[sc3:ram] chronicle map, frame %u: chronique_ram/%lld/ram_%u.bin (%u of %u)\n", frame, launch, frame, written, kMost);
            std::thread([copy, frame]
                        {
                            std::error_code error;
                            char name[96];
                            std::snprintf(name, sizeof(name), "chronique_ram/%lld", launch);
                            std::filesystem::create_directories(name, error);
                            std::snprintf(name, sizeof(name), "chronique_ram/%lld/ram_%u.bin", launch, frame);
                            if (std::FILE *out = std::fopen(name, "wb"))
                            {
                                std::fwrite(copy->data(), 1, copy->size(), out);
                                std::fclose(out);
                            }
                        })
                .detach();
        }

        // The Chronicle's fortresses (found in its map's memory, 09/12): a table from 0x539394, 0x4C a fortress: +0 its id (a
        // pointer, 0x1Axxxxx), +4 its size (1 to 4), +8 its durability, +0xC its most (250, 300, 350, 400), +0x28 its side
        // (1 the player's, 6 the enemy's; 0 none). An enemy one's durability kept at 1: it falls at the first blow.
        void cheatForts(uint8_t *rdram)
        {
            constexpr uint32_t kChronicleMap = 0x2Cu, kFirst = 0x539394u, kStride = 0x4Cu, kMost = 64u;
            // The player's side: its number changes from one chronicle to another (1 then 7: the player's colour, 09/12):
            // taken at each map's start as the side holding the fewest fortresses (the player starts with a few, the
            // enemy holds the rest), kept through the map's fights and events; taken again at the next map.
            static uint32_t playerSide = 0u;
            const uint32_t scene = get<uint32_t>(rdram, addr::Scene);
            // Taken again only at a new map (0x29: the chronicle's screens between its maps) or out of the mode (the title,
            // the mode menu): a scene in the middle of a map (0x11, an event: 09/12) kept it (counted again then, the
            // player held the most fortresses: the sides swapped).
            if (scene == 0x29u || scene == 0x6u || scene == 0x7u)
                playerSide = 0u;
            if (!(options::cheatForts() || options::cheatOwnForts()) || scene != kChronicleMap)
                return;
            auto valid = [&](uint32_t at)
            {
                const uint32_t id = get<uint32_t>(rdram, at), size = get<uint32_t>(rdram, at + 4u);
                const int32_t now = get<int32_t>(rdram, at + 8u), most = get<int32_t>(rdram, at + 0xCu);
                return id >= 0x1000000u && id < 0x2000000u && size != 0u && size <= 8u && most > 0 && most <= 5000 && now <= most;
            };
            if (playerSide == 0u)
            {
                uint32_t count[16] = {};
                for (uint32_t i = 0; i < kMost && valid(kFirst + i * kStride); ++i)
                {
                    const uint32_t side = get<uint32_t>(rdram, kFirst + i * kStride + 0x28u);
                    if (side != 0u && side < 16u)
                        ++count[side];
                }
                uint32_t sides = 0u;
                for (uint32_t side = 1; side < 16u; ++side)
                    if (count[side] != 0u)
                    {
                        ++sides;
                        if (playerSide == 0u || count[side] < count[playerSide])
                            playerSide = side;
                    }
                if (sides < 2u)
                {
                    playerSide = 0u; // one side only: not known yet
                    return;
                }
                sc3::log::printf("[sc3:cheat] chronicle: the player's side %u (%u fortresses)\n", playerSide, count[playerSide]);
            }
            static bool told = false;
            for (uint32_t i = 0; i < kMost; ++i)
            {
                const uint32_t at = kFirst + i * kStride;
                const uint32_t id = get<uint32_t>(rdram, at), size = get<uint32_t>(rdram, at + 4u);
                const int32_t now = get<int32_t>(rdram, at + 8u), most = get<int32_t>(rdram, at + 0xCu);
                const uint32_t side = get<uint32_t>(rdram, at + 0x28u);
                if (id < 0x1000000u || id >= 0x2000000u || size == 0u || size > 8u || most <= 0 || most > 5000 || now > most)
                    break; // the table's end
                // The player's own: kept at its most (it can't be taken).
                if (side == playerSide && options::cheatOwnForts() && now < most)
                {
                    put<int32_t>(rdram, at + 8u, most);
                }
                if (options::cheatForts() && side != playerSide && side != 0u && now > 1)
                {
                    put<int32_t>(rdram, at + 8u, 1);
                    if (!told)
                    {
                        told = true;
                        sc3::log::printf("[sc3:cheat] chronicle: enemy fortresses at 1 (the first: %#x, side %u, %d of %d)\n", at, side, now, most);
                    }
                }
            }
        }

        // The Chronicle's units on the map (found in its code and memory, 09/12): the Chronicle's data at *(0x537E80); its
        // player's units, 42 of 0x18 from +0x131B0 (the game's own accessors at 0x2C1D00 and 0x2C1D38): +0 its health (a
        // float), +0xC its character in its low half, +0x10 its slot (255: none); the enemy's units' health, floats 8 apart
        // from +0x135A0, by their character (the game's own accessors at 0x2C6FF8 and 0x2C7028; +0x13868, taken from one map
        // before, was a single map's place). The player's kept at their most (seen on this map), the enemy's at 1: they
        // fall at the first blow.
        void cheatUnits(uint8_t *rdram)
        {
            constexpr uint32_t kChronicleMap = 0x2Cu, kData = 0x537E80u, kOwn = 0x131B0u, kOwnStride = 0x18u, kOwnCount = 42u;
            constexpr uint32_t kEnemy = 0x135A0u, kEnemyStride = 8u, kEnemyCount = 384u; // (its list's end: other data from 384)
            static float most[kOwnCount] = {};
            static uint32_t lastScene = 0u;
            const uint32_t scene = get<uint32_t>(rdram, addr::Scene);
            if (scene != lastScene)
            {
                lastScene = scene;
                for (float &m : most)
                    m = 0.0f;
            }
            if (scene != kChronicleMap || !(options::cheatOwnUnits() || options::cheatEnemyUnits()))
                return;
            const uint32_t data = get<uint32_t>(rdram, kData);
            if (data < 0x100000u || data >= 0x1F00000u)
                return;
            // Any health from 1 to 3000 (a whole one or not: an enemy healing in a fortress gains it by fractions; held to whole
            // values, one put at 1 then healing was left alone and came back to full, 09/12).
            auto plausible = [](float h) { return h >= 1.0f && h <= 3000.0f; };
            static bool toldOwn = false, toldEnemy = false;
            if (options::cheatOwnUnits())
                for (uint32_t i = 0; i < kOwnCount; ++i)
                {
                    const uint32_t at = data + kOwn + i * kOwnStride;
                    if (get<uint32_t>(rdram, at + 0x10u) == 0xFFu)
                        continue;
                    const float now = get<float>(rdram, at);
                    if (!plausible(now))
                        continue;
                    if (now > most[i])
                        most[i] = now;
                    else if (now < most[i])
                    {
                        put<float>(rdram, at, most[i]);
                        if (!toldOwn)
                        {
                            toldOwn = true;
                            sc3::log::printf("[sc3:cheat] chronicle: my unit %u kept at %.0f (it was at %.0f)\n", i, most[i], now);
                        }
                    }
                }
            if (options::cheatEnemyUnits())
                for (uint32_t i = 0; i < kEnemyCount; ++i)
                {
                    // Never one of the player's own characters (their numbers in the player's list).
                    bool own = false;
                    for (uint32_t j = 0; j < kOwnCount && !own; ++j)
                    {
                        const uint32_t mine = data + kOwn + j * kOwnStride;
                        own = get<uint32_t>(rdram, mine + 0x10u) != 0xFFu && (get<uint32_t>(rdram, mine + 0xCu) & 0xFFFFu) == i;
                    }
                    if (own)
                        continue;
                    const uint32_t at = data + kEnemy + i * kEnemyStride;
                    const float now = get<float>(rdram, at);
                    // Kept at a hundredth (a blow on the map takes off a fraction at a time: at 1, several blows were needed;
                    // the first one now ends it, as a blow ten thousand times as hard would).
                    constexpr float kLeft = 0.01f;
                    if (!(now > kLeft * 1.5f && now <= 3000.0f))
                        continue;
                    put<float>(rdram, at, kLeft);
                    if (!toldEnemy)
                    {
                        toldEnemy = true;
                        sc3::log::printf("[sc3:cheat] chronicle: enemy unit %u at 0.01 (it was at %.0f)\n", i, now);
                    }
                }
        }

        // A fight with the cheats (Cheats.bat): the fighters' memory (0x4B0000..0x4F0000) written every 6 frames
        // (fight_ram/<launch>/f_<frame>.bin, 256 KB each, the first 3000): to find the ring out (who fell) and what a blow
        // sent back does, frame by frame ([sc3:cheat] hit lines give the frames).
        [[maybe_unused]] void fightMemory(const uint8_t *rdram) // (off: one fight recorded, 09/12)
        {
            constexpr uint32_t kFight = 0x8u, kFrom = 0x4B0000u, kSize = 0x40000u, kMost = 3000u;
            static uint32_t written = 0u, last = 0u;
            if (written >= kMost || get<uint32_t>(rdram, addr::Scene) != kFight)
                return;
            const uint32_t frame = get<uint32_t>(rdram, addr::FrameNumber);
            if (last != 0u && frame - last < 6u)
                return;
            last = frame;
            ++written;
            static const long long launch = static_cast<long long>(std::time(nullptr));
            if (written == 1u)
                sc3::log::printf("[sc3:ram] fight memory: fight_ram/%lld/f_<frame>.bin every 6 frames (frame %u)\n", launch, frame);
            auto copy = std::make_shared<std::vector<uint8_t>>(rdram + kFrom, rdram + kFrom + kSize);
            std::thread([copy, frame]
                        {
                            std::error_code error;
                            char name[96];
                            std::snprintf(name, sizeof(name), "fight_ram/%lld", launch);
                            std::filesystem::create_directories(name, error);
                            std::snprintf(name, sizeof(name), "fight_ram/%lld/f_%u.bin", launch, frame);
                            if (std::FILE *out = std::fopen(name, "wb"))
                            {
                                std::fwrite(copy->data(), 1, copy->size(), out);
                                std::fclose(out);
                            }
                        })
                .detach();
        }

        // The Chronicle's map with the cheats (Cheats.bat): its units' and fortresses' table (0x5380D0..0x539800) every 6
        // frames, appended to chronique_ram/<launch>/units.bin (the frame's number, then the 0x1730 bytes; 30 minutes of
        // map at most): to find each unit's side and its walking speed (a cheat for the player's units alone).
        [[maybe_unused]] void chronicleUnits(const uint8_t *rdram) // (off: the units' speed left aside, 09/12)
        {
            constexpr uint32_t kChronicleMap = 0x2Cu, kFrom = 0x5380D0u, kTo = 0x539800u, kMost = 18000u;
            static uint32_t written = 0u, last = 0u;
            static std::FILE *out = nullptr;
            if (written >= kMost || get<uint32_t>(rdram, addr::Scene) != kChronicleMap)
                return;
            const uint32_t frame = get<uint32_t>(rdram, addr::FrameNumber);
            if (last != 0u && frame - last < 6u)
                return;
            last = frame;
            if (!out)
            {
                const long long launch = static_cast<long long>(std::time(nullptr));
                char name[96];
                std::snprintf(name, sizeof(name), "chronique_ram/%lld", launch);
                std::error_code error;
                std::filesystem::create_directories(name, error);
                std::snprintf(name, sizeof(name), "chronique_ram/%lld/units.bin", launch);
                out = std::fopen(name, "wb");
                sc3::log::printf("[sc3:ram] chronicle units: %s (every 6 frames)\n", name);
                if (!out)
                {
                    written = kMost;
                    return;
                }
            }
            ++written;
            std::fwrite(&frame, 4, 1, out);
            std::fwrite(rdram + kFrom, 1, kTo - kFrom, out);
            std::fflush(out);
        }

        void cheats(uint8_t *rdram, PS2Runtime *runtime)
        {
            cheatForts(rdram);
            cheatUnits(rdram);
            if (!options::cheats())
                return;
            // Versus (player 2's controller pressed on this screen): no cheats till the screen changes.
            static uint32_t versusScene = ~0u;
            const uint32_t scene = get<uint32_t>(rdram, addr::Scene);
            bozo::libs::Libraries &libraries = bozo::port::libraries(runtime);
            if (libraries.pad.input != nullptr)
            {
                bozo::libs::PadInputState state;
                libraries.pad.input->read(libraries.framesEnded, 1, state);
                if (state.buttons != 0u && versusScene != scene)
                {
                    versusScene = scene;
                    sc3::log::printf("[sc3:cheat] player 2's controller plays: no cheats on this screen (scene %#x)\n", scene);
                }
            }
            if (versusScene == scene)
                return;
            constexpr uint32_t kLeft = 0x004BB724u, kRight = 0x004D8EA4u;
            constexpr uint32_t kCopies[3] = {0x0u, 0x4u, 0xCu};
            constexpr float kOneBlow = 1.0f;
            static bool told = false;
            if (!told)
            {
                told = true;
                sc3::log::printf("[sc3:cheat] on: the fighter on the left can't lose, the one on the right falls at one blow\n");
            }
            static float most = 0.0f;
            const float now = get<float>(rdram, kLeft);
            if (now > most && now <= 10000.0f)
            {
                most = now;
                sc3::log::printf("[sc3:cheat] left's full health %.1f (scene %#x)\n", most, get<uint32_t>(rdram, addr::Scene));
            }
            // Each fighter's way out of the round (found in a fight's memory, 09/12): a word at the fighter + 0x37CC (the
            // fighters at the health - 0x37E4), 0 still in, 1 knocked out, 3 ring out; the game deals no more blows to
            // one that is out (0x1D9650). Sent back: a ring out of the left's made the right's, a blow on the left knocks
            // the right out.
            constexpr uint32_t kOut = 0x37CCu - 0x37E4u;
            const bool fight = get<uint32_t>(rdram, addr::Scene) == 0x8u;
            if (fight)
            {
                const uint32_t leftOut = get<uint32_t>(rdram, kLeft + kOut), rightOut = get<uint32_t>(rdram, kRight + kOut);
                if (leftOut != 0u && leftOut <= 8u && rightOut == 0u)
                {
                    put<uint32_t>(rdram, kLeft + kOut, 0u);
                    put<uint32_t>(rdram, kRight + kOut, leftOut);
                    sc3::log::printf("[sc3:cheat] frame %u: the left out (%u), made the right's\n", get<uint32_t>(rdram, addr::FrameNumber), leftOut);
                }
            }
            if (now > 0.0f && now < most)
            {
                for (const uint32_t copy : kCopies)
                    put<float>(rdram, kLeft + copy, most);
                if (fight && get<uint32_t>(rdram, kRight + kOut) == 0u)
                {
                    for (const uint32_t copy : kCopies)
                        put<float>(rdram, kRight + copy, 0.0f);
                    put<uint32_t>(rdram, kRight + kOut, 1u);
                    sc3::log::printf("[sc3:cheat] frame %u: left hit (%.1f), the right knocked out\n", get<uint32_t>(rdram, addr::FrameNumber), most - now);
                }
            }
            // Only when it looks like a health (its first two floats the same, as at a fight's start): not over something else.
            const float right = get<float>(rdram, kRight);
            if (right > kOneBlow && right <= 10000.0f && right == get<float>(rdram, kRight + 0x4u))
            {
                for (const uint32_t copy : kCopies)
                    put<float>(rdram, kRight + copy, kOneBlow);
            }
        }

        // The bug watch (10/12), with the measures on (the Debug tab, Bench.bat): written as the game plays, for two bugs
        // seen but not yet understood — an arena that does not load (often after several loaded in a row, Training) and
        // the character select's music that stops after a while.
        // - [sc3:watch] each scene change: how long the scene before lasted, its disc reads and sectors, failed reads;
        //   every 10 s in a scene that lasts, the reads in those 10 s (a load that never ends keeps reading, or stops).
        //   A failed disc read is always written ([sc3:cd] read FAILED, sc3_loads.cpp).
        // - [sc3:music] outside fights (their own trace, fightFrame), the sound trace kept in memory (the driver's
        //   commands, the voices keyed on, the transfers to the sound processor, bozoengine-music-trace.patch), and the
        //   sound meter: the loudest sample the mixer wrote, all the sound and the music alone (SC3 streams its music as
        //   the cores' PCM input: the voices keyed on are the menus' sounds, the first watch of 10/12 took them for the
        //   music and warned of silences that were none). Written once a scene: when its music has been silent 4 s after
        //   playing, and when all its sound has been silent 6 s after playing; the line in the log and the last 40 s of the
        //   trace in debug/music/silence_<frame>.txt. The 10 s lines give the music's and all the sound's peaks.
        struct BugWatch
        {
            uint32_t scene = 0xFFFFFFFFu;
            std::chrono::steady_clock::time_point since{}, lastTick{}, lastActive{};
            loads::DiscTotals atScene{}, atTick{};
            bool played = false, told = false, musicPlayed = false, musicTold = false;
            std::chrono::steady_clock::time_point lastMusic{};
            int musicPeak = 0, soundPeak = 0; // over the 10 s since the last line
            std::deque<std::pair<double, std::string>> recent; // the trace's last 40 s (seconds since the trace began)
        };
        BugWatch g_watch;

        void flushSilence(uint32_t frame)
        {
            const std::filesystem::path folder = bozo::app::userDirectory() / "debug" / "music";
            std::error_code ec;
            std::filesystem::create_directories(folder, ec);
            const std::filesystem::path path = folder / ("silence_" + std::to_string(frame) + ".txt");
            std::ofstream out(path);
            out << "Sound trace, the last 40 s before the silence (seconds since the trace began, the sound driver's notes)\n";
            for (const auto &[at, text] : g_watch.recent)
                out << at << " " << text << "\n";
            sc3::log::printf("[sc3:music] the trace before it: %s (%zu notes)\n", path.string().c_str(), g_watch.recent.size());
        }

        void bugWatch(const uint8_t *rdram)
        {
            namespace trace = bozo::audio::trace;
            BugWatch &w = g_watch;
            static const bool fromEnvironment = std::getenv("SC3_BUG_WATCH") != nullptr;
            if (!bozo::app::debug::on(bozo::app::debug::measures, fromEnvironment))
            {
                w.scene = 0xFFFFFFFFu;
                return;
            }
            const auto now = std::chrono::steady_clock::now();
            const uint32_t scene = get<uint32_t>(rdram, addr::Scene), frame = get<uint32_t>(rdram, addr::FrameNumber);
            const loads::DiscTotals disc = loads::discTotals();
            const bool fight = scene == 0x8u;
            if (scene != w.scene)
            {
                if (w.scene != 0xFFFFFFFFu)
                    sc3::log::printf("[sc3:watch] frame %u: scene 0x%x -> 0x%x, after %.1f s: %llu disc reads (%llu sectors), %llu failed\n",
                                     frame, w.scene, scene, std::chrono::duration<double>(now - w.since).count(),
                                     static_cast<unsigned long long>(disc.reads - w.atScene.reads),
                                     static_cast<unsigned long long>(disc.sectors - w.atScene.sectors),
                                     static_cast<unsigned long long>(disc.failed - w.atScene.failed));
                w.scene = scene;
                w.since = w.lastTick = w.lastActive = now;
                w.atScene = w.atTick = disc;
                w.played = w.told = w.musicPlayed = w.musicTold = false;
                w.lastMusic = now;
                w.recent.clear();
                // Outside fights, a new trace for each scene (a fight's is fightFrame's: left to it).
                if (!fight)
                    trace::start();
            }
            else if (now - w.lastTick >= std::chrono::seconds(10))
            {
                sc3::log::printf("[sc3:watch] frame %u: scene 0x%x for %.0f s, %llu disc reads (%llu sectors) in the last 10 s; "
                                 "peaks: music %d, all the sound %d (of 32767)\n", frame,
                                 scene, std::chrono::duration<double>(now - w.since).count(),
                                 static_cast<unsigned long long>(disc.reads - w.atTick.reads),
                                 static_cast<unsigned long long>(disc.sectors - w.atTick.sectors), w.musicPeak, w.soundPeak);
                w.lastTick = now;
                w.atTick = disc;
                w.musicPeak = w.soundPeak = 0;
            }
            // The sound meter (the mixer's peaks since the last frame).
            const int music = bozo::audio::meter::take(bozo::audio::meter::g_input);
            const int sound = bozo::audio::meter::take(bozo::audio::meter::g_output);
            w.musicPeak = std::max(w.musicPeak, music);
            w.soundPeak = std::max(w.soundPeak, sound);
            if (fight)
                return;
            if (!trace::on())
                trace::start(); // after a fight's trace stopped
            // The notes since the last frame, kept 40 s (what the driver did before a silence).
            std::string text = trace::take("");
            double last = 0.0;
            for (size_t at = 0; at < text.size();)
            {
                size_t end = text.find('\n', at);
                if (end == std::string::npos)
                    end = text.size();
                const std::string line = text.substr(at, end - at);
                at = end + 1;
                char *rest = nullptr;
                const double seconds = std::strtod(line.c_str(), &rest);
                std::string note = rest ? std::string(rest) : std::string();
                while (!note.empty() && note.front() == ' ')
                    note.erase(note.begin());
                w.recent.emplace_back(seconds, std::move(note));
                last = seconds;
            }
            while (!w.recent.empty() && last - w.recent.front().first > 40.0)
                w.recent.pop_front();
            // Silent: peaks under 64 (of 32767, -54 dB): what a quiet passage of the music never goes under for long.
            constexpr int kHeard = 64;
            if (sound >= kHeard)
            {
                w.played = true;
                w.lastActive = now;
            }
            if (music >= kHeard)
            {
                w.musicPlayed = true;
                w.lastMusic = now;
            }
            if (w.musicPlayed && !w.musicTold && now - w.lastMusic >= std::chrono::seconds(4))
            {
                w.musicTold = true;
                sc3::log::printf("[sc3:music] frame %u: scene 0x%x: its music stopped (silent 4 s, %.0f s into the scene)\n", frame,
                                 scene, std::chrono::duration<double>(now - w.since).count());
                flushSilence(frame);
            }
            if (w.played && !w.told && now - w.lastActive >= std::chrono::seconds(6))
            {
                w.told = true;
                sc3::log::printf("[sc3:music] frame %u: scene 0x%x: all its sound stopped (silent 6 s, %.0f s into the scene)\n", frame,
                                 scene, std::chrono::duration<double>(now - w.since).count());
                if (!w.musicTold)
                    flushSilence(frame);
            }
        }

        // The heap watch (BozoEngine #260), always on (light: a few hundred checks a frame, a line only when something
        // changes): the engine's libc heap (malloc, the MPEG decoder's blocks) runs from SetupHeap's start to the end of RAM
        // (0x2000000), over the main thread's stack and the handlers' stacks at the top of RAM. Whether the game ever gets a
        // heap block there decides whether the bug has consequences.
        // - [sc3:heap] once: the heap's end and the stacks' zone at the top of RAM, the heap's use then.
        // - [sc3:heap] new low: the heap's use each time its free bytes reach a new low (by 64 KB at least): free, largest
        //   free block, blocks in use, the scene: how close it comes to the stacks.
        // - [sc3:heap] ALERT: blocks in use inside the stacks' zone (a stack and a block write over each other), the part
        //   of the zone they cover; once per new overlap, and a line when the zone is free of them again.
        // The zone is gone through 4 KB a frame (16 bytes at a time, the heap's blocks' alignment), a whole pass each
        // few seconds.
        struct HeapWatch
        {
            uint32_t zone = 0;                 // the stacks' zone: from here to the end of RAM
            uint32_t lowestFree = 0xFFFFFFFFu; // the least free bytes seen
            uint32_t cursor = 0, first = 0, last = 0;        // this pass
            uint32_t overlapStart = 0, overlapEnd = 0;       // the last pass's
            uint32_t countdown = 0;
        };
        HeapWatch g_heap;

        void heapWatch(const uint8_t *rdram, PS2Runtime *runtime)
        {
            constexpr uint32_t kRamTop = 0x2000000u;
            HeapWatch &w = g_heap;
            bozo::libs::Libraries &libraries = bozo::port::libraries(runtime);
            const bozo::libs::Heap &heap = libraries.heap;
            if (!heap.ready()) // not set up yet: gameHeap() would set it up early
                return;
            const uint32_t scene = get<uint32_t>(rdram, addr::Scene), frame = get<uint32_t>(rdram, addr::FrameNumber);
            if (w.zone == 0u)
            {
                // The main thread's stack (the one that ends near the top of RAM, SetupThread's) and the handlers' (16 KB
                // each below 0x1FFFFF0, one per thread that ran a handler).
                const bozo::ee::Kernel &kernel = bozo::port::dispatcher(runtime).kernel();
                uint32_t zone = kRamTop;
                int32_t slots = 0;
                for (const auto &[id, thread] : kernel.threads())
                {
                    if (!thread)
                        continue;
                    if (thread->stackSize != 0u && thread->stack + thread->stackSize >= kRamTop - 0x100000u)
                        zone = std::min(zone, thread->stack);
                    slots = std::max(slots, thread->handlerSlot + 1);
                }
                if (zone >= kRamTop)
                    return; // no SetupThread yet
                zone = std::min(zone, bozo::ee::kHandlerStackTop - static_cast<uint32_t>(std::max(slots, 1)) * bozo::ee::kHandlerStackBytes);
                w.zone = w.cursor = zone & ~15u;
                sc3::log::printf("[sc3:heap] watched (BozoEngine #260): the stacks' zone 0x%x..0x%x (%u KB); "
                                 "free %u KB, largest free block %u KB, %zu blocks in use\n",
                                 w.zone, kRamTop, (kRamTop - w.zone) / 1024u, heap.totalFree() / 1024u,
                                 heap.largestFree() / 1024u, heap.blocks());
            }
            if (w.countdown-- == 0u)
            {
                w.countdown = 120u;
                const uint32_t free = heap.totalFree();
                if (w.lowestFree == 0xFFFFFFFFu || free + 65536u <= w.lowestFree)
                {
                    w.lowestFree = free;
                    sc3::log::printf("[sc3:heap] frame %u, scene 0x%x: new low: free %u KB, largest free block %u KB, %zu blocks in use\n",
                                     frame, scene, free / 1024u, heap.largestFree() / 1024u, heap.blocks());
                }
            }
            const uint32_t end = std::min(kRamTop, w.cursor + 4096u);
            for (uint32_t a = w.cursor; a < end; a += 16u)
                if (heap.contains(a, 1u))
                {
                    if (w.first == 0u)
                        w.first = a;
                    w.last = a + 16u;
                }
            w.cursor = end;
            if (w.cursor < kRamTop)
                return;
            // A whole pass.
            if (w.first != 0u && (w.first != w.overlapStart || w.last != w.overlapEnd))
                sc3::log::printf("[sc3:heap] ALERT frame %u, scene 0x%x: heap blocks in use inside the stacks' zone, 0x%x..0x%x "
                                 "(%u KB of %u KB); free %u KB, %zu blocks in use\n",
                                 frame, scene, w.first, w.last, (w.last - w.first) / 1024u, (kRamTop - w.zone) / 1024u,
                                 heap.totalFree() / 1024u, heap.blocks());
            else if (w.first == 0u && w.overlapStart != 0u)
                sc3::log::printf("[sc3:heap] frame %u, scene 0x%x: the stacks' zone free of heap blocks again\n", frame, scene);
            w.overlapStart = w.first, w.overlapEnd = w.last;
            w.first = w.last = 0u;
            w.cursor = w.zone;
        }

        void endOfFrame(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const auto workEnd = std::chrono::steady_clock::now();
            loads::watchFrame(rdram);
            screenPosition(rdram);
            startPresses(runtime);
            cheats(rdram, runtime);
            audio::noteFrame(rdram, get<uint32_t>(rdram, addr::Scene));
            loads::frameDone(get<uint32_t>(rdram, addr::FrameNumber));
            traceScene(rdram, runtime);
            bugWatch(rdram);
            heapWatch(rdram, runtime);
            skipLogos(rdram, runtime);
            loading::frame(get<uint32_t>(rdram, addr::Scene), namcoStep(rdram, runtime));
            movies::tick(runtime);
            const double field = clock::fieldSeconds(runtime);
            g_pacer.setCap(static_cast<uint32_t>(std::lround(1.0 / field)));
            // The screens under the start-up loading screen go as fast as the PC goes (sc3_loading.cpp).
            // SC3_PACED=1: paced to the screen even off real time (PS2X_DETERMINISTIC=1), so a player can play a run that
            // SC3_PAD_RECORD writes (Record.bat); the game's own frames are the same either way.
            static const bool pacedAnyway = [] {
                const char *e = std::getenv("SC3_PACED");
                return e && *e == '1';
            }();
            g_pacer.setPaced((bozo::port::realTime(runtime) || pacedAnyway) && !loading::active());
            const auto paceStart = std::chrono::steady_clock::now();
            g_pacer.frameEnd();
            const double paced = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - paceStart).count();
            loads::addTime(loads::Work::Pace, paced);
            fightFrame(rdram, workEnd, field);
            g_fight.paceEnd = workEnd; // frame to frame: what a frame took, its waits included (a late one is a frame missed)
            ot::holdStill();
            // The host fills a frame with no wait of its own (a movie's, in ADXM's sleep) up to an NTSC field; a PAL50 field
            // is longer, and the rest is charged here.
            const uint64_t fieldCycles = clock::fieldCycles(runtime), elapsed = bozo::port::now(runtime) - g_lastFrameEnd;
            if (fieldCycles > clock::kNtscFieldCycles && elapsed < fieldCycles)
                bozo::port::accountCycles(runtime, ctx, fieldCycles - elapsed);
            g_lastFrameEnd = bozo::port::now(runtime);
            const auto handStart = std::chrono::steady_clock::now();
            bozo::port::frameEnd(runtime, ctx);
            const double handed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - handStart).count();
            loads::addTime(loads::Work::Hand, handed);
            clock::anchor(runtime);
            loads::addTime(loads::Work::FrameEnd,
                           std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - paceStart).count() - paced - handed);
            noteField(rdram, runtime);
        }

        // The rest of _InitSys is the kernel's and the timer library's, native. Its first call makes the two library locks
        // that guest code goes on using (0x5792F8, 0x5792FC: the stdio list at 0x42B358).
        void initSys(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t returnTo = getRegU32(ctx, 31);
            applyLanguage(runtime);
            applyAspect(runtime);
            fn::InitSysRest(rdram, ctx, runtime);
            setReturnS32(ctx, 0);
            ctx->pc = returnTo;
        }

        void adxmVsyncSleep(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t caller = *reinterpret_cast<uint32_t *>(rdram + (getRegU32(ctx, 29) & 0x1FFFFFFu));
            if (getRegU32(ctx, 31) == addr::AdxmVsyncSleepReturn && caller == addr::MovieFrameWaitReturn)
            {
                ot::presentAlone();
                endOfFrame(rdram, ctx, runtime);
                ctx->pc = addr::AdxmVsyncSleepReturn;
                return;
            }
            fn::AdxmVsyncSleep(rdram, ctx, runtime);
        }

        void gsDrainWait(uint8_t *, R5900Context *ctx, PS2Runtime *)
        {
            setReturnS32(ctx, 0);
            ctx->pc = getRegU32(ctx, 31);
        }

        void padSetCallback(uint8_t *rdram, R5900Context *ctx, PS2Runtime *)
        {
            auto *current = reinterpret_cast<uint32_t *>(rdram + addr::PadCallback);
            setReturnU32(ctx, *current);
            *current = getRegU32(ctx, 4);
            ctx->pc = getRegU32(ctx, 31);
        }

        void fromScratchpad(uint8_t *, R5900Context *ctx, PS2Runtime *runtime)
        {
            packet::copyScratchpad(runtime, getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 6) & 0xFFFFu, false);
            ctx->pc = getRegU32(ctx, 31);
        }

        void toScratchpad(uint8_t *, R5900Context *ctx, PS2Runtime *runtime)
        {
            packet::copyScratchpad(runtime, getRegU32(ctx, 5), getRegU32(ctx, 4), getRegU32(ctx, 6) & 0xFFFFu, true);
            ctx->pc = getRegU32(ctx, 31);
        }

        void frameKick(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const auto overBudget = [&](uint32_t limit, uint32_t used) {
                return get<uint32_t>(rdram, addr::FrameLists + limit) < get<uint32_t>(rdram, addr::Renderer + used);
            };
            const uint32_t counts = addr::Renderer + 0x80u + (get<uint32_t>(rdram, addr::Renderer + 0x38u) ^ 1u);
            const uint8_t signalsA = rdram[counts + 0x16u];
            const uint8_t signalsB = rdram[counts + 0x18u];
            g_frameOpen = true;
            if (overBudget(0x28u, 0x68u) || overBudget(0x2Cu, 0x6Cu) || overBudget(0x34u, 0x74u) || overBudget(0x30u, 0x70u) ||
                get<uint16_t>(rdram, addr::FrameLists + 0x3Eu) != 0u || rdram[addr::OverBudget] != 0u)
            {
                rdram[addr::FrameSkipped] = 1u;
                put<uint16_t>(rdram, addr::FrameLists + 0x3Eu, 0u);
                rdram[addr::Renderer + 0x93u] = signalsB;
                rdram[addr::FinishFlag] = 1u;
                rdram[addr::Renderer + 0x92u] = signalsA;
                put<uint32_t>(rdram, addr::KickedFrameNumber, 0u);
                put<uint16_t>(rdram, addr::Renderer + 0x82u, 1u);
                ot::dropFrame(rdram);
                ctx->pc = getRegU32(ctx, 31);
                return;
            }
            rdram[addr::FrameSkipped] = 0u;
            put<uint32_t>(rdram, addr::KickedFrameNumber, get<uint32_t>(rdram, addr::FrameNumber));
            put<uint16_t>(rdram, addr::Renderer + 0x90u, 0u);
            ot::kick(rdram, ctx, runtime);
            rdram[addr::Renderer + 0x93u] = signalsB;
            rdram[addr::Renderer + 0x92u] = signalsA;
            rdram[addr::FinishFlag] = 1u;
            put<uint32_t>(rdram, addr::FinishCount, get<uint32_t>(rdram, addr::FinishCount) + 1u);
            put<uint16_t>(rdram, addr::Renderer + 0x82u, 1u);
            put<uint32_t>(rdram, addr::Signals, 0u);
            ctx->pc = getRegU32(ctx, 31);
        }

        void elapsedLines(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            if (g_frameOpen && getRegU32(ctx, 31) == addr::FrameEndReturn)
            {
                g_frameOpen = false;
                endOfFrame(rdram, ctx, runtime);
            }
            setReturnU32(ctx, clock::linesSinceVblank(rdram, ctx, runtime));
            ctx->pc = getRegU32(ctx, 31);
        }
    }

    void state(bozo::state::Archive &a) { bozo::state::fields(a, g_frameOpen, g_lastFrameEnd); }

    void install(Registry &runtime)
    {
        runtime.registerFunction(addr::InitSys, &initSys);
        runtime.registerFunction(addr::GsDrainWait, &gsDrainWait);
        runtime.registerFunction(addr::PadSetCallback, &padSetCallback);
        runtime.registerFunction(addr::GsExecStoreImage, &gsDrainWait);
        runtime.registerFunction(addr::FrameKick, &frameKick);
        runtime.registerFunction(addr::OtWalk, &answered);
        runtime.registerFunction(addr::OtWalkByGroup, &answered);
        runtime.registerFunction(addr::DmaInit, &answered);
        for (uint32_t address : addr::ChannelDriver)
            runtime.registerFunction(address, &answered);
        runtime.registerFunction(addr::FromScratchpad, &fromScratchpad);
        runtime.registerFunction(addr::FromScratchpadStop, &answered);
        runtime.registerFunction(addr::ToScratchpadWait, &answered);
        runtime.registerFunction(addr::ToScratchpad, &toScratchpad);
        runtime.registerFunction(addr::ElapsedLines, &elapsedLines);
        runtime.registerFunction(addr::SetDisplay, &answered);
        runtime.registerFunction(addr::SetDisplayFields, &answered);
        runtime.registerFunction(addr::VblankHandler, &vblankHandler);
        runtime.registerFunction(addr::FileUpload, &fileUpload);
        runtime.registerFunction(addr::AdxmVsyncSleep, &adxmVsyncSleep);
#ifdef SC3_RAE
        // A plain address (the override list takes it in R-AE's builds only: scripts/sc3_overrides_list.py --literals).
        runtime.registerFunction(0x0018CD48u, &textById);
        runtime.registerFunction(0x002AF128u, &menuSound);
        runtime.registerFunction(0x001B4460u, &setMotion);
        runtime.registerFunction(0x002D0098u, &mapDamage);
#endif
    }
}
