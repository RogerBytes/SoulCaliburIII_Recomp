/* A Soulcalibur III Recomp plugin: logs the text the game draws, the engine's events and the settings window's focus,
 * and keeps SELECT held with L1 for itself (a mod's own menu) so the game never sees that combination.
 *
 *   Linux:   cc -std=c99 -shared -fPIC -I ../../bozo/port sc3_example_plugin.c -o sc3_example_plugin.so
 *   Windows: gcc -std=c99 -shared -I ../../bozo/port sc3_example_plugin.c -o sc3_example_plugin.dll
 *
 * then put the library in the plugins folder next to sc3.exe (game/plugins/). */
#include "sc3_plugin.h"

#include <stdio.h>

static const sc3_host *g_host;

static void text(const char *piece, size_t length, float x, float y, void *user)
{
    char line[320];
    (void)user;
    snprintf(line, sizeof line, "text at %.0f,%.0f: %.*s", x, y, (int)(length > 256 ? 256 : length), piece);
    g_host->log(line);
}

static void event(const char *kind, const char *text, void *user)
{
    char line[320];
    (void)user;
    snprintf(line, sizeof line, "event %s: %s", kind, text);
    g_host->log(line);
}

static void focus(const sc3_focus *focus, void *user)
{
    char line[512];
    (void)user;
    snprintf(line, sizeof line, "focus %s > %s: %s (%s) %s", focus->section, focus->label, focus->value, focus->part,
             focus->description);
    g_host->log(line);
}

static void pad(int player, sc3_pad *pad, void *user)
{
    const uint16_t select = 0x0001u, l1 = 0x0400u;
    (void)user;
    if (player == 0 && (pad->buttons & (select | l1)) == (select | l1))
        pad->buttons &= (uint16_t)~(select | l1);
}

SC3_PLUGIN_EXPORT int sc3_plugin_start(const sc3_host *host)
{
    if (host->abi < SC3_PLUGIN_ABI)
        return 1;
    g_host = host;
    host->on_text(text, NULL);
    host->on_event(event, NULL);
    host->on_focus(focus, NULL);
    host->on_pad(pad, NULL);
    host->log("example plugin started");
    return 0;
}
