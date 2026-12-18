// The plugins' host (sc3_plugin.h for the plugins themselves): the libraries in the plugins folder loaded at the end of
// the port's install, when the window enabled them (sc3_window.cpp; never in a headless or checked run).
#pragma once

#include "sc3_plugin.h"

#include <cstddef>
#include <cstdint>
#include <filesystem>

struct R5900Context;
struct Runtime;

namespace bozo::port
{
    class Registry;
}

namespace sc3::plugins
{
    // What only the window knows: where its events, focus and pads are observed (bozo/app/observe.h).
    struct WindowHooks
    {
        void (*onEvent)(sc3_event_listener listener, void *user) = nullptr;
        void (*onFocus)(sc3_focus_listener listener, void *user) = nullptr;
        void (*onPad)(sc3_pad_filter filter, void *user) = nullptr;
    };

    void enable(const std::filesystem::path &folder, const WindowHooks &hooks);
    void install(bozo::port::Registry &registry);
    bool wantsText();
    void text(const char *text, size_t length, float x, float y);
    void frameEnd(uint8_t *rdram, R5900Context *ctx, Runtime *runtime);
}
