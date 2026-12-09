// SPDX-License-Identifier: MIT
// The measures a port's settings window turns on and off while the game runs (Soulcalibur III's Debug tab, F2). Each
// is -1 until the window sets it: the environment's variable then decides, read once (the launchers': Banc.bat...);
// 0 off, 1 on. Off, a measure costs the test of its flag (an atomic load, a few nanoseconds a frame).
#pragma once

#include <atomic>

namespace bozo::app::debug
{
    inline std::atomic<int> frameStats{-1}; // PS2X_FRAME_STATS: the frame pacer's [frame] lines
    inline std::atomic<int> latency{-1};    // BOZO_LATENCY: [latency], the pad's read to the frame's end
    inline std::atomic<int> audioStats{-1}; // SC3_AUDIO_STATS (AudioOptions::stats): the sound queue's [audio] lines
    inline std::atomic<int> measures{-1};   // a port's own (Soulcalibur III: the screens, the fights, the slow frames)

    // The flag's choice, or the environment's (`fromEnvironment`, read once by the caller) when unset.
    inline bool on(const std::atomic<int> &flag, bool fromEnvironment)
    {
        const int value = flag.load(std::memory_order_relaxed);
        return value < 0 ? fromEnvironment : value != 0;
    }
}
