#include "sc3_plugins.h"

#include "sc3_draw.h"
#include "sc3_port.h"

#include "bozo/port.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#ifndef SC3_VERSION
#define SC3_VERSION "dev"
#endif

namespace sc3::plugins
{
    namespace
    {
        constexpr size_t kWraps = 64;
        constexpr uint32_t kRamSize = 32u * 1024u * 1024u;

        struct Wrap
        {
            sc3_wrapper wrapper = nullptr;
            void *user = nullptr;
            RecompiledFunction original = nullptr;
        };

        struct Call
        {
            sc3_call call;
            const Wrap *wrap;
            bool originalRan;
        };

        template <typename Listener>
        using Listeners = std::vector<std::pair<Listener, void *>>;

        struct State
        {
            bool enabled = false, starting = false;
            std::filesystem::path folder;
            WindowHooks window;
            bozo::port::Registry *registry = nullptr;
            std::array<Wrap, kWraps> wraps;
            size_t wrapCount = 0;
            Listeners<sc3_text_listener> text;
            Listeners<sc3_frame_listener> frame;
            std::atomic<uint8_t *> rdram{nullptr};
        };

        State g_state;

        void seen(uint8_t *rdram)
        {
            if (!g_state.rdram.load(std::memory_order_relaxed))
                g_state.rdram.store(rdram, std::memory_order_release);
        }

        R5900Context *context(const sc3_call *call) { return static_cast<R5900Context *>(call->context); }

        template <size_t I>
        void trampoline(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            seen(rdram);
            const Wrap &wrap = g_state.wraps[I];
            Call call{{rdram, ctx, runtime}, &wrap, false};
            wrap.wrapper(&call.call, wrap.user);
            if (!call.originalRan)
                ctx->pc = getRegU32(ctx, 31);
        }

        template <size_t... I>
        constexpr std::array<RecompiledFunction, sizeof...(I)> trampolines(std::index_sequence<I...>)
        {
            return {&trampoline<I>...};
        }

        constexpr std::array<RecompiledFunction, kWraps> kTrampolines = trampolines(std::make_index_sequence<kWraps>{});

        RecompiledFunction current(uint32_t address)
        {
            if (g_state.registry)
                if (RecompiledFunction fn = g_state.registry->find(address))
                    return fn;
            return guestFunction(address);
        }

        // ---- The host's entries ----------------------------------------------------------------------------------------
        uint8_t *memory() { return g_state.rdram.load(std::memory_order_acquire); }

        void log(const char *line)
        {
            std::fprintf(stderr, "[sc3:plugin] %s\n", line ? line : "");
        }

        int wrap(uint32_t address, sc3_wrapper wrapper, void *user)
        {
            State &s = g_state;
            if (!s.starting || !s.registry || !wrapper || s.wrapCount == kWraps)
                return -1;
            const RecompiledFunction original = s.registry->find(address);
            if (!original)
                return -1;
            s.wraps[s.wrapCount] = {wrapper, user, original};
            s.registry->registerFunction(address, kTrampolines[s.wrapCount]); // bozo:rewrap
            ++s.wrapCount;
            return 0;
        }

        void callOriginal(sc3_call *call)
        {
            Call *own = reinterpret_cast<Call *>(call);
            own->originalRan = true;
            own->wrap->original(call->rdram, context(call), static_cast<Runtime *>(call->runtime));
        }

        uint32_t reg(const sc3_call *call, int number)
        {
            return number > 0 && number < 32 ? getRegU32(context(call), number) : 0u;
        }

        void setReg(sc3_call *call, int number, uint32_t value)
        {
            if (number > 0 && number < 32)
                setRegU32(context(call), number, value);
        }

        float freg(const sc3_call *call, int number) { return number >= 0 && number < 32 ? context(call)->f[number] : 0.0f; }

        void setFreg(sc3_call *call, int number, float value)
        {
            if (number >= 0 && number < 32)
                context(call)->f[number] = value;
        }

        int callGame(sc3_call *call, uint32_t address, const uint32_t *args, int count, uint32_t *result)
        {
            if (count < 0 || count > 4 || (count > 0 && !args))
                return -1;
            const RecompiledFunction fn = current(address);
            if (!fn)
                return -1;
            R5900Context *ctx = context(call);
            decltype(ctx->r) gprs;
            decltype(ctx->f) fprs;
            std::memcpy(&gprs, &ctx->r, sizeof(gprs));
            std::memcpy(&fprs, &ctx->f, sizeof(fprs));
            const uint32_t pc = ctx->pc;
            setRegU32(ctx, 29, (getRegU32(ctx, 29) - 0x400u) & ~0xFu);
            for (int i = 0; i < count; ++i)
                setRegU32(ctx, 4 + i, args[i]);
            setRegU32(ctx, 31, pc);
            ctx->pc = address;
            runGuest(fn, call->rdram, ctx, static_cast<Runtime *>(call->runtime));
            if (result)
                *result = getRegU32(ctx, 2);
            std::memcpy(&ctx->r, &gprs, sizeof(gprs));
            std::memcpy(&ctx->f, &fprs, sizeof(fprs));
            ctx->pc = pc;
            return 0;
        }

        void onText(sc3_text_listener listener, void *user)
        {
            if (g_state.starting && listener)
                g_state.text.push_back({listener, user});
        }

        void onFrame(sc3_frame_listener listener, void *user)
        {
            if (g_state.starting && listener)
                g_state.frame.push_back({listener, user});
        }

        void onEvent(sc3_event_listener listener, void *user)
        {
            if (g_state.starting && listener && g_state.window.onEvent)
                g_state.window.onEvent(listener, user);
        }

        void onFocus(sc3_focus_listener listener, void *user)
        {
            if (g_state.starting && listener && g_state.window.onFocus)
                g_state.window.onFocus(listener, user);
        }

        void onPad(sc3_pad_filter filter, void *user)
        {
            if (g_state.starting && filter && g_state.window.onPad)
                g_state.window.onPad(filter, user);
        }

        // ---- Loading -----------------------------------------------------------------------------------------------------
#ifdef _WIN32
        constexpr const char *kExtension = ".dll";
        sc3_plugin_start_fn open(const std::filesystem::path &path, std::string &error)
        {
            HMODULE module = LoadLibraryW(path.wstring().c_str());
            if (!module)
            {
                error = "LoadLibrary failed (error " + std::to_string(GetLastError()) + ")";
                return nullptr;
            }
            auto start = reinterpret_cast<sc3_plugin_start_fn>(reinterpret_cast<void *>(GetProcAddress(module, "sc3_plugin_start")));
            if (!start)
            {
                error = "no sc3_plugin_start";
                FreeLibrary(module);
            }
            return start;
        }
#else
        constexpr const char *kExtension = ".so";
        sc3_plugin_start_fn open(const std::filesystem::path &path, std::string &error)
        {
            void *module = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
            if (!module)
            {
                const char *why = dlerror();
                error = why ? why : "dlopen failed";
                return nullptr;
            }
            auto start = reinterpret_cast<sc3_plugin_start_fn>(dlsym(module, "sc3_plugin_start"));
            if (!start)
            {
                error = "no sc3_plugin_start";
                dlclose(module);
            }
            return start;
        }
#endif

        const sc3_host &host()
        {
            static const sc3_host h = [] {
                sc3_host x{};
                x.abi = SC3_PLUGIN_ABI;
                x.size = sizeof(sc3_host);
                x.version = SC3_VERSION;
                x.title = region::kTitle;
                x.boot = region::kBootElf;
                x.memory = &memory;
                x.memory_size = kRamSize;
                x.log = &log;
                x.wrap = &wrap;
                x.call_original = &callOriginal;
                x.reg = &reg;
                x.set_reg = &setReg;
                x.freg = &freg;
                x.set_freg = &setFreg;
                x.call_game = &callGame;
                x.on_text = &onText;
                x.on_frame = &onFrame;
                x.on_event = &onEvent;
                x.on_focus = &onFocus;
                x.on_pad = &onPad;
                return x;
            }();
            return h;
        }
    }

    void enable(const std::filesystem::path &folder, const WindowHooks &hooks)
    {
        g_state.enabled = true;
        g_state.folder = folder;
        g_state.window = hooks;
    }

    void install(bozo::port::Registry &registry)
    {
        State &s = g_state;
        if (!s.enabled)
            return;
        std::error_code error;
        if (!std::filesystem::is_directory(s.folder, error))
            return;
        std::vector<std::filesystem::path> found;
        for (const auto &entry : std::filesystem::directory_iterator(s.folder, error))
            if (entry.is_regular_file(error) && entry.path().extension() == kExtension)
                found.push_back(entry.path());
        std::sort(found.begin(), found.end());
        s.registry = &registry;
        for (const std::filesystem::path &path : found)
        {
            std::string why;
            const sc3_plugin_start_fn start = open(path, why);
            if (!start)
            {
                std::fprintf(stderr, "[sc3:plugin] %s: not loaded: %s\n", path.filename().string().c_str(), why.c_str());
                continue;
            }
            s.starting = true;
            const int result = start(&host());
            s.starting = false;
            std::fprintf(stderr, "[sc3:plugin] %s: %s\n", path.filename().string().c_str(),
                         result == 0 ? "started" : ("refused to start (" + std::to_string(result) + ")").c_str());
        }
    }

    bool wantsText() { return !g_state.text.empty(); }

    void text(const char *text, size_t length, float x, float y)
    {
        for (const auto &[listener, user] : g_state.text)
            listener(text, length, x, y, user);
    }

    void frameEnd(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
    {
        seen(rdram);
        if (g_state.frame.empty())
            return;
        sc3_call call{rdram, ctx, runtime};
        for (const auto &[listener, user] : g_state.frame)
            listener(&call, user);
    }
}
