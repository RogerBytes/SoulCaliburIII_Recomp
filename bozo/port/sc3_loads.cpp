// What the game loads, told to the subsystems that find their data by where it was read from (ROOT.OLK's leaves): its first
// index request (0x150418: ROOT.OLK's sector), each sceCdRead, each memcpy of a model.
#include "sc3_draw.h"
#include "sc3_meshes.h"
#include "sc3_textures.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>

namespace sc3::loads
{
    namespace
    {
        void fileRequest(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            textures::noteRequest(ctx);
            meshes::noteRequest(ctx);
            twoD::noteRequest(rdram, ctx, runtime);
            fn::FileRequest(rdram, ctx, runtime);
        }

        void cdRead(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            static const bool trace = std::getenv("SC3_TRACE_CD") != nullptr;
            if (trace)
                std::fprintf(stderr, "[sc3:cd] f%u %x %x %x\n", *reinterpret_cast<const uint32_t *>(rdram + addr::FrameNumber), getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 6));
            const R5900Context arguments = *ctx;
            using clock = std::chrono::steady_clock;
            const auto ms = [](clock::time_point from, clock::time_point to) { return std::chrono::duration<double, std::milli>(to - from).count(); };
            const auto t0 = clock::now();
            textures::noteReadBefore(rdram, ctx);
            meshes::noteReadBefore(rdram, ctx);
            twoD::noteReadBefore(rdram, ctx, runtime);
            const auto t1 = clock::now();
            bozo::port::callLibrary(runtime, ctx, addr::CdRead);
            const auto t2 = clock::now();
            meshes::noteReadAfter(rdram, const_cast<R5900Context *>(&arguments));
            twoD::noteReadAfter(rdram, const_cast<R5900Context *>(&arguments), runtime);
            const auto t3 = clock::now();
            // Diagnostic: the game waits for this call; a slow one is a hitch (and the sound starves).
            if (ms(t0, t3) >= 15.0)
                std::fprintf(stderr, "[sc3:slow] disc read, %u sectors at %#x: %.1f ms (notes before %.1f, read %.1f, notes after %.1f)\n",
                             getRegU32(&arguments, 5), getRegU32(&arguments, 4), ms(t0, t3), ms(t0, t1), ms(t1, t2), ms(t2, t3));
        }

        void copy(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            const auto t0 = std::chrono::steady_clock::now();
            const uint32_t bytes = getRegU32(ctx, 6);
            textures::noteCopy(rdram, ctx);
            meshes::noteCopy(rdram, ctx);
            fn::Copy(rdram, ctx, runtime);
            const double took = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            if (took >= 15.0)
                std::fprintf(stderr, "[sc3:slow] copy of %u bytes: %.1f ms\n", bytes, took);
        }
    }

    void install(Registry &runtime)
    {
        runtime.registerFunction(addr::FileRequest, &fileRequest);
        runtime.registerFunction(addr::CdRead, &cdRead);
        runtime.registerFunction(addr::Copy, &copy);
    }
}
