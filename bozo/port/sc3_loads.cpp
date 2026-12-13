// What the game loads, told to the subsystems that find their data by where it was read from (ROOT.OLK's leaves): its first
// index request (0x150418: ROOT.OLK's sector), each sceCdRead, each memcpy of a model.
#include "bozo/app/live_debug.h"
#include "sc3_log.h"
#include "sc3_draw.h"
#include "sc3_meshes.h"
#include "sc3_textures.h"

#include "bozo/ee/kernel.h"
#include "bozo/libs/cd.h"
#include "bozo/libs/libraries.h"
#include "bozo/audio/trace.h"

#include <array>
#include <utility>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
#include <cstring>

namespace sc3::loads
{
    // Test (SC3_WATCH=<hex address>[,<hex address>...]): the reads, copies and frames that change 32 bytes there (what wrote
    // French text over the Perfect's voice in the announcer's bank, 0x1EFF950), with what they leave there; and every disc
    // read or copy into 0x1E80000..0x1F20000 (the bank's area).
    const std::vector<uint32_t> &watchAddresses()
    {
        static const std::vector<uint32_t> list = [] {
            std::vector<uint32_t> out;
            if (const char *v = std::getenv("SC3_WATCH"))
                for (const char *p = v; *p;)
                {
                    char *end = nullptr;
                    out.push_back(static_cast<uint32_t>(std::strtoul(p, &end, 16)) & 0x01FFFFF0u);
                    p = *end ? end + 1 : end;
                }
            return out;
        }();
        return list;
    }
    void watchShow(const uint8_t *rdram, uint32_t at, const char *what)
    {
        char text[33];
        for (int i = 0; i < 32; ++i)
        {
            const uint8_t c = rdram[at + i];
            text[i] = c >= 32u && c < 127u ? static_cast<char>(c) : '.';
        }
        text[32] = 0;
        sc3::log::printf("[sc3:watch] frame %u scene %#x %#x %s: now \"%s\"\n", *reinterpret_cast<const uint32_t *>(rdram + addr::FrameNumber),
                     *reinterpret_cast<const uint32_t *>(rdram + addr::Scene), at, what, text);
    }
    void watchRange(const uint8_t *rdram, uint32_t to, uint32_t bytes, const char *what)
    {
        if (watchAddresses().empty())
            return;
        if (to < 0x1F20000u && to + bytes > 0x1E80000u)
            sc3::log::printf("[sc3:watch] frame %u scene %#x %s (to %#x..%#x)\n", *reinterpret_cast<const uint32_t *>(rdram + addr::FrameNumber),
                         *reinterpret_cast<const uint32_t *>(rdram + addr::Scene), what, to, to + bytes - 1u);
        for (uint32_t w : watchAddresses())
            if (w + 32u > to && w < to + bytes)
                watchShow(rdram, w, what);
    }
    void watchFrame(const uint8_t *rdram)
    {
        static std::vector<std::array<uint8_t, 32>> before(watchAddresses().size());
        for (size_t i = 0; i < watchAddresses().size(); ++i)
        {
            const uint32_t at = watchAddresses()[i];
            if (std::memcmp(before[i].data(), rdram + at, 32) != 0)
            {
                std::memcpy(before[i].data(), rdram + at, 32);
                watchShow(rdram, at, "changed by the frame's code");
                // The memory around, written once per change (watch_<frame>.bin, 0x1E00000..0x2000000), to read what holds
                // the text and what lies before it.
                const uint32_t frame = *reinterpret_cast<const uint32_t *>(rdram + addr::FrameNumber);
                if (frame > 200u)
                {
                    char name[64];
                    std::snprintf(name, sizeof(name), "watch_%u.bin", frame);
                    if (std::FILE *out = std::fopen(name, "wb"))
                    {
                        std::fwrite(rdram + 0x1E00000u, 1, 0x200000u, out);
                        std::fclose(out);
                    }
                }
            }
        }
    }

    namespace
    {
        std::atomic<uint64_t> g_reads{0}, g_sectors{0}, g_failed{0};

        // The bug watch (sc3_frame.cpp, 10/12): on the character select (scene 0xb), each file the game asks for and each
        // disc read written ([sc3:selectload]), for the preview that stays a fog: which request never got its data.
        bool selectTrace(const uint8_t *rdram)
        {
            static const bool fromEnvironment = std::getenv("SC3_BUG_WATCH") != nullptr;
            return *reinterpret_cast<const uint32_t *>(rdram + addr::Scene) == 0xBu &&
                   bozo::app::debug::on(bozo::app::debug::measures, fromEnvironment);
        }

        void fileRequest(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            const R5900Context arguments = *ctx;
            textures::noteRequest(ctx);
            meshes::noteRequest(ctx);
            twoD::noteRequest(rdram, ctx, runtime);
            fn::FileRequest(rdram, ctx, runtime);
            if (selectTrace(rdram))
                sc3::log::printf("[sc3:selectload] frame %u request a0 %#x a1 %#x a2 %#x a3 %#x t0 %#x -> %#x\n",
                                 *reinterpret_cast<const uint32_t *>(rdram + addr::FrameNumber), getRegU32(&arguments, 4),
                                 getRegU32(&arguments, 5), getRegU32(&arguments, 6), getRegU32(&arguments, 7),
                                 getRegU32(&arguments, 8), getRegU32(ctx, 2));
        }

        // sceCdRead(lbn, sectors, buffer, mode) with no drive time (SC3_CD_INSTANT): 1, 0 when the disc cannot be read.
        void readInstant(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            bozo::libs::Libraries &l = bozo::port::libraries(runtime);
            bozo::libs::CdState &cd = l.cd;
            const uint32_t lbn = getRegU32(ctx, 4), n = getRegU32(ctx, 5), to = getRegU32(ctx, 6);
            bool ok = true;
            if (!cd.disc.isOpen())
            {
                std::string error;
                ok = !cd.imagePath.empty() && cd.disc.open(cd.imagePath, error);
            }
            const size_t bytes = static_cast<size_t>(n) * bozo::libs::kSectorBytes;
            const uint32_t at = to & 0x01FFFFFFu;
            std::vector<uint8_t> data(bytes);
            ok = ok && at + bytes <= 0x02000000u && cd.disc.read(lbn, n, data.data());
            if (ok)
                std::memcpy(rdram + at, data.data(), bytes);
            else
            {
                // Always written (rare): a read that failed leaves the game waiting on data that never came (the bug
                // watch's lead for an arena that does not load, 10/12).
                ++g_failed;
                sc3::log::printf("[sc3:cd] read FAILED: lbn %#x, %u sectors to %#x (disc open %s)\n", lbn, n, at,
                                 cd.disc.isOpen() ? "yes" : "no");
            }
            cd.error = ok ? 0 : -1;
            cd.readBytes = ok ? static_cast<uint32_t>(bytes) : 0u;
            cd.readEnd = bozo::port::now(runtime);
            if (ok && cd.callback && l.dispatcher())
            {
                bozo::ee::QueuedHandler h;
                h.kind = bozo::ee::kInvokeLibraryCall;
                h.pc = cd.callback;
                h.gp = cd.callbackGp;
                h.sp = cd.callbackStack;
                h.a[0] = 1; // SCECdFuncRead
                l.queueHandler(h, bozo::libs::Resume{});
            }
            setReturnS32(ctx, ok ? 1 : 0);
            ctx->pc = getRegU32(ctx, 31);
        }

        void cdRead(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            static const bool trace = std::getenv("SC3_TRACE_CD") != nullptr;
            if (trace)
                sc3::log::printf("[sc3:cd] f%u %x %x %x\n", *reinterpret_cast<const uint32_t *>(rdram + addr::FrameNumber), getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 6));
            const R5900Context arguments = *ctx;
            using clock = std::chrono::steady_clock;
            const auto ms = [](clock::time_point from, clock::time_point to) { return std::chrono::duration<double, std::milli>(to - from).count(); };
            const auto t0 = clock::now();
            ++g_reads;
            g_sectors += getRegU32(ctx, 5);
            if (selectTrace(rdram))
                sc3::log::printf("[sc3:selectload] frame %u disc read lbn %#x, %u sectors to %#x\n",
                                 *reinterpret_cast<const uint32_t *>(rdram + addr::FrameNumber), getRegU32(ctx, 4), getRegU32(ctx, 5),
                                 getRegU32(ctx, 6) & 0x01FFFFFFu);
            textures::noteReadBefore(rdram, ctx);
            meshes::noteReadBefore(rdram, ctx);
            twoD::noteReadBefore(rdram, ctx, runtime);
            loading::noteDiscRead();
            const auto t1 = clock::now();
            // The read made here as BozoEngine's sceCdRead makes it (cd.cpp: the sectors copied,
            // the callback queued), but with no drive time. The library charges each read its drive's time to the game's
            // clock at once (114400 EE cycles a sector): a fighter the character select loads (about 1 MB, 200 ms) moved
            // the clock that far ahead of real time, the sound of that leap was skipped (FreeHost::frameSound), and the
            // music ran about 2.5 times too fast while the cursor moved. Still synchronous: the read is never left
            // unfinished when the cursor moves on (CdState::timedCompletion could be, and the port lost fighters then).
            // In real time only: a headless or pinned run keeps the library's drive time (its checks against the reference).
            if (bozo::port::realTime(runtime))
                readInstant(rdram, ctx, runtime);
            else
                bozo::port::callLibrary(runtime, ctx, addr::CdRead);
            const auto t2 = clock::now();
            if (!watchAddresses().empty())
            {
                const uint32_t lbn = getRegU32(&arguments, 4), n = getRegU32(&arguments, 5), to = getRegU32(&arguments, 6) & 0x01FFFFFFu;
                char what[96];
                std::snprintf(what, sizeof(what), "disc read lbn %#x sectors %u", lbn, n);
                watchRange(rdram, to, n * 2048u, what);
            }
            // Test (SC3_FIGHT_TRACE): each read in a fight, where to, and whether it holds the text the Perfect's sound came
            // out as ("waouh").
            if (bozo::audio::trace::on())
            {
                const uint32_t lbn = getRegU32(&arguments, 4), n = getRegU32(&arguments, 5), to = getRegU32(&arguments, 6) & 0x01FFFFFFu;
                const size_t bytes = static_cast<size_t>(n) * 2048u;
                const char *text = nullptr;
                // The search only in a fight (the test's): outside fights the bug watch keeps the trace on (sc3_frame.cpp),
                // and a search of every read made the menus' loads slower.
                const bool fight = *reinterpret_cast<const uint32_t *>(rdram + addr::Scene) == 0x8u;
                if (fight && to + bytes <= 0x02000000u)
                    for (size_t i = 0; i + 5 <= bytes && !text; ++i)
                        if (std::memcmp(rdram + to + i, "waouh", 5) == 0)
                            text = reinterpret_cast<const char *>(rdram + to + i);
                bozo::audio::trace::note("cd lbn %#x sectors %u to %#x..%#x%s", lbn, n, to, to + static_cast<uint32_t>(bytes) - 1u,
                                         text ? " (holds \"waouh\")" : "");
            }
            meshes::noteReadAfter(rdram, const_cast<R5900Context *>(&arguments));
            twoD::noteReadAfter(rdram, const_cast<R5900Context *>(&arguments), runtime);
            const auto t3 = clock::now();
            // Diagnostic: the game waits for this call; a slow one is a hitch (and the sound starves).
            addTime(Work::ReadNotes, ms(t0, t1) + ms(t2, t3));
            addTime(Work::DiscRead, ms(t1, t2));
            if (ms(t0, t3) >= 15.0)
                sc3::log::printf("[sc3:slow] disc read, %u sectors at %#x: %.1f ms (notes before %.1f, read %.1f, notes after %.1f)\n",
                             getRegU32(&arguments, 5), getRegU32(&arguments, 4), ms(t0, t3), ms(t0, t1), ms(t1, t2), ms(t2, t3));
        }

        void copy(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            const auto t0 = std::chrono::steady_clock::now();
            const uint32_t bytes = getRegU32(ctx, 6);
            textures::noteCopy(rdram, ctx);
            meshes::noteCopy(rdram, ctx);
            const uint32_t copyTo = getRegU32(ctx, 4) & 0x01FFFFFFu, copyFrom = getRegU32(ctx, 5) & 0x01FFFFFFu;
            fn::Copy(rdram, ctx, runtime);
            if (!watchAddresses().empty())
            {
                char what[96];
                std::snprintf(what, sizeof(what), "copy of %u bytes from %#x", bytes, copyFrom);
                watchRange(rdram, copyTo, bytes, what);
            }
            const double took = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            addTime(Work::Copy, took);
            if (took >= 15.0)
                sc3::log::printf("[sc3:slow] copy of %u bytes: %.1f ms\n", bytes, took);
        }
    }

    namespace
    {
        double g_spent[static_cast<int>(Work::Count)] = {};
        uint64_t g_frameCount = 0; // frames ended (frameDone)
        void reportCallees();
        // This frame's dearest calls of the main loop (the slow frames' notes: what the game's own time went to).
        std::string topCallees();
        void resetFrameCallees();
        uint32_t g_calls[static_cast<int>(Work::Count)] = {};
        std::chrono::steady_clock::time_point g_frameStart;
        bool on()
        {
            // SC3_AUDIO_STATS, or the Debug tab's measures (F2, while the game runs).
            static const bool yes = [] { const char *v = std::getenv("SC3_AUDIO_STATS"); return v && *v && *v != '0'; }();
            return bozo::app::debug::on(bozo::app::debug::measures, yes);
        }
    }

    void addTime(Work work, double ms)
    {
        g_spent[static_cast<int>(work)] += ms;
        ++g_calls[static_cast<int>(work)];
    }

    bool timing() { return on(); }

    namespace
    {
        thread_local int g_timedDepth = 0;
        // Every 120 frames (SC3_AUDIO_STATS): what a frame's time went to, on average, and its computing (the waits and
        // the handing over left out) at its 95th percentile and worst.
        struct Costs
        {
            uint32_t frames = 0;
            double total = 0.0, wait = 0.0, pace = 0.0, hand = 0.0, meshes = 0.0, twoD = 0.0, loads = 0.0;
            std::vector<float> compute;
        } g_costs;
    }

    Timed::Timed(Work w) : work(w)
    {
        // The measures turned on or off while a timed part runs (the Debug tab, live): its depth undone only if counted
        // in, never left off by one (one off, no part was the outer one again: the hooks' times read 0.00).
        if (!on())
            return;
        counted = true;
        if (g_timedDepth++ == 0)
            outer = true, start = std::chrono::steady_clock::now();
    }

    Timed::~Timed()
    {
        if (!counted)
            return;
        --g_timedDepth;
        if (outer && on())
            addTime(work, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    }

    void frameDone(uint32_t frame)
    {
        const auto now = std::chrono::steady_clock::now();
        if (on() && g_frameStart.time_since_epoch().count() != 0)
        {
            const double total = std::chrono::duration<double, std::milli>(now - g_frameStart).count();
            // Frames at least this long written (SC3_SLOW_FRAME_MS, default 25 ms).
            // (The Debug tab's measures: 18 ms, Bench.bat's.)
            static const double fromEnvironment = [] {
                const char *v = std::getenv("SC3_SLOW_FRAME_MS");
                return v && *v ? std::strtod(v, nullptr) : 0.0;
            }();
            const double slow = fromEnvironment > 0.0 ? fromEnvironment : bozo::app::debug::measures.load(std::memory_order_relaxed) > 0 ? 18.0 : 25.0;
            if (total >= slow)
            {
                double port = 0.0;
                for (double t : g_spent)
                    port += t;
                // During a fight's trace (SC3_FIGHT_TRACE): noted in memory, written with the fight's (stderr is unbuffered:
                // a line written each slow frame slowed the game down, more frames came out slow, the sound broke up).
                // Otherwise the long ones only (25 ms and more), written at once.
                const std::string top = topCallees();
                if (bozo::audio::trace::on())
                    bozo::audio::trace::note("slow %.1f: wait %.1f pace %.1f hand %.1f 3D %.1f 2D %.1f loads %.1f end %.1f game %.1f |%s", total,
                                             g_spent[5], g_spent[6], g_spent[7], g_spent[8], g_spent[9], g_spent[0] + g_spent[1] + g_spent[2] + g_spent[3],
                                             g_spent[4], total - port, top.c_str());
                else if (total >= 25.0)
                    sc3::log::printf("[sc3:frame] frame %u took %.1f ms: disc reads %.1f ms (%u), notes on reads %.1f ms, copies %.1f ms (%u), "
                                         "texture decodes %.1f ms (%u), frame end (pacing, handing the frame over) %.1f ms; the rest (the game's own "
                                         "code and the port's drawing hooks) %.1f ms; dearest calls:%s\n",
                                 frame, total, g_spent[0], g_calls[0], g_spent[1], g_spent[2], g_calls[2], g_spent[3], g_calls[3], g_spent[4], total - port,
                                 top.c_str());
            }
        }
        if (on() && g_frameStart.time_since_epoch().count() != 0)
        {
            const double total = std::chrono::duration<double, std::milli>(now - g_frameStart).count();
            const auto at = [](Work w) { return g_spent[static_cast<int>(w)]; };
            Costs &c = g_costs;
            ++c.frames;
            c.total += total, c.wait += at(Work::Wait), c.pace += at(Work::Pace), c.hand += at(Work::Hand);
            c.meshes += at(Work::Meshes), c.twoD += at(Work::TwoD);
            c.loads += at(Work::DiscRead) + at(Work::ReadNotes) + at(Work::Copy) + at(Work::TextureDecode);
            c.compute.push_back(static_cast<float>(total - at(Work::Wait) - at(Work::Pace) - at(Work::Hand)));
            if (c.frames >= 120u)
            {
                std::vector<float> sorted = c.compute;
                std::sort(sorted.begin(), sorted.end());
                const double n = c.frames;
                const double computing = c.total - c.wait - c.pace - c.hand;
                sc3::log::printf("[sc3:cost] %u frames, per frame: %.2f ms = waits %.2f (field %.2f, pacer %.2f) + handing over %.2f + "
                                     "computing %.2f (3D hooks %.2f, 2D hooks %.2f, loads %.2f, the game and the rest %.2f); computing 95%% %.2f, worst %.2f\n",
                             c.frames, c.total / n, (c.wait + c.pace) / n, c.wait / n, c.pace / n, c.hand / n, computing / n, c.meshes / n,
                             c.twoD / n, c.loads / n, (computing - c.meshes - c.twoD - c.loads) / n, sorted[static_cast<size_t>(0.95 * (sorted.size() - 1))],
                             sorted.back());
                c = Costs{};
            }
        }
        if (on())
            reportCallees();
        ++g_frameCount;
        g_frameStart = now;
        for (int i = 0; i < static_cast<int>(Work::Count); ++i)
            g_spent[i] = 0.0, g_calls[i] = 0;
        resetFrameCallees();
    }

    namespace
    {
        // The calls the main loop makes each frame (PAL's addresses, SCES_533.12: 0x12DB00 to 0x12E9F0, game code only, none the port already overrides),
        // each one's time per frame: in all, in the port's 3D and 2D hooks within it, in the clock's and the pacer's
        // waits within it; the rest is the game's own code (its logic, or its building of what is drawn).
        constexpr uint32_t kCallees[] = {0x13a5c0u, 0x13b328u, 0x144280u, 0x12fbd0u, 0x148580u, 0x144f10u, 0x12ad88u, 0x138770u, 0x128078u,
                                         0x12aa98u, 0x12a408u, 0x12a828u, 0x129cc8u, 0x11fc70u, 0x136a70u, 0x1316c8u, 0x1316d0u, 0x128488u,
                                         0x128360u, 0x205b60u, 0x150808u, 0x12a8a8u, 0x12ac80u, 0x141d68u, 0x12ef58u, 0x12ef78u, 0x163730u,
                                         0x163688u, 0x153ef0u, 0x12f4d8u};
        constexpr size_t kCalleeCount = sizeof(kCallees) / sizeof(kCallees[0]);
        struct Callee
        {
            RecompiledFunction inner = nullptr;
            double ms = 0.0, port = 0.0, wait = 0.0;
            double frameMs = 0.0; // this frame's (its game time: its own, the port's hooks and waits within it left out)
            uint64_t calls = 0;
        };
        Callee g_callees[kCalleeCount];
        uint32_t g_calleeFrames = 0;

        template <size_t I>
        void timedCallee(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            Callee &c = g_callees[I];
            if (!on())
            {
                c.inner(rdram, ctx, runtime);
                return;
            }
            const auto spent = [](Work w) { return g_spent[static_cast<int>(w)]; };
            const double port0 = spent(Work::Meshes) + spent(Work::TwoD), wait0 = spent(Work::Wait) + spent(Work::Pace) + spent(Work::Hand);
            const uint64_t frame0 = g_frameCount;
            const auto from = std::chrono::steady_clock::now();
            c.inner(rdram, ctx, runtime);
            if (g_frameCount != frame0)
                return; // a frame ended within it: its shares were reset
            const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
            const double port = spent(Work::Meshes) + spent(Work::TwoD) - port0, wait = spent(Work::Wait) + spent(Work::Pace) + spent(Work::Hand) - wait0;
            c.ms += ms;
            c.port += port;
            c.wait += wait;
            c.frameMs += ms - port - wait;
            ++c.calls;
        }

        void resetFrameCallees()
        {
            for (Callee &c : g_callees)
                c.frameMs = 0.0;
        }

        std::string topCallees()
        {
            size_t order[kCalleeCount];
            for (size_t i = 0; i < kCalleeCount; ++i)
                order[i] = i;
            std::sort(order, order + kCalleeCount, [](size_t a, size_t b) { return g_callees[a].frameMs > g_callees[b].frameMs; });
            std::string out;
            char part[48];
            for (size_t k = 0; k < 3 && k < kCalleeCount; ++k)
                if (g_callees[order[k]].frameMs >= 0.5)
                {
                    std::snprintf(part, sizeof(part), " %#x %.1f", kCallees[order[k]], g_callees[order[k]].frameMs);
                    out += part;
                }
            return out;
        }

        void reportCallees()
        {
            if (++g_calleeFrames < 120u)
                return;
            std::string line;
            char part[128];
            const double n = g_calleeFrames;
            for (size_t i = 0; i < kCalleeCount; ++i)
            {
                Callee &c = g_callees[i];
                if (c.calls != 0u && c.ms / n >= 0.05)
                {
                    std::snprintf(part, sizeof(part), " %#x %.2f (game %.2f, port %.2f, waits %.2f, %.1f calls);", kCallees[i], c.ms / n,
                                  (c.ms - c.port - c.wait) / n, c.port / n, c.wait / n, static_cast<double>(c.calls) / n);
                    line += part;
                }
                c.ms = c.port = c.wait = 0.0, c.calls = 0;
            }
            sc3::log::printf("[sc3:costloop] per frame, ms:%s\n", line.c_str());
            g_calleeFrames = 0;
        }
    }

    namespace
    {
        // The call's own code, as the runtime had it (another override, or the generated function): what its timing runs.
        bool timeCallee(Registry &runtime, size_t i)
        {
            RecompiledFunction inner = runtime.find(kCallees[i]);
            if (!inner)
                for (size_t k = 0; k < sc3_function_count; ++k)
                    if (sc3_function_table[k].address == kCallees[i])
                        inner = sc3_function_table[k].function;
            g_callees[i].inner = inner;
            return inner != nullptr;
        }
    }

    void installCosts(Registry &runtime)
    {
        if (!on())
            return;
        if (timeCallee(runtime, 0))
            runtime.registerFunction(0x13a5c0u, &timedCallee<0>);
        if (timeCallee(runtime, 1))
            runtime.registerFunction(0x13b328u, &timedCallee<1>);
        if (timeCallee(runtime, 2))
            runtime.registerFunction(0x144280u, &timedCallee<2>);
        if (timeCallee(runtime, 3))
            runtime.registerFunction(0x12fbd0u, &timedCallee<3>);
        if (timeCallee(runtime, 4))
            runtime.registerFunction(0x148580u, &timedCallee<4>);
        if (timeCallee(runtime, 5))
            runtime.registerFunction(0x144f10u, &timedCallee<5>);
        if (timeCallee(runtime, 6))
            runtime.registerFunction(0x12ad88u, &timedCallee<6>);
        if (timeCallee(runtime, 7))
            runtime.registerFunction(0x138770u, &timedCallee<7>);
        if (timeCallee(runtime, 8))
            runtime.registerFunction(0x128078u, &timedCallee<8>);
        if (timeCallee(runtime, 9))
            runtime.registerFunction(0x12aa98u, &timedCallee<9>);
        if (timeCallee(runtime, 10))
            runtime.registerFunction(0x12a408u, &timedCallee<10>);
        if (timeCallee(runtime, 11))
            runtime.registerFunction(0x12a828u, &timedCallee<11>);
        if (timeCallee(runtime, 12))
            runtime.registerFunction(0x129cc8u, &timedCallee<12>);
        if (timeCallee(runtime, 13))
            runtime.registerFunction(0x11fc70u, &timedCallee<13>);
        if (timeCallee(runtime, 14))
            runtime.registerFunction(0x136a70u, &timedCallee<14>);
        if (timeCallee(runtime, 15))
            runtime.registerFunction(0x1316c8u, &timedCallee<15>);
        if (timeCallee(runtime, 16))
            runtime.registerFunction(0x1316d0u, &timedCallee<16>);
        if (timeCallee(runtime, 17))
            runtime.registerFunction(0x128488u, &timedCallee<17>);
        if (timeCallee(runtime, 18))
            runtime.registerFunction(0x128360u, &timedCallee<18>);
        if (timeCallee(runtime, 19))
            runtime.registerFunction(0x205b60u, &timedCallee<19>);
        if (timeCallee(runtime, 20))
            runtime.registerFunction(0x150808u, &timedCallee<20>);
        if (timeCallee(runtime, 21))
            runtime.registerFunction(0x12a8a8u, &timedCallee<21>);
        if (timeCallee(runtime, 22))
            runtime.registerFunction(0x12ac80u, &timedCallee<22>);
        if (timeCallee(runtime, 23))
            runtime.registerFunction(0x141d68u, &timedCallee<23>);
        if (timeCallee(runtime, 24))
            runtime.registerFunction(0x12ef58u, &timedCallee<24>);
        if (timeCallee(runtime, 25))
            runtime.registerFunction(0x12ef78u, &timedCallee<25>);
        if (timeCallee(runtime, 26))
            runtime.registerFunction(0x163730u, &timedCallee<26>);
        if (timeCallee(runtime, 27))
            runtime.registerFunction(0x163688u, &timedCallee<27>);
        if (timeCallee(runtime, 28))
            runtime.registerFunction(0x153ef0u, &timedCallee<28>);
        if (timeCallee(runtime, 29))
            runtime.registerFunction(0x12f4d8u, &timedCallee<29>);
    }

    namespace
    {
        // The bench (tools/bench, PS2X_RANDOM_LOG set): each call of the game's random functions, read only, in the
        // log beside the engine's "[bench] frame N" lines: "[bench] random <function> from <caller> a0 <argument> ->
        // <result> f0 <float result>" (every entry of the random library 0x152dd0..0x154300 called from elsewhere, and
        // rand 0x4329f8): which code draws what and when, the port beside PCSX2. Nothing without it.
        constexpr uint32_t kRandomCalls[] = {0x153138u, 0x4329f8u, 0x153150u, 0x153a60u, 0x153338u, 0x1533d0u,
                                             0x1534d0u, 0x153728u, 0x153760u, 0x153988u, 0x153ba0u, 0x153c70u};
        RecompiledFunction g_randomInner[std::size(kRandomCalls)] = {};
        unsigned long long g_randomStirs = 0;

        template <size_t I>
        void loggedRandom(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t from = getRegU32(ctx, 31), a0 = getRegU32(ctx, 4);
            g_randomInner[I](rdram, ctx, runtime);
            // The random library's own calls (0x152dd0..0x154300: 0x153ef0 stirs the generators thousands of times a
            // frame, in the game's wait loop) only counted, told with the next call from elsewhere ("stirred N").
            if (from >= 0x152dd0u && from < 0x154300u)
            {
                ++g_randomStirs;
                return;
            }
            std::fprintf(stderr, "[bench] random %#x from %#x a0 %#x -> %#x f0 %g stirred %llu\n", kRandomCalls[I], from, a0,
                         getRegU32(ctx, 2), static_cast<double>(ctx->f[0]), g_randomStirs);
            g_randomStirs = 0;
        }

        // The code a random function had (another override, or the generated function): what its log runs.
        bool findRandom(Registry &runtime, size_t i)
        {
            RecompiledFunction inner = runtime.find(kRandomCalls[i]);
            if (!inner)
                for (size_t k = 0; k < sc3_function_count; ++k)
                    if (sc3_function_table[k].address == kRandomCalls[i])
                        inner = sc3_function_table[k].function;
            g_randomInner[i] = inner;
            return inner != nullptr;
        }
    }

    void installRandomLog(Registry &runtime)
    {
        if (!std::getenv("PS2X_RANDOM_LOG"))
            return;
        if (findRandom(runtime, 0))
            runtime.registerFunction(0x153138u, &loggedRandom<0>);
        if (findRandom(runtime, 1))
            runtime.registerFunction(0x4329f8u, &loggedRandom<1>);
        if (findRandom(runtime, 2))
            runtime.registerFunction(0x153150u, &loggedRandom<2>);
        if (findRandom(runtime, 3))
            runtime.registerFunction(0x153a60u, &loggedRandom<3>);
        if (findRandom(runtime, 4))
            runtime.registerFunction(0x153338u, &loggedRandom<4>);
        if (findRandom(runtime, 5))
            runtime.registerFunction(0x1533d0u, &loggedRandom<5>);
        if (findRandom(runtime, 6))
            runtime.registerFunction(0x1534d0u, &loggedRandom<6>);
        if (findRandom(runtime, 7))
            runtime.registerFunction(0x153728u, &loggedRandom<7>);
        if (findRandom(runtime, 8))
            runtime.registerFunction(0x153760u, &loggedRandom<8>);
        if (findRandom(runtime, 9))
            runtime.registerFunction(0x153988u, &loggedRandom<9>);
        if (findRandom(runtime, 10))
            runtime.registerFunction(0x153ba0u, &loggedRandom<10>);
        if (findRandom(runtime, 11))
            runtime.registerFunction(0x153c70u, &loggedRandom<11>);
    }

    namespace
    {
        // The bench (tools/bench, PS2X_SKIP=<address>[,...], "skip" lines of its state.txt): a game function made to
        // return at once, in the port as in PCSX2 (a patch there), during the bench's runs only. 0x153ef0, called by
        // the game's wait loops (0x12e7f0, 0x12ec68, 0x219698), stirs every random generator as many times as the
        // machine's speed allows and reseeds the twister from rand() at each new frame: the draws after it differed
        // between the port and PCSX2 (13/12: the CPU's fight went another way). Its result is not read by its callers.
        void skippedFunction(uint8_t *, R5900Context *ctx, PS2Runtime *) { ctx->pc = getRegU32(ctx, 31); }

        bool skipListed(const char *list, uint32_t address)
        {
            for (const char *p = list; *p;)
            {
                char *end = nullptr;
                const unsigned long value = std::strtoul(p, &end, 16);
                if (end == p)
                    return false;
                if (value == address)
                    return true;
                p = *end == ',' ? end + 1 : end;
            }
            return false;
        }
    }

    void installSkip(Registry &runtime)
    {
        const char *list = std::getenv("PS2X_SKIP");
        if (!list)
            return;
        if (skipListed(list, 0x153ef0u))
        {
            runtime.registerFunction(0x153ef0u, &skippedFunction);
            std::fprintf(stderr, "[bench] skip 0x153ef0\n");
        }
    }

    void install(Registry &runtime)
    {
        runtime.registerFunction(addr::FileRequest, &fileRequest);
        runtime.registerFunction(addr::CdRead, &cdRead);
        runtime.registerFunction(addr::Copy, &copy);
    }
    DiscTotals discTotals() { return DiscTotals{g_reads.load(), g_sectors.load(), g_failed.load()}; }
}
