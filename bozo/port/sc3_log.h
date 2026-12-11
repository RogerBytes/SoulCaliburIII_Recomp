// The port's frequent log lines (the measures, the fonts' draw list) written by a thread of their own at a low priority:
// the game's thread only formats them. Written at once with fprintf, each line was a write into the log's pipe (a round
// trip to the system, slower under Wine), and the measures' own lines slowed the frames they measured (09/12: the mode
// menu's cursor held, a line each slow frame, more frames came out slow, the sound crackled).
#pragma once

#include <cstddef>

namespace sc3::log
{
    // As fprintf(stderr, ...): the line queued (in order), written soon after.
#if defined(__GNUC__)
    __attribute__((format(printf, 1, 2)))
#endif
    void printf(const char *format, ...);
    // A text already made (several lines at once: a fight's trace), queued as it is.
    void text(const char *data, size_t size);
    // Waits (a second at most) until every line given is written out: before the program ends (also at exit).
    void flush();
}
