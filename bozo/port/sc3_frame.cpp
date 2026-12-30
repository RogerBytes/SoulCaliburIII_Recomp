// A frame on BozoEngine with no GS: the kick 0x10F098 in C++ (the draws go to the renderer, the state the GS handler
// 0x10E658 leaves behind is written at once), the game's DMA driver answered at its own functions so no chain is ever
// linked or sent, and the frame ends in the main loop's Timer 3 wait.
#include "sc3_frame_state.h"
#include "sc3_pal_display.h"
#include "sc3_texture_file.h"
#include "sc3_renderer.h"
#include "sc3_scene_task.h"
#include "sc3_port.h"
#include "sc3_draw.h"
#include "sc3_plugins.h"
#include "sc3_wide.h"

#include "bozo/app/frame_pacer.h"
#include "bozo/libs/libraries.h"
#include "bozo/ee/dispatcher.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <cstring>
#include <vector>

namespace sc3::frame
{
    namespace
    {
        bool g_frameOpen = false;
        bozo::app::FramePacer g_pacer;
        uint64_t g_lastFrameEnd = 0;

        void answered(uint8_t *, R5900Context *ctx, PS2Runtime *) { ctx->pc = getRegU32(ctx, 31); }

        void (*g_notice)(const std::string &) = nullptr;

        // The start-up logos cut short by any button. Namco's logo (scene 0x2, which also loads the game's data) and the
        // square logos after it (0x1D) are scenes whose task counts its frames at +0x40 and changes scene once the count
        // reaches its end (0x78 for 0x2, once its loads are done; 0xB5 for 0x1D). A press sets the count to its end, in the
        // scene and in the logos after it: the game fades out as it would, to the intro film (the THX film between them is
        // left out by default, sc3_movies.cpp).
        struct LogoScene
        {
            uint32_t scene, last;
        };
        // And the two screens between them and the intro film: 0x32 (a wait, its end read from the game's settings) and 0x31
        // (a screen of text, 0xF0 frames).
        constexpr LogoScene kLogoScenes[] = {{0x2u, 0x78u}, {0x1Du, 0xB5u}, {0x32u, 0x10000u}, {0x31u, 0xF0u}};

        // The Namco logo's loads (scene 0x2): its update steps its task's +0x5C through them, 0 to 8; at 8 they are done
        // and the logo can end (at its count's 0x78, or at a press). ~0: not in that scene, or its task not found (the
        // loading screen then goes by the disc's reads).
        uint32_t namcoStep(uint8_t *rdram)
        {
            static memory::SceneTask task;
            static uint32_t lastSearch = 0;
            const auto &state = memory::sceneState(rdram);
            const auto *calls = state.id == 0x2u ? state.find(0x2u) : nullptr;
            if (!calls)
            {
                task = {};
                return ~0u;
            }
            if (!task.current(rdram, *calls))
            {
                const uint32_t frame = memory::frameState(rdram).number;
                if (!task && frame - lastSearch < 8u)
                    return ~0u;
                lastSearch = frame;
                task = memory::SceneTask::find(rdram, *calls);
                if (!task)
                    return ~0u;
            }
            return task.step(rdram);
        }

        void skipLogos(uint8_t *rdram, PS2Runtime *runtime)
        {
            // (26/12, bench) SC3_NO_LOGO_SKIP: the start-up logos as on the PS2, no press cuts them short (the port's
            // own feature: it writes the scene task's count and the fade's step, the game's state then not PCSX2's;
            // partie5's CROSS at 784 ended the Sofdec/ADX logos 126 frames before PCSX2, which plays them out)
            static const bool noSkip = std::getenv("SC3_NO_LOGO_SKIP") != nullptr;
            if (noSkip)
                return;
            static bool before = true, skipping = false; // a button already down when the logos come does not count
            const uint32_t scene = memory::sceneState(rdram).id;
            const LogoScene *logo = nullptr;
            for (const LogoScene &l : kLogoScenes)
                if (l.scene == scene)
                    logo = &l;
            if (logo == nullptr)
            {
                before = true;
                if (scene != 0x1Eu) // the THX film between the logos and the screens after
                    skipping = false;
                else if (skipping && loading::enabled())
                    memory::sceneState(rdram).finishTransition();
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
                std::fprintf(stderr, "[sc3:logos] button pressed in scene 0x%x: the logos cut short\n", scene);
                // A line over the game, so that the player does not press again: in the console's language (its
                // configuration's bits 16-20: 2 French), else English. The loading screen's spinner says it instead.
                const uint32_t language = (bozo::port::dispatcher(runtime).osdConfig >> 16) & 0x1Fu;
                if (g_notice != nullptr && !loading::enabled())
                    g_notice(language == 2u ? "Chargement en cours..." : "Loading...");
            }
            before = down;
            loading::setCurtain(skipping);
            if (!skipping)
                return;
            const auto *calls = memory::sceneState(rdram).find(scene);
            if (!calls)
                return;
            static memory::SceneTask task;
            static uint32_t taskScene = ~0u;
            if (taskScene != scene || !task.current(rdram, *calls))
            {
                task = memory::SceneTask::find(rdram, *calls);
                if (task)
                    std::fprintf(stderr, "[sc3:logos] scene 0x%x: its task at %s+0x%x, count %u\n", scene,
                                 task.inScratchpad() ? "scratchpad" : "ram", task.offset(), task.frames(rdram));
                taskScene = scene;
                if (!task)
                {
                    std::fprintf(stderr, "[sc3:logos] scene 0x%x: its task not found\n", scene);
                    return;
                }
            }
            task.advance(rdram, logo->last);
            if (loading::enabled())
                memory::sceneState(rdram).finishTransition();
        }

        // The intermittent fault at 0x117808 (STATUS.md, not reproduced on demand): a file with no entries says who passed it.
        void fileUpload(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t file = getRegU32(ctx, 5);
            if (const auto header = memory::TextureFile(rdram, file).emptyUploadHeader())
                std::fprintf(stderr, "[sc3:frame] 0x1177E0 file 0x%x has no entries: index %u, packet 0x%x, ra 0x%x, frame %u, words %08x %08x %08x %08x\n", file,
                             getRegU32(ctx, 6), getRegU32(ctx, 4), getRegU32(ctx, 31), memory::frameState(rdram).number,
                             (*header)[0], (*header)[1], (*header)[2], (*header)[3]);
            fn::FileUpload(rdram, ctx, runtime);
        }

        void noteField(uint8_t *rdram, PS2Runtime *runtime)
        {
            memory::videoSignals(rdram).setField(bozo::port::vblankCount(runtime));
        }

        void vblankHandler(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            noteField(rdram, runtime);
            auto &video = memory::videoSignals(rdram);
            video.lines = clock::lines(runtime, ctx);
            video.cameraZoom = draw::cameraZoom();
            fn::VblankHandler(rdram, ctx, runtime);
        }

        void traceScene(const uint8_t *rdram, PS2Runtime *runtime)
        {
            static const bool on = std::getenv("SC3_TRACE_SCENE") != nullptr;
            static const std::vector<uint32_t> clocks = [] {
                std::vector<uint32_t> list;
                if (const char *text = std::getenv("SC3_TRACE_CLOCKS"))
                    for (const char *p = text; *p;)
                    {
                        char *end = nullptr;
                        list.push_back(memory::traceClockOffset(static_cast<uint32_t>(std::strtoul(p, &end, 16))));
                        p = *end ? end + 1 : end;
                    }
                return list;
            }();
            static std::vector<uint32_t> values(clocks.size(), 0u);
            static uint32_t last = 0xFFFFFFFFu;
            if (!on)
                return;
            const uint32_t frame = memory::frameState(rdram).number;
            if (memory::sceneState(rdram).id != last)
            {
                last = memory::sceneState(rdram).id;
                // "ended": the engine's frames ended (the count pad scripts, --capture-frames and PS2X_RAM_DUMP are keyed
                // on), not the game's own counter (the comparison bench places its presses and captures by it).
                std::fprintf(stderr, "[sc3:scene] frame %u scene 0x%x ended %u\n", frame, last,
                             static_cast<unsigned>(bozo::port::libraries(runtime).framesEnded));
            }
            for (size_t i = 0; i < clocks.size(); ++i)
            {
                const uint32_t v = memory::load<uint32_t>(rdram, clocks[i]);
                if (v != 0u && (values[i] == 0u || v < values[i]))
                    std::fprintf(stderr, "[sc3:scene] frame %u clock 0x%x starts\n", frame, clocks[i]);
                values[i] = v;
            }
        }

        void (*g_frameSound)(const uint8_t *rdram, uint32_t scene) = nullptr;

        // START pressed by player 1 or 2 (from up to down): told to the Modern interface (the band under APPUYEZ ... START,
        // cut at once).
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
                    draw::wide::startPressed();
                before[player] = down;
            }
        }

        void endOfFrame(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            if (kEuropeanDisc)
                memory::pal::resetScreenPosition(rdram);
            if (twoD::modernUi())
                startPresses(runtime);
            if (g_frameSound != nullptr)
                g_frameSound(rdram, memory::sceneState(rdram).id);
            traceScene(rdram, runtime);
            cheats::frame(rdram);
            skipLogos(rdram, runtime);
            loading::frame(memory::sceneState(rdram).id, loading::enabled() ? namcoStep(rdram) : ~0u, twoD::shownWide());
            movies::tick(runtime);
            const double field = clock::fieldSeconds(runtime);
            static double lastField = 0.0;
            if (field != lastField)
            {
                lastField = field;
                std::fprintf(stderr, "[sc3:video] game timing %.2f Hz (%.2f ms per field)\n", 1.0 / field, field * 1000.0);
            }
            g_pacer.setCap(static_cast<uint32_t>(std::lround(1.0 / field)));
            // The screens under the start-up loading screen go as fast as the PC goes (sc3_loading.cpp).
            // SC3_PACED=1: paced to the screen even off real time (PS2X_DETERMINISTIC=1), so a player can play the run
            // SC3_PAD_RECORD writes (scripts/sc3_determinism.py record); the game's own frames are the same either way.
            static const bool pacedAnyway = [] {
                const char *e = std::getenv("SC3_PACED");
                return e && *e == '1';
            }();
            g_pacer.setPaced((bozo::port::realTime(runtime) || pacedAnyway) && !loading::active());
            g_pacer.frameEnd();
            ot::holdStill();
            // The host fills a frame with no wait of its own (a movie's, in ADXM's sleep) up to an NTSC field; a PAL50 field
            // is longer, and the rest is charged here.
            const uint64_t fieldCycles = clock::fieldCycles(runtime), elapsed = bozo::port::now(runtime) - g_lastFrameEnd;
            // (29/12, bench: PS2X_NO_FRAME_PAD=1, the engine's rule, in PS2X_PCSX2_LIKE; A831) no frame filled: the console
            // has no such fill, the game waits for its vblank itself; filled, the EE's clock leaps over the vblank
            static const bool noPad = [] {
                const char *e = std::getenv("PS2X_NO_FRAME_PAD");
                return e && *e == '1';
            }();
            if (!noPad && fieldCycles > clock::kNtscFieldCycles && elapsed < fieldCycles)
                bozo::port::accountCycles(runtime, ctx, fieldCycles - elapsed);
            // (30/12, bench: A836) with no fill, a movie (Sofdec answered here, its player's waits gone) let the game's
            // frames run on unpaced: 10 a field in SC3's Sofdec logo, its logo's frame count over 10 times too soon (the
            // scene 0x31 at the counter 1307, PCSX2's at 3210). On the console the game's frame waits for its picture,
            // a vblank: here the frame's end goes on to the next vblank's start (taken there, on time)
            if (noPad && movies::anyPlaying())
                if (bozo::ee::Dispatcher *d = bozo::port::libraries(runtime).dispatcher())
                {
                    const uint64_t now = bozo::port::now(runtime), next = d->kernel().nextVblankStart();
                    if (next > now)
                        bozo::port::accountCycles(runtime, ctx, next - now);
                }
            g_lastFrameEnd = bozo::port::now(runtime);
            bozo::port::frameEnd(runtime, ctx);
            clock::anchor(runtime);
            noteField(rdram, runtime);
        }

        // The rest of _InitSys is the kernel's and the timer library's, native. Its first call makes the two library locks
        // that guest code goes on using (0x5792F8, 0x5792FC: the stdio list at 0x42B358).
        void initSys(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t returnTo = getRegU32(ctx, 31);
            applyLanguage(runtime);
            applyAspect(runtime);
            memory::setPalDialogEvent(rdram, options::palDialog());
            fn::InitSysRest(rdram, ctx, runtime);
            {
                // (25/12, bench: PS2X_GAME_KERNEL with InitThread, A385-A393) the rest of _InitSys's own calls left out
                // here include libkernel's InitThread: on the PS2 (PCSX2's syscall 0x20 from 0x43D2B8) it makes and
                // starts the library's topThread, thread 2, at priority 0, and puts the main thread at priority 1; left
                // out, the game's own threads were numbered from 2, not 3 (0x558538, 0x55FDD4 apart from the boot)
                static const bool initThread = [] {
                    const char *e = std::getenv("PS2X_GAME_KERNEL");
                    return e && std::string(",") .append(e).append(",").find(",InitThread,") != std::string::npos;
                }();
                if (initThread)
                    fn::InitThread(rdram, ctx, runtime);
            }
            setReturnS32(ctx, 0);
            ctx->pc = returnTo;
        }

        void adxmVsyncSleep(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t caller = memory::savedCaller(rdram, getRegU32(ctx, 29));
            // (30/12, bench, A844) with the game's own Sofdec (SC3_BENCH_REAL_SOFDEC=1) its own vsync sleep: the frame
            // ended here without one, the film's loop ran 30 frames a field and Sofdec's server never read its film
            static const bool realSofdec = [] { const char *e = std::getenv("SC3_BENCH_REAL_SOFDEC"); return e && *e == '1'; }();
            // (30/12, A851-A856) the picture still presented there: without it the renderer held each film picture a
            // second (its present hold), half a field a second
            if (realSofdec && getRegU32(ctx, 31) == addr::AdxmVsyncSleepReturn && caller == addr::MovieFrameWaitReturn)
                ot::presentAlone();
            if (!realSofdec && getRegU32(ctx, 31) == addr::AdxmVsyncSleepReturn && caller == addr::MovieFrameWaitReturn)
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
            setReturnU32(ctx, memory::setPadCallback(rdram, getRegU32(ctx, 4)));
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
            auto &frame = memory::frameState(rdram);
            auto &kicked = memory::kickedFrame(rdram);
            auto &renderer = memory::rendererState(rdram);
            auto &lists = memory::frameLists(rdram);
            const auto [signalsA, signalsB] = memory::frameSignals(rdram);
            g_frameOpen = true;
            if (renderer.overBudget(lists) || frame.overBudget != 0u)
            {
                frame.skipped = 1u;
                lists.overflow = 0u;
                renderer.signalsB = signalsB;
                frame.finished = 1u;
                renderer.signalsA = signalsA;
                kicked = 0u;
                renderer.finished = 1u;
                ot::dropFrame(rdram);
                plugins::frameEnd(rdram, ctx, runtime);
                ctx->pc = getRegU32(ctx, 31);
                return;
            }
            frame.skipped = 0u;
            kicked = frame.number;
            renderer.pending = 0u;
            ot::kick(rdram, ctx, runtime);
            renderer.signalsB = signalsB;
            renderer.signalsA = signalsA;
            frame.finished = 1u;
            ++frame.finishCount;
            renderer.finished = 1u;
            lists.signals = 0u;
            plugins::frameEnd(rdram, ctx, runtime);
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
        // (30/12, bench, A899: the game's own pad library (PS2X_NO_NATIVE with pad) asked padman for its SIF command
        // mode there (padman's request 0x18, then the IOP's command 0x80000019 to the EE at each vblank); answered
        // here, padman stayed in its DMA mode, the game's pad calls another way from the boot on) left to the game's
        // own code when its pad library is
        static const bool gamePad = [] {
            const char *e = std::getenv("PS2X_NO_NATIVE");
            return e && std::string(",").append(e).append(",").find(",pad,") != std::string::npos;
        }();
        if (!gamePad)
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
    }
}

namespace sc3
{
    void setNotice(void (*notice)(const std::string &text)) { frame::g_notice = notice; }
    void setFrameSound(void (*sound)(const uint8_t *rdram, uint32_t scene)) { frame::g_frameSound = sound; }
}
