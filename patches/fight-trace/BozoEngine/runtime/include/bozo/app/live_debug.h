// SPDX-License-Identifier: MIT
// The measures a port's settings window turns on and off while the game runs (Soulcalibur III's Debug tab, F2). Each
// is -1 until the window sets it: the environment's variable then decides, read once (the launchers': Bench.bat...);
// 0 off, 1 on. Off, a measure costs the test of its flag (an atomic load, a few nanoseconds a frame).
#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstdarg>
#include <cstddef>
#include <cstdio>

namespace bozo::app::debug
{
    inline std::atomic<int> frameStats{-1}; // PS2X_FRAME_STATS: the frame pacer's [frame] lines
    inline std::atomic<int> latency{-1};    // BOZO_LATENCY: [latency], the pad's read to the frame's end
    inline std::atomic<int> audioStats{-1}; // SC3_AUDIO_STATS (AudioOptions::stats): the sound queue's [audio] lines
    inline std::atomic<int> measures{-1};   // a port's own (Soulcalibur III: the screens, the fights, the slow frames)

    // Where the measures' lines go: a port's own writer (Soulcalibur III: its log's thread, which writes them out of the
    // game's way) once it sets one, stderr until then. A line written straight to stderr from the game's thread every
    // 2 s cost that frame about 17 ms under Wine (a frame of 30 to 35 ms every 2 s, 10/12): the measures slowed down
    // what they measured.
    inline std::atomic<void (*)(const char *, size_t)> sink{nullptr};

    inline void print(const char *format, ...)
    {
        char line[1024];
        va_list args;
        va_start(args, format);
        const int size = std::vsnprintf(line, sizeof(line), format, args);
        va_end(args);
        if (size <= 0)
            return;
        const size_t length = static_cast<size_t>(size) < sizeof(line) ? static_cast<size_t>(size) : sizeof(line) - 1u;
        if (void (*to)(const char *, size_t) = sink.load(std::memory_order_acquire))
            to(line, length);
        else
            std::fwrite(line, 1, length, stderr);
    }

    // The press to picture latency (with the measures, as [latency]): a button pressed (the window's event, at the
    // event's own time) -> the game's first pad read that sees it (the frame it builds) -> that frame done -> the first
    // present of its picture. One press followed at a time; steady-clock nanoseconds.
    inline std::atomic<int64_t> pressNs{0};
    inline std::atomic<uint64_t> pressFrame{0}; // the game frame that read it; 0: not read yet
    inline std::atomic<int64_t> pressReadNs{0}, pressDoneNs{0};
    // Low latency pacing (on unless BOZO_LOW_LATENCY=0 or a game's settings turn it off): a game moves its frames' schedule
    // so that each picture is done just before the screen's refresh instead of waiting for it. The window, after
    // presenting a new picture, notes how long it took from the picture's arrival to the present's end (presentLagNs, -1
    // when none since the game last read it).
    inline std::atomic<int> lowLatency{-1};
    inline std::atomic<int64_t> presentLagNs{-1};
    inline bool lowLatencyOn()
    {
        static const bool fromEnvironment = [] {
            const char *e = std::getenv("BOZO_LOW_LATENCY");
            return !(e && *e == '0');
        }();
        const int value = lowLatency.load(std::memory_order_relaxed);
        return value < 0 ? fromEnvironment : value != 0;
    }

    inline int64_t nowNs()
    {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    // The flag's choice, or the environment's (`fromEnvironment`, read once by the caller) when unset.
    inline bool on(const std::atomic<int> &flag, bool fromEnvironment)
    {
        const int value = flag.load(std::memory_order_relaxed);
        return value < 0 ? fromEnvironment : value != 0;
    }

    // [latency]'s flag: the settings window's choice, else BOZO_LATENCY.
    inline bool latencyOn()
    {
        static const bool fromEnvironment = [] {
            const char *e = std::getenv("BOZO_LATENCY");
            return e && *e && *e != '0';
        }();
        return on(latency, fromEnvironment);
    }
}
