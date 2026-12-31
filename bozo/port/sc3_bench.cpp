// The comparison bench's options (tools/bench of the engine's fork), off without their variables: the game's random
// calls logged (PS2X_RANDOM_LOG) and game functions made to return at once (PS2X_SKIP). Plain addresses of the PAL
// disc: the bench runs that build (sc3_overrides_list.py lists this file's registrations with sc3_rae.cpp's).
#include "bozo/port.h"
#include "sc3_draw.h"

#include <cstdio>
#include <cstdlib>
#include <iterator>

namespace sc3::bench
{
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

    namespace
    {
        // The bench (tools/bench, PS2X_SEED_LOG=<address>, "seed" lines of its state.txt): the first argument of the
        // game's seeding function at its first call, in the log ("[bench] seed <address> a0 <value>"). 26/12: the game
        // seeds its random state once at the boot from the CPU's performance counters and timer 3 (0x12d5dc-0x12d604,
        // then 0x154208), a time the port cannot share with PCSX2 (no BIOS before the game); the bench gives PCSX2 the
        // port's value there (a patch of the instruction making it), the recording's own seed on both sides.
        RecompiledFunction g_seedInner = nullptr;
        uint32_t g_seedAddress = 0;
        bool g_seedLogged = false;

        void loggedSeed(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            if (!g_seedLogged)
            {
                g_seedLogged = true;
                // (31/12) the recording's seed given by the bench (made in PCSX2: PCSX2's own, through the engine's
                // givenArgument), set before the game's own is logged: the same random state on both sides
                if (const auto given = bozo::port::givenArgument(g_seedAddress))
                {
                    std::fprintf(stderr, "[bench] seed %#x given %#x (the game's own %#x)\n", g_seedAddress, *given,
                                 getRegU32(ctx, 4));
                    setRegU32(ctx, 4, *given);
                }
                std::fprintf(stderr, "[bench] seed %#x a0 %#x\n", g_seedAddress, getRegU32(ctx, 4));
            }
            g_seedInner(rdram, ctx, runtime);
        }
    }

    void installSeedLog(Registry &runtime)
    {
        const char *text = std::getenv("PS2X_SEED_LOG");
        if (!text)
            return;
        g_seedAddress = static_cast<uint32_t>(std::strtoul(text, nullptr, 16));
        RecompiledFunction inner = runtime.find(g_seedAddress);
        if (!inner)
            for (size_t k = 0; k < sc3_function_count; ++k)
                if (sc3_function_table[k].address == g_seedAddress)
                    inner = sc3_function_table[k].function;
        if (!inner)
        {
            std::fprintf(stderr, "[bench] seed %#x: no such function\n", g_seedAddress);
            return;
        }
        g_seedInner = inner;
        // a plain address for the build's list of overrides (sc3_overrides_list.py): the game's one seeding function
        if (g_seedAddress == 0x154208u)
            runtime.registerFunction(0x154208u, &loggedSeed);
        else
            std::fprintf(stderr, "[bench] seed %#x: not the game's seeding function (0x154208)\n", g_seedAddress);
    }

    void install(Registry &runtime)
    {
        installRandomLog(runtime);
        installSkip(runtime);
        installSeedLog(runtime);
    }
}
