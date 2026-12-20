/* Soulcalibur III Recomp plugins: a native library (.dll on Windows, .so on Linux) in the plugins folder next to the
 * game's executable, loaded when the game window starts, after the port's own overrides are installed. It exports
 *
 *     SC3_PLUGIN_EXPORT int sc3_plugin_start(const sc3_host *host);
 *
 * and returns 0 to keep what it registered. Everything it may do goes through `host`, valid for the whole run. Plain C, no BozoEngine
 * header needed. docs/PLUGINS.md describes each entry, its thread and when it is called.
 *
 * Callbacks run on the game's thread (overrides, text, frame end) or on the window's thread (events, focus, pads); a
 * plugin that shares data between them locks it. Pointers handed to a callback are valid only during that call. */
#ifndef SC3_PLUGIN_H
#define SC3_PLUGIN_H

#include <stddef.h>
#include <stdint.h>

#define SC3_PLUGIN_ABI 1

#ifdef _WIN32
#define SC3_PLUGIN_EXPORT __declspec(dllexport)
#else
#define SC3_PLUGIN_EXPORT __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* A guest call in progress: the game's memory, the calling thread's registers and the runtime. Only the calls the
 * host hands a wrapper or a frame listener may be passed back to it. */
typedef struct sc3_call
{
    uint8_t *rdram;
    void *context;
    void *runtime;
} sc3_call;

/* An override wrapped by a plugin. host->call_original(call) runs what was at the address before (the port's override
 * or the game's code); a wrapper that never calls it returns to the caller like a function with no result set.
 * call_original does nothing on a frame listener's call. */
typedef void (*sc3_wrapper)(sc3_call *call, void *user);

/* A piece of text the game draws, formatted (markup applied, %s filled in), in the disc's own encoding, with where its
 * first glyph goes on the 640 x 448 screen. */
typedef void (*sc3_text_listener)(const char *text, size_t length, float x, float y, void *user);

/* A game frame handed to the renderer (FrameKick): the place to call one of the game's functions (host->call_game). */
typedef void (*sc3_frame_listener)(sc3_call *call, void *user);

/* What the engine's own keys and windows did, on the window's thread except "notice", which comes from whichever
 * thread showed it (often the game's). kind: "notice" (a line the window shows, text that line), "settings"
 * ("open" / "closed"), "overlay" (F3: "on" / "off"), "window" (the window mode), "speed", "pause" ("on" / "off"),
 * "frame-advance", "capture", "screenshot". New kinds may be added; ignore the ones you do not know. */
typedef void (*sc3_event_listener)(const char *kind, const char *text, void *user);

/* The settings window's (F2) control with the keyboard or controller focus, reported when it or its value changes. */
typedef struct sc3_focus
{
    const char *section;
    const char *heading;
    const char *label;
    const char *value;
    const char *part; /* "switch", "choice", "previous", "next", "button", "key", "slider", "radio", ... */
    const char *description;
} sc3_focus;
typedef void (*sc3_focus_listener)(const sc3_focus *focus, void *user);

/* A player's pad as the game will read it, which the filter may change. buttons: the PS2's bits, 1 pressed (0x0001
 * SELECT, 0x0002 L3, 0x0004 R3, 0x0008 START, 0x0010 up, 0x0020 right, 0x0040 down, 0x0080 left, 0x0100 L2, 0x0200 R2,
 * 0x0400 L1, 0x0800 R1, 0x1000 triangle, 0x2000 circle, 0x4000 cross, 0x8000 square); sticks 0-255, 128 centred;
 * pressures 0-255 in the order right, left, up, down, triangle, circle, cross, square, L1, L2, R1, R2. */
typedef struct sc3_pad
{
    uint16_t buttons;
    uint8_t rx, ry, lx, ly;
    uint8_t pressure[12];
} sc3_pad;
typedef void (*sc3_pad_filter)(int player, sc3_pad *pad, void *user);

typedef struct sc3_host
{
    uint32_t abi;  /* SC3_PLUGIN_ABI of the game; later versions only add fields at the end */
    uint32_t size; /* sizeof(sc3_host) of the game */
    const char *version; /* SoulCaliburIII_Recomp's version ("0.6.0") */
    const char *title;   /* the disc's title, as the port names it */
    const char *boot;    /* the disc's executable ("SLUS_212.16", "SCES_533.12", ...) */

    /* The game's 32 MB of memory, little-endian (also call->rdram): null until the game first runs, then the same
     * pointer for the whole run. */
    uint8_t *(*memory)(void);
    uint32_t memory_size;

    void (*log)(const char *line); /* a line in the game's log, after "[sc3:plugin] " */

    /* Wrap the function at a guest address the port already overrides (the build's sc3_overrides.txt lists them):
     * every call of it reaches `wrapper` instead. Only from sc3_plugin_start. 0 when done; -1 when the port does not
     * override that address (the game's code calls other functions directly) or the 64 wrappers are all used. */
    int (*wrap)(uint32_t address, sc3_wrapper wrapper, void *user);
    void (*call_original)(sc3_call *call);

    /* The calling thread's registers: general ones by number (4 a0 ... 7 a3, 2 v0, 29 sp, 31 ra), the low 32 bits;
     * floating-point ones f0-f31. */
    uint32_t (*reg)(const sc3_call *call, int number);
    void (*set_reg)(sc3_call *call, int number, uint32_t value);
    float (*freg)(const sc3_call *call, int number);
    void (*set_freg)(sc3_call *call, int number, float value);

    /* Run the game's function at `address` to its return with up to four arguments (a0-a3) from inside a wrapper or a
     * frame listener; the caller's registers come back unchanged. 0 when it ran (its v0 in *result if not null). */
    int (*call_game)(sc3_call *call, uint32_t address, const uint32_t *args, int count, uint32_t *result);

    /* Listeners, from sc3_plugin_start only; each may be added several times, called in the order added. */
    void (*on_text)(sc3_text_listener listener, void *user);
    void (*on_frame)(sc3_frame_listener listener, void *user);
    void (*on_event)(sc3_event_listener listener, void *user);
    void (*on_focus)(sc3_focus_listener listener, void *user);
    void (*on_pad)(sc3_pad_filter filter, void *user);
} sc3_host;

typedef int (*sc3_plugin_start_fn)(const sc3_host *host);

/* The plugin's entry: 0 keeps what it registered; any other value drops it all (its wraps and listeners). */
SC3_PLUGIN_EXPORT int sc3_plugin_start(const sc3_host *host);

#ifdef __cplusplus
}
#endif

#endif
