// A stand-in for the game's plugin host (bozo/port/sc3_plugins.cpp): loads the plugin named on the command line, starts
// it with an sc3_host that records what it registers, then plays a text, an event, a focus and two pad reads to it.
#include "../bozo/port/sc3_plugin.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace
{
    std::vector<std::string> g_log;
    sc3_text_listener g_text = nullptr;
    sc3_event_listener g_event = nullptr;
    sc3_focus_listener g_focus = nullptr;
    sc3_pad_filter g_pad = nullptr;
    void *g_padUser = nullptr;

    bool contains(const char *needle)
    {
        for (const std::string &line : g_log)
            if (line.find(needle) != std::string::npos)
                return true;
        return false;
    }

    int fail(const char *what)
    {
        std::fprintf(stderr, "plugin host stub: %s\n", what);
        for (const std::string &line : g_log)
            std::fprintf(stderr, "  log: %s\n", line.c_str());
        return 1;
    }
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return fail("usage: plugin_host_stub <plugin>");
#ifdef _WIN32
    HMODULE module = LoadLibraryA(argv[1]);
    auto start = module ? reinterpret_cast<sc3_plugin_start_fn>(reinterpret_cast<void *>(GetProcAddress(module, "sc3_plugin_start"))) : nullptr;
#else
    void *module = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    auto start = module ? reinterpret_cast<sc3_plugin_start_fn>(dlsym(module, "sc3_plugin_start")) : nullptr;
#endif
    if (!start)
        return fail("no sc3_plugin_start");

    sc3_host host{};
    host.abi = SC3_PLUGIN_ABI;
    host.size = sizeof host;
    host.version = "test";
    host.log = [](const char *line) { g_log.emplace_back(line); };
    host.on_text = [](sc3_text_listener listener, void *) { g_text = listener; };
    host.on_event = [](sc3_event_listener listener, void *) { g_event = listener; };
    host.on_focus = [](sc3_focus_listener listener, void *) { g_focus = listener; };
    host.on_pad = [](sc3_pad_filter filter, void *user) { g_pad = filter, g_padUser = user; };
    if (start(&host) != 0)
        return fail("refused to start");
    if (!g_text || !g_event || !g_focus || !g_pad || !contains("example plugin started"))
        return fail("listeners not registered");

    const char piece[] = "SOUL ARENA";
    g_text(piece, std::strlen(piece), 120.0f, 64.0f, nullptr);
    g_event("settings", "open", nullptr);
    const sc3_focus focus{"Video", "Display", "Mode", "Borderless", "choice", "How the window fills the screen"};
    g_focus(&focus, nullptr);
    if (!contains("text at 120,64: SOUL ARENA") || !contains("event settings: open") || !contains("focus Video > Mode: Borderless (choice)"))
        return fail("a callback did not reach the plugin");

    sc3_pad pad{static_cast<uint16_t>(0x0001u | 0x0400u | 0x4000u), 128, 128, 128, 128, {}};
    g_pad(0, &pad, g_padUser);
    if (pad.buttons != 0x4000u)
        return fail("SELECT + L1 reached the game");
    pad.buttons = 0x0001u;
    g_pad(0, &pad, g_padUser);
    if (pad.buttons != 0x0001u)
        return fail("SELECT alone was taken");
    std::puts("plugin host stub: the example plugin works");
    return 0;
}
