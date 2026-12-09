// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The Bozos (boubou666 and Arzaroth). MIT licence (see LICENSE at the repository root).
//
// A port's sound trace (a test): while on, the sound driver's commands and the mixer's voices (keyed on, off, ended,
// the input started and stopped) noted in memory with the time they happened, written out only when asked (flush), so
// that noting them costs a game next to nothing. Off, each note is one test of a flag.
#pragma once

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <mutex>
#include <string>
#include <vector>

namespace bozo::audio::trace
{
    struct Entry
    {
        double seconds;
        char text[120];
    };

    inline std::atomic<bool> g_on{false};
    inline std::mutex g_mutex;
    inline std::vector<Entry> g_entries;
    inline std::chrono::steady_clock::time_point g_since;

    inline bool on() { return g_on.load(std::memory_order_relaxed); }

    // Starts a trace (time 0 now), the entries before it dropped.
    inline void start()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_entries.clear();
        g_entries.reserve(65536);
        g_since = std::chrono::steady_clock::now();
        g_on.store(true, std::memory_order_relaxed);
    }

    inline void stop() { g_on.store(false, std::memory_order_relaxed); }

    inline void note(const char *format, ...)
    {
        if (!on())
            return;
        Entry e;
        va_list args;
        va_start(args, format);
        std::vsnprintf(e.text, sizeof(e.text), format, args);
        va_end(args);
        std::lock_guard<std::mutex> lock(g_mutex);
        e.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - g_since).count();
        if (g_entries.size() < 400000u)
            g_entries.push_back(e);
    }

    // The entries so far as text, each line `prefix` then the time then the text; then none kept.
    inline std::string take(const char *prefix)
    {
        std::vector<Entry> entries;
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            entries.swap(g_entries);
        }
        std::string text;
        text.reserve(entries.size() * 64u);
        char line[192];
        for (const Entry &e : entries)
        {
            const int n = std::snprintf(line, sizeof(line), "%s %8.3f %s\n", prefix, e.seconds, e.text);
            if (n > 0)
                text.append(line, std::min<size_t>(static_cast<size_t>(n), sizeof(line) - 1u));
        }
        return text;
    }

    // The same written to `out` in one write (stderr is unbuffered: a write per line took a minute for a long fight).
    inline void flush(std::FILE *out, const char *prefix)
    {
        const std::string text = take(prefix);
        std::fwrite(text.data(), 1, text.size(), out);
        std::fflush(out);
    }
}
