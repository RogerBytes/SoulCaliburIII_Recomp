// sc3: Soulcalibur III on BozoEngine in a window, in real time. The free host as sc3-headless runs it, on the host's
// clock, each frame presented in an SDL3 window through OpenGL 3.3 (bozo::app::runWindow). The pads: the PC's devices
// through input.ini (bozo::app::DevicePad), or the frame-keyed scripts given.
//
//   sc3 [--iso image] [--elf SLUS_212.16] [--card-dir dir] [--width w --height h] [--fullscreen] [--no-vsync]
//       [--render-scale s] [--capture-dir dir] [--capture-frames n,n,...] [--quit-after n] [--pad-script [n=]file]...
//       [--print] [--no-sound] [--audio-latency ms] [--wav file] [--save-state file --save-state-at n]
//       [--load-state file [--load-state-at n]]  F5 saves, F7 loads, F6 / Shift+F6 pick the slot
//
// The user folder is SoulCaliburIII_Recomp (PS2X_USER_DIR overrides it): input.ini, video.ini,
// the memory cards (mc0, mc1) and the logs.
#include "sc3_main.h"

#include "bozo/app/app.h"
#include "bozo/app/audio_device.h"
#include "bozo/app/determinism.h"
#include "bozo/app/device_pad.h"
#include "bozo/app/input_bindings.h"
#include "bozo/app/video_settings.h"
#include "bozo/app/window.h"
#include "bozo/audio/wav.h"
#include "bozo/ee/dispatcher.h"
#include "bozo/host/free_host.h"
#include "bozo/render/gl.h"

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <sstream>
#include <string>
#include <string_view>

#include <atomic>
#include <functional>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <chrono>
#include <new>
#include <thread>

#if defined(_WIN32)
#include <windows.h>
#include <psapi.h>
#endif

// A crash that skips the crash handler: std::terminate (an uncaught C++ exception) and abort() end the process without
// the unhandled-exception filter, no report, the log cut mid-line (seen at the end of a Tales of Souls ending). Both
// name what happened on stderr, then raise an exception the filter does catch: a report with the stack, in crashes/.
namespace
{
    [[noreturn]] void reportAndRaise()
    {
        std::fflush(stderr);
#if defined(_WIN32)
        RaiseException(0xE0530301u, EXCEPTION_NONCONTINUABLE, 0, nullptr);
#endif
        std::_Exit(3);
    }

    void onTerminate()
    {
        std::string what = "no exception";
        if (const std::exception_ptr current = std::current_exception())
        {
            try
            {
                std::rethrow_exception(current);
            }
            catch (const std::exception &e)
            {
                what = std::string("std::exception: ") + e.what();
            }
            catch (...)
            {
                what = "an exception that is no std::exception";
            }
        }
        std::fprintf(stderr, "\nsc3: std::terminate (%s)\n", what.c_str());
        reportAndRaise();
    }

    void onAbort(int)
    {
        std::fprintf(stderr, "\nsc3: abort()\n");
        reportAndRaise();
    }
}

// SC3_MEM_STATS=1 or 2 (diagnostic: the game killed for want of memory, 8.5-9 GB, during the Tales of Souls credits). Every
// C++ allocation carries a 16-byte header (its size and who made it: three return addresses); every 2 s the log gets the
// process's memory and the ten call sites holding the most, as offsets in sc3.exe (addr2line -f -C -e sc3.exe 0x140000000+offset).
namespace memstats
{
    constexpr uint32_t kBuckets = 1u << 14;
    struct Bucket
    {
        std::atomic<uint64_t> key{0};
        std::atomic<int64_t> live{0};
        std::atomic<int64_t> count{0};
        void *frames[3]{};
    };
    Bucket g_buckets[kBuckets];
    std::atomic<int64_t> g_other{0}; // before the switch, or a full table
    std::atomic<bool> g_on{false};
    // The host's skipped sound (FreeHost::leapFrames), set once the host exists: the EE clock ahead of real time.
    std::atomic<const bozo::host::FreeHost *> g_host{nullptr};

    // FreeHost::leapFrames_ (private; BozoEngine is the pinned release, not changed here): read through a member
    // pointer an explicit instantiation may name.
    template <typename Tag, typename Tag::type M>
    struct Rob
    {
        friend typename Tag::type get(Tag) { return M; }
    };
    struct LeapFrames
    {
        using type = uint64_t bozo::host::FreeHost::*;
        friend type get(LeapFrames);
    };
    template struct Rob<LeapFrames, &bozo::host::FreeHost::leapFrames_>;

    struct Header
    {
        uint64_t size;
        uint32_t bucket; // 0: g_other
        uint32_t pad;
    };
    static_assert(sizeof(Header) == 16);

    uint32_t bucketOf()
    {
#if defined(_WIN32)
        void *frames[3]{};
        const USHORT got = RtlCaptureStackBackTrace(2, 3, frames, nullptr);
        uint64_t key = 0xcbf29ce484222325ull;
        for (USHORT i = 0; i < got; ++i)
            key = (key ^ reinterpret_cast<uint64_t>(frames[i])) * 0x100000001b3ull;
        key |= 1;
        for (uint32_t probe = 0, i = static_cast<uint32_t>(key >> 20) & (kBuckets - 1); probe < 64; ++probe, i = (i + 1) & (kBuckets - 1))
        {
            if (i == 0)
                continue;
            uint64_t k = g_buckets[i].key.load(std::memory_order_acquire);
            if (k == key)
                return i;
            if (k == 0)
            {
                uint64_t expected = 0;
                if (g_buckets[i].key.compare_exchange_strong(expected, 2, std::memory_order_acq_rel))
                {
                    for (int f = 0; f < 3; ++f)
                        g_buckets[i].frames[f] = frames[f];
                    g_buckets[i].key.store(key, std::memory_order_release);
                    return i;
                }
                if (expected == key)
                    return i;
            }
        }
#endif
        return 0;
    }

    void *allocate(size_t size)
    {
        auto *h = static_cast<Header *>(std::malloc(size + sizeof(Header)));
        if (!h)
            return nullptr;
        h->size = size;
        h->bucket = g_on.load(std::memory_order_relaxed) ? bucketOf() : 0;
        if (h->bucket)
        {
            g_buckets[h->bucket].live.fetch_add(static_cast<int64_t>(size), std::memory_order_relaxed);
            g_buckets[h->bucket].count.fetch_add(1, std::memory_order_relaxed);
        }
        else
            g_other.fetch_add(static_cast<int64_t>(size), std::memory_order_relaxed);
        return h + 1;
    }

    void release(void *p)
    {
        if (!p)
            return;
        Header *h = static_cast<Header *>(p) - 1;
        if (h->bucket)
        {
            g_buckets[h->bucket].live.fetch_sub(static_cast<int64_t>(h->size), std::memory_order_relaxed);
            g_buckets[h->bucket].count.fetch_sub(1, std::memory_order_relaxed);
        }
        else
            g_other.fetch_sub(static_cast<int64_t>(h->size), std::memory_order_relaxed);
        std::free(h);
    }


    // The GL side (the driver's memory is no C++ allocation): the calls that make GPU memory, wrapped once the table is
    // loaded, counted per 2 s.
    namespace glstats
    {
        using namespace bozo::render::gl;
        Api g_real;
        std::atomic<bool> g_wrapped{false};
        std::atomic<int64_t> texCalls{0}, texBytes{0}, texLargest{0}, rbCalls{0}, rbBytes{0}, bufCalls{0}, bufBytes{0};
        std::atomic<int64_t> texLive{0}, fboLive{0}, bufLive{0}, rbLive{0};
        std::atomic<int32_t> largestW{0}, largestH{0};

        void BOZO_GL_CALL texImage(GLenum t, GLint level, GLint f, GLsizei w, GLsizei h, GLint b, GLenum fmt, GLenum type, const void *px)
        {
            const int64_t bytes = int64_t(w) * h * 4;
            texCalls.fetch_add(1);
            texBytes.fetch_add(bytes);
            if (bytes > texLargest.load())
            {
                texLargest.store(bytes);
                largestW.store(w);
                largestH.store(h);
            }
            g_real.TexImage2D(t, level, f, w, h, b, fmt, type, px);
        }
        void BOZO_GL_CALL rbStorage(GLenum t, GLenum f, GLsizei w, GLsizei h)
        {
            rbCalls.fetch_add(1);
            rbBytes.fetch_add(int64_t(w) * h * 4);
            g_real.RenderbufferStorage(t, f, w, h);
        }
        void BOZO_GL_CALL rbStorageMs(GLenum t, GLsizei n, GLenum f, GLsizei w, GLsizei h)
        {
            rbCalls.fetch_add(1);
            rbBytes.fetch_add(int64_t(w) * h * 4 * n);
            g_real.RenderbufferStorageMultisample(t, n, f, w, h);
        }
        void BOZO_GL_CALL bufferData(GLenum t, GLsizeiptr size, const void *data, GLenum usage)
        {
            bufCalls.fetch_add(1);
            bufBytes.fetch_add(static_cast<int64_t>(size));
            g_real.BufferData(t, size, data, usage);
        }
        void BOZO_GL_CALL genTextures(GLsizei n, GLuint *ids) { texLive.fetch_add(n); g_real.GenTextures(n, ids); }
        void BOZO_GL_CALL deleteTextures(GLsizei n, const GLuint *ids) { texLive.fetch_sub(n); g_real.DeleteTextures(n, ids); }
        void BOZO_GL_CALL genFramebuffers(GLsizei n, GLuint *ids) { fboLive.fetch_add(n); g_real.GenFramebuffers(n, ids); }
        void BOZO_GL_CALL deleteFramebuffers(GLsizei n, const GLuint *ids) { fboLive.fetch_sub(n); g_real.DeleteFramebuffers(n, ids); }
        void BOZO_GL_CALL genBuffers(GLsizei n, GLuint *ids) { bufLive.fetch_add(n); g_real.GenBuffers(n, ids); }
        void BOZO_GL_CALL deleteBuffers(GLsizei n, const GLuint *ids) { bufLive.fetch_sub(n); g_real.DeleteBuffers(n, ids); }
        void BOZO_GL_CALL genRenderbuffers(GLsizei n, GLuint *ids) { rbLive.fetch_add(n); g_real.GenRenderbuffers(n, ids); }
        void BOZO_GL_CALL deleteRenderbuffers(GLsizei n, const GLuint *ids) { rbLive.fetch_sub(n); g_real.DeleteRenderbuffers(n, ids); }

        // From the stats thread: once the table is loaded, its pointers swapped for the counting ones.
        void wrap()
        {
            if (g_wrapped.load() || !loaded())
                return;
            Api &api = const_cast<Api &>(bozo::render::gl::api());
            g_real = api;
            api.TexImage2D = texImage;
            api.RenderbufferStorage = rbStorage;
            api.RenderbufferStorageMultisample = rbStorageMs;
            api.BufferData = bufferData;
            api.GenTextures = genTextures;
            api.DeleteTextures = deleteTextures;
            api.GenFramebuffers = genFramebuffers;
            api.DeleteFramebuffers = deleteFramebuffers;
            api.GenBuffers = genBuffers;
            api.DeleteBuffers = deleteBuffers;
            api.GenRenderbuffers = genRenderbuffers;
            api.DeleteRenderbuffers = deleteRenderbuffers;
            g_wrapped.store(true);
        }

        std::string line()
        {
            char buf[400];
            std::snprintf(buf, sizeof buf,
                          "[sc3:mem] GL (2 s): textures %lld made (%lld MB, largest %dx%d), renderbuffers %lld (%lld MB), buffers %lld (%lld MB); "
                          "alive since wrapped: textures %+lld, framebuffers %+lld, renderbuffers %+lld, buffers %+lld\n",
                          static_cast<long long>(texCalls.exchange(0)), static_cast<long long>(texBytes.exchange(0) >> 20),
                          largestW.exchange(0), largestH.exchange(0), static_cast<long long>(rbCalls.exchange(0)),
                          static_cast<long long>(rbBytes.exchange(0) >> 20), static_cast<long long>(bufCalls.exchange(0)),
                          static_cast<long long>(bufBytes.exchange(0) >> 20), static_cast<long long>(texLive.load()),
                          static_cast<long long>(fboLive.load()), static_cast<long long>(rbLive.load()), static_cast<long long>(bufLive.load()));
            texLargest.store(0);
            return g_wrapped.load() ? std::string(buf) : std::string();
        }
    }

    void start()
    {
        const char *v = std::getenv("SC3_MEM_STATS");
        if (!v || !*v || *v == '0')
            return;
        // 2: each allocation's call site too (its stack taken at every allocation: the game far slower, and once
        // stopped by the watchdog at its first fight); 1: the totals, OpenGL and the clock only.
        g_on.store(*v == '2');
        std::thread([] {
#if defined(_WIN32)
            const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
#else
            const uintptr_t base = 0;
#endif
            for (;;)
            {
                std::this_thread::sleep_for(std::chrono::seconds(2));
                glstats::wrap();
                uint64_t privateMb = 0, workingMb = 0;
#if defined(_WIN32)
                using Query = BOOL(WINAPI *)(HANDLE, PROCESS_MEMORY_COUNTERS *, DWORD);
                static const Query query = reinterpret_cast<Query>(
                    reinterpret_cast<void *>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "K32GetProcessMemoryInfo")));
                PROCESS_MEMORY_COUNTERS_EX pmc{};
                if (query && query(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS *>(&pmc), sizeof(pmc)))
                {
                    privateMb = pmc.PrivateUsage >> 20;
                    workingMb = pmc.WorkingSetSize >> 20;
                }
#endif
                int64_t tracked = 0;
                uint32_t top[10]{};
                for (uint32_t i = 1; i < kBuckets; ++i)
                {
                    const int64_t live = g_buckets[i].live.load(std::memory_order_relaxed);
                    if (live <= 0)
                        continue;
                    tracked += live;
                    for (int t = 0; t < 10; ++t)
                        if (!top[t] || live > g_buckets[top[t]].live.load(std::memory_order_relaxed))
                        {
                            for (int u = 9; u > t; --u)
                                top[u] = top[u - 1];
                            top[t] = i;
                            break;
                        }
                }
                std::string line = "[sc3:mem] private " + std::to_string(privateMb) + " MB, working set " + std::to_string(workingMb) +
                                   " MB; C++ new: " + std::to_string(tracked >> 20) + " MB by call site, " +
                                   std::to_string(g_other.load() >> 20) + " MB from startup\n";
                for (int t = 0; t < 10 && top[t]; ++t)
                {
                    const Bucket &b = g_buckets[top[t]];
                    char buf[200];
                    std::snprintf(buf, sizeof buf, "[sc3:mem]   %6lld MB in %lld blocks at +%#llx +%#llx +%#llx\n",
                                  static_cast<long long>(b.live.load() >> 20), static_cast<long long>(b.count.load()),
                                  static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(b.frames[0]) - base),
                                  static_cast<unsigned long long>(b.frames[1] ? reinterpret_cast<uintptr_t>(b.frames[1]) - base : 0),
                                  static_cast<unsigned long long>(b.frames[2] ? reinterpret_cast<uintptr_t>(b.frames[2]) - base : 0));
                    line += buf;
                }
                line += glstats::line();
                if (const bozo::host::FreeHost *host = g_host.load())
                {
                    static uint64_t last = 0;
                    const uint64_t leaps = host->*get(LeapFrames{});
                    char buf[160];
                    std::snprintf(buf, sizeof buf, "[sc3:mem] sound skipped (EE clock ahead of real time): %.0f ms in 2 s, %.1f s in all\n",
                                  (leaps - last) / 48.0, leaps / 48000.0);
                    last = leaps;
                    line += buf;
                }
                std::fputs(line.c_str(), stderr);
                std::fflush(stderr);
            }
        }).detach();
    }
}

// SC3_PROFILE=1 (diagnostic: scenes where the game's thread takes 25-30 ms a frame, the game then slower than 60 frames/s):
// the thread running the game sampled every millisecond (its address, and the code addresses on its stack's top 8 KB), every 10 s the most seen
// in the log as offsets in sc3.exe ("self": where it was, "in": the functions it was inside), for nm to name.
namespace profile
{
#if defined(_WIN32)
    HANDLE g_thread = nullptr;
    std::atomic<bool> g_on{false};
    constexpr int kDepth = 48;

    // SC3_PROFILE=1: the game's thread; SC3_PROFILE=window: the window's (the presents, the textures sent to the GPU).
    void begin(bool window)
    {
        const char *v = std::getenv("SC3_PROFILE");
        if (!v || !*v || *v == '0' || (std::string_view(v) == "window") != window)
            return;
        g_thread = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, GetCurrentThreadId());
        if (!g_thread)
            return;
        g_on.store(true);
        std::thread([] {
            using Proc = UINT(WINAPI *)(UINT);
            if (const auto period = reinterpret_cast<Proc>(reinterpret_cast<void *>(GetProcAddress(LoadLibraryW(L"winmm.dll"), "timeBeginPeriod"))))
                period(1);
            const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
            std::unordered_map<uintptr_t, uint32_t> self, in;
            uint64_t samples = 0;
            auto last = std::chrono::steady_clock::now();
            DWORD64 frames[kDepth];
            static DWORD64 stack[1024]; // 8 KB
            const auto *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(base);
            const auto *nt = reinterpret_cast<const IMAGE_NT_HEADERS *>(base + dos->e_lfanew);
            const DWORD64 textBegin = base + nt->OptionalHeader.BaseOfCode;
            const DWORD64 textEnd = textBegin + nt->OptionalHeader.SizeOfCode;
            for (;;)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                // Suspended: only its registers and a copy of its stack's top taken (no unwinding there, whose
                // lookups take locks the game's thread may hold: the game froze, then this thread faulted in ntdll).
                if (SuspendThread(g_thread) == static_cast<DWORD>(-1))
                    break;
                CONTEXT c{};
                c.ContextFlags = CONTEXT_CONTROL;
                const bool have = GetThreadContext(g_thread, &c) != 0;
                SIZE_T copied = 0;
                if (have)
                    ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<LPCVOID>(c.Rsp), stack, sizeof stack, &copied);
                ResumeThread(g_thread);
                if (!have)
                    continue;
                ++samples;
                ++self[c.Rip];
                // "in": every word of the stack's top that points into sc3.exe's code (return addresses, and now and
                // then a stale one), each counted once a sample.
                int got = 0;
                frames[got++] = c.Rip;
                for (size_t i = 0; i < copied / 8 && got < kDepth; ++i)
                {
                    const DWORD64 v = stack[i];
                    if (v < textBegin || v >= textEnd)
                        continue;
                    bool seen = false;
                    for (int j = 0; j < got; ++j)
                        seen |= frames[j] == v;
                    if (!seen)
                        frames[got++] = v;
                }
                for (int i = 0; i < got; ++i)
                    ++in[frames[i]];
                const auto now = std::chrono::steady_clock::now();
                if (now - last < std::chrono::seconds(10))
                    continue;
                last = now;
                auto dump = [&](const char *what, std::unordered_map<uintptr_t, uint32_t> &m, size_t n) {
                    std::vector<std::pair<uint32_t, uintptr_t>> v;
                    v.reserve(m.size());
                    for (const auto &[a, k] : m)
                        v.emplace_back(k, a);
                    std::partial_sort(v.begin(), v.begin() + std::min(n, v.size()), v.end(), std::greater<>());
                    std::string line = std::string("[sc3:prof] ") + what + ":";
                    char buf[40];
                    for (size_t i = 0; i < std::min(n, v.size()); ++i)
                    {
                        std::snprintf(buf, sizeof buf, " %llx=%u", static_cast<unsigned long long>(v[i].second - base), v[i].first);
                        line += buf;
                    }
                    line += "\n";
                    std::fputs(line.c_str(), stderr);
                    m.clear();
                };
                std::fprintf(stderr, "[sc3:prof] %llu samples in 10 s\n", static_cast<unsigned long long>(samples));
                dump("self", self, 400);
                dump("in", in, 400);
                std::fflush(stderr);
                samples = 0;
            }
        }).detach();
    }
#else
    void begin(bool) {}
#endif
}

void *operator new(size_t n)
{
    if (void *p = memstats::allocate(n))
        return p;
    throw std::bad_alloc();
}
void *operator new[](size_t n)
{
    if (void *p = memstats::allocate(n))
        return p;
    throw std::bad_alloc();
}
void *operator new(size_t n, const std::nothrow_t &) noexcept { return memstats::allocate(n); }
void *operator new[](size_t n, const std::nothrow_t &) noexcept { return memstats::allocate(n); }
void operator delete(void *p) noexcept { memstats::release(p); }
void operator delete[](void *p) noexcept { memstats::release(p); }
void operator delete(void *p, size_t) noexcept { memstats::release(p); }
void operator delete[](void *p, size_t) noexcept { memstats::release(p); }
void operator delete(void *p, const std::nothrow_t &) noexcept { memstats::release(p); }
void operator delete[](void *p, const std::nothrow_t &) noexcept { memstats::release(p); }

int main(int argc, char **argv)
{
    bozo::app::Identity identity;
    identity.title = "Soulcalibur III";
    identity.folder = "SoulCaliburIII_Recomp";
    identity.xdgFolder = "soulcalibur3_recomp";
    identity.bootElf = sc3::region::kBootElf;
    identity.dataFolder = "game";
    bozo::app::setIdentity(identity);
    bozo::app::startLogging();
    bozo::app::installCrashHandler();
    memstats::start();
    std::set_terminate(onTerminate);
    std::signal(SIGABRT, onAbort);
#if defined(_WIN32)
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
#endif

    bozo::host::FreeOptions opt;
    opt.profileIo = true;
    opt.framePeriodCycles = sc3::clock::kNtscFieldCycles;
    opt.elf = BOZO_RUN_DEFAULT_ELF;
    sc3::useSymbolMap(opt, argv[0]);
    opt.realTime = true;
    opt.quiet = true;
    bozo::app::WindowOptions window;
    window.title = "Soulcalibur III (BozoEngine)";
    bozo::app::AudioOptions audio;
    // A slow disc read on the host (50 ms seen when the character select loads a fighter) stalls a frame; the frame after
    // charges that time and the sound of it comes at once. With the engine's 32 ms target and 64 ms limit the queue ran
    // dry during the stall (a crackle), then went past the limit and the sound pushed after it was dropped (the music
    // jumped ahead) while the ratio played it 1 % fast (a higher pitch). A 64 ms target rides out such a stall, and a
    // 250 ms limit keeps the burst: the ratio brings the queue back without anything dropped.
    audio.latencyMs = 64.0;
    audio.maxQueueMs = 250.0;
    // SC3_AUDIO_STATS=1: every 2 s in the log, the sound queue (level, ratio, underruns, dropped frames).
    if (const char *v = std::getenv("SC3_AUDIO_STATS"); v && *v && *v != '0')
        audio.stats = true;
    bool sound = true;
    std::string wavPath;
    int width = 0, height = 0;
    bool fullscreen = false;
    float renderScale = 0.0f;
    for (int k = 1; k < argc; ++k)
    {
        const std::string a = argv[k];
        auto value = [&]() -> std::string { return k + 1 < argc ? argv[++k] : ""; };
        if (a == "--elf")
            opt.elf = value();
        else if (a == "--iso")
            opt.iso = value();
        else if (a == "--card-dir")
            opt.cardDir = value();
        else if (a == "--pad-script")
        {
            std::string v = value();
            int player = 1;
            if (v.size() > 2 && v[1] == '=' && v[0] >= '1' && v[0] <= '4')
            {
                player = v[0] - '0';
                v = v.substr(2);
            }
            (player == 1 ? opt.padScript : opt.playerScripts[static_cast<size_t>(player - 2)]) = v;
        }
        else if (a == "--width")
            width = std::stoi(value());
        else if (a == "--height")
            height = std::stoi(value());
        else if (a == "--fullscreen")
            fullscreen = true;
        else if (a == "--no-vsync")
            window.vsync = false;
        else if (a == "--render-scale")
            renderScale = std::stof(value());
        else if (a == "--capture-dir")
            window.captureDir = value();
        else if (a == "--capture-frames")
        {
            std::stringstream list(value());
            for (std::string item; std::getline(list, item, ',');)
                if (!item.empty())
                    window.captureFrames.push_back(std::stoull(item));
        }
        else if (a == "--quit-after")
            window.quitAfterFrames = std::stoull(value());
        else if (a == "--print")
            opt.printGameOutput = true;
        else if (a == "--no-sound")
            sound = false;
        else if (a == "--audio-latency")
            audio.latencyMs = std::stod(value());
        else if (a == "--wav")
            wavPath = value();
        else if (!sc3::stateOption(a, value, opt))
        {
            std::fprintf(stderr, "usage: sc3 [--iso image] [--elf path] [--card-dir dir] [--width w] [--height h] [--fullscreen] "
                                 "[--no-vsync] [--render-scale s] [--capture-dir dir] [--capture-frames n,n,...] [--quit-after n] "
                                 "[--pad-script [n=]file]... [--print] [--no-sound] [--audio-latency ms] [--wav file] "
                                 "[--save-state file --save-state-at n] [--load-state file [--load-state-at n]]\n");
            return 2;
        }
    }
    bozo::app::video::loadAtStartup(window.width, window.height);
    {
        bozo::app::video::Settings &v = bozo::app::video::edited();
        if (width > 0 && height > 0)
            v.width = width, v.height = height;
        if (fullscreen)
            v.mode = bozo::app::video::WindowMode::Borderless;
        if (renderScale > 0.0f)
            v.renderScale = renderScale;
    }
    window.videoSettings = true;
    std::error_code ec;
    if (opt.elf.empty() || !std::filesystem::is_regular_file(opt.elf, ec))
    {
        std::string searched;
        const std::filesystem::path found = bozo::app::findGameData(&searched);
        if (found.empty())
        {
            std::fprintf(stderr, "sc3: no ELF (--elf); looked for the game data at\n%s", searched.c_str());
            return 2;
        }
        opt.elf = found.string();
    }
    if (opt.cardDir.empty() && !bozo::app::userDirectory().empty())
    {
        const std::string_view folder = sc3::region::kCardFolder;
        opt.cardDir = (folder.empty() ? bozo::app::userDirectory() : bozo::app::userDirectory() / folder).string();
    }
    if (opt.iso.empty())
        opt.iso = sc3::findDiscImage(opt.elf);
    if (opt.iso.empty())
    {
        std::fprintf(stderr, "sc3: no disc image (--iso, SC3_ISO, or one .iso beside the ELF)\n");
        return 2;
    }
    bozo::det::setEnabled(false);

    sc3::useDefaultPacks(argv[0]);
    bozo::port::Registry registry;
    if (!sc3::installPort("sc3", registry))
        return 2;

    opt.gameTag = sc3::kGameTag;
    bozo::host::FreeHost host(opt);
    host.onStateMessage = [](bool, const std::string &message)
    {
        std::fprintf(stderr, "[state] %s\n", message.c_str());
        bozo::app::notify(message);
    };
#ifdef SC3_NATIVE_SOUND
    sc3::audio::attach(host.libraries());
    memstats::g_host.store(&host);
#endif
    bozo::ee::Dispatcher d(host);
    sc3::addStateSection(host, &d.runtime());
    d.setFunctions(sc3_function_table, sc3_function_count, sc3_resume_table, sc3_resume_count);
    std::string error;
    if (!host.setUp(d, sc3_external_table, sc3_external_count, &registry, error))
    {
        std::fprintf(stderr, "sc3: %s\n", error.c_str());
        return 2;
    }
    bozo::app::DevicePad pad;
    bool scripted = !opt.padScript.empty();
    for (const std::string &script : opt.playerScripts)
        scripted = scripted || !script.empty();
    if (!scripted)
        host.libraries().pad.input = &pad;
    std::fprintf(stderr, "sc3: %s, %zu overrides, ELF %s, disc %s, user folder %s, memory cards in %s\n", bozo::port::port()->title,
                 registry.functions().size(), opt.elf.c_str(), opt.iso.c_str(), bozo::app::userDirectory().string().c_str(),
                 opt.cardDir.empty() ? "memory" : opt.cardDir.c_str());

    bozo::app::AudioDevice device(audio);
    bozo::audio::WavWriter wav;
    if (!wavPath.empty() && !wav.open(wavPath))
        std::fprintf(stderr, "sc3: cannot write %s\n", wavPath.c_str());
    if (sound)
        device.open();
    if (device.isOpen() || wav.isOpen())
        host.onAudio = [&](uint64_t, const int16_t *samples, size_t count) {
            device.push(samples, count);
            wav.write(samples, count);
        };

    bozo::app::Game game;
    game.run = [&] {
        profile::begin(false);
        const uint64_t frames = host.run();
        device.close();
        wav.close();
        sc3::reportAcknowledged(host.stats());
        sc3::reportEnd("sc3", host, frames);
        sc3::shutdown();
        return host.endReason().rfind("FAULT", 0) == 0 ? 1 : 0;
    };
    game.stop = [&] { host.requestStop(); };
    game.saveState = [&](int slot) { host.requestSave(bozo::app::stateSlotPath(slot)); };
    game.loadState = [&](int slot) { host.requestLoad(bozo::app::stateSlotPath(slot)); };
    game.framesEnded = [&] {
        // The game's 16:9 setting stretches the picture to 16:9 (the window reads its shape at each present).
        window.aspect = sc3::twoD::screenWide() ? 16.0f / 9.0f : 4.0f / 3.0f;
        return host.framesEnded();
    };
    profile::begin(true);
    const int result = bozo::app::runWindow(window, game, &pad);
    memstats::g_host.store(nullptr);
    return result;
}
