#include "../port/sc3_memory.h"
#ifdef SC3_NATIVE_MEMORY
#include "bozo/ops_mem.h"
#endif
#include "sc3_audio.h"
#include "sc3_announcer.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>

namespace sc3::audio
{
    namespace
    {
        constexpr uint32_t kHeapStart = 0x00028000u;
        constexpr uint32_t kNuSoundDelay = 0x00021510u;

        std::unique_ptr<bozo::native::irx::CompiledLibraries> g_host;
        int32_t g_otherModules = 0;

        // The announcer's clips (Round 1, Fight, Perfect...: PS2 ADPCM the game keeps in the top of its memory from boot
        // and sends to the IOP each time one is said). Character select can overwrite them with victory text
        // or binary data. Keep the end of RAM as it was when the boot finished for those transfers.
        constexpr uint32_t kKeptFrom = 0x01800000u, kKeptTo = 0x02000000u;
#ifndef SC3_NATIVE_MEMORY
        const uint8_t *g_keptBase = nullptr;
#endif
        std::vector<uint8_t> g_kept;

        const uint8_t *sound(const uint8_t *data, uint32_t bytes, uintptr_t offset)
        {
            if (g_kept.empty() || offset >= g_kept.size() || bytes > g_kept.size() - offset)
                return data;
            const uint8_t *kept = g_kept.data() + offset;
            if (!announcer::restore(data, kept, bytes))
                return data;
            static uint32_t told = 0;
            if (told++ < 32u)
                std::fprintf(stderr, "[sc3-audio] the clip at %#x (%u bytes) is no longer sound (%s): sent as it was after the boot\n",
                             static_cast<unsigned>(kKeptFrom + offset), bytes, announcer::isText(data, bytes) ? "text" : "other data");
            return kept;
        }
    }

    void noteFrame(const uint8_t *rdram, uint32_t scene)
    {
#ifndef SC3_NATIVE_MEMORY
        g_keptBase = sc3::memory::at(rdram, kKeptFrom, kKeptTo - kKeptFrom);
#endif
        static uint32_t before = 0u;
        if (g_kept.empty() && before == 0x1u && scene != 0x1u)
        {
            g_kept.resize(kKeptTo - kKeptFrom);
            sc3::memory::read(rdram, kKeptFrom, g_kept.data(), kKeptTo - kKeptFrom);
        }
        before = scene;
    }

    std::string moduleName(const std::string &path)
    {
        const size_t slash = path.find_last_of("\\/:");
        std::string name = path.substr(slash == std::string::npos ? 0 : slash + 1);
        name = name.substr(0, name.find(';'));
        std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return std::toupper(c); });
        return name + ";1";
    }

    bozo::native::irx::CompiledLibraries &attach(bozo::libs::Libraries &libraries)
    {
        g_host = std::make_unique<bozo::native::irx::CompiledLibraries>(libraries, kHeapStart);
        std::vector<std::string> names;
        for (auto &image : images())
        {
            names.push_back(image.name);
            g_host->addImage(std::move(image));
        }
        // Bench option (PS2X_NUSOUND_DELAY set, off otherwise): NUSOUND's own delay function left to run as compiled,
        // to see whether the sound's state the game reads (its voices, the intro's START taken or not: docs/fork/14)
        // follows the PS2's then.
        if (std::getenv("PS2X_NUSOUND_DELAY") == nullptr)
            g_host->bindNative(kNuSoundDelay, [](bozo::native::irx::Env &e)
                             {
                                 e.cpu.gpr[2] = 1;
                                 e.cpu.pc = e.cpu.gpr[31];
                             });
        else
            std::fprintf(stderr, "[bench] NUSOUND's delay function as compiled (PS2X_NUSOUND_DELAY)\n");
        auto *h = g_host.get();
        g_otherModules = 0;
        libraries.sif.moduleLoaderWithArguments = [h, names](const std::string &path, const std::vector<std::string> &arguments)
        {
            const std::string name = moduleName(path);
            if (std::find(names.begin(), names.end(), name) != names.end())
            {
                const int32_t id = h->startImage(name, arguments);
                std::printf("[sc3-audio] %s started natively: module %d\n", name.c_str(), id);
                return id;
            }
            return 0x1000 + ++g_otherModules;
        };
#ifdef SC3_NATIVE_MEMORY
        libraries.sif.guestTransfer = [h](uint32_t dest, uint32_t source, const uint8_t *data, uint32_t bytes) {
            h->writeBuffer(dest, sound(data, bytes, bozo::physicalAddress(source) - kKeptFrom), bytes);
        };
        libraries.sif.transfer = [h](uint32_t address, const uint8_t *data, uint32_t bytes) { h->writeBuffer(address, data, bytes); };
#else
        libraries.sif.transfer = [h](uint32_t address, const uint8_t *data, uint32_t bytes) {
            const auto offset = reinterpret_cast<uintptr_t>(data) - reinterpret_cast<uintptr_t>(g_keptBase);
            h->writeBuffer(address, g_keptBase ? sound(data, bytes, offset) : data, bytes);
        };
#endif
        libraries.sif.allocateBuffer = [h](uint32_t bytes) { return h->allocateBuffer(bytes); };
        libraries.sif.freeBuffer = [h](uint32_t address) { return h->freeBuffer(address); };
        libraries.sif.resetProvider = [h] { h->reset(); };
        libraries.audioProvider = [h](uint64_t cycle) { return h->advanceTo(cycle); };
        return *g_host;
    }

    void state(bozo::state::Archive &a)
    {
        g_host->serialize(a);
        bozo::state::fields(a, g_otherModules);
    }

    std::string unsaveable() { return g_host ? g_host->unsaveable() : std::string(); }
}
