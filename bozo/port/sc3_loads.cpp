// What the game loads, told to the subsystems that find their data by where it was read from (ROOT.OLK's leaves): its first
// index request (0x150418: ROOT.OLK's sector), each sceCdRead, each memcpy of a model.
#include "sc3_frame_state.h"
#include "sc3_memory.h"
#include "sc3_draw.h"
#include "sc3_meshes.h"
#include "sc3_textures.h"

#include "bozo/ee/kernel.h"
#include "bozo/fills.h"
#include "bozo/libs/cd.h"
#include "bozo/libs/libraries.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace sc3::loads
{
    namespace
    {
        void fileRequest(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            const FileRequest file{getRegU32(ctx, 5), getRegU32(ctx, 6), getRegU32(ctx, 8)};
            textures::noteRequest(file);
            meshes::noteRequest(file);
            twoD::noteRequest(rdram, file, runtime);
            fn::FileRequest(rdram, ctx, runtime);
        }

        // sceCdRead(lbn, sectors, buffer, mode) as BozoEngine's makes it (cd.cpp: the sectors copied, the callback queued),
        // with no drive time: 1, 0 when the disc cannot be read. The library charges a read its drive's time on the EE
        // clock at once (kSectorCycles a sector). Playing in real time, that leap is time the PC never spent: the frame's
        // sound of it is skipped (FreeHost::frameSound), and the music the game times on that clock jumps ahead. At
        // character select every fighter the cursor passes is a read of about 1 MB (200 ms of drive time): the music
        // ran about 2.5 times too fast while the cursor moved, and loads in menus and fights crackled the same way.
        // The read stays synchronous: unlike CdState::timedCompletion it is never left unfinished when the game moves on
        // (the cursor passing a fighter whose read was still running then lost that fighter's model).
        void readInstant(uint8_t *rdram, R5900Context *ctx, Runtime *runtime, DiscRead read)
        {
            bozo::libs::Libraries &l = bozo::port::libraries(runtime);
            bozo::libs::CdState &cd = l.cd;
            static_assert(sectorBytes == bozo::libs::kSectorBytes);
            bool ok = read.fits();
            if (ok && !cd.disc.isOpen())
            {
                std::string error;
                ok = !cd.imagePath.empty() && cd.disc.open(cd.imagePath, error);
            }
            if (ok)
            {
                std::vector<uint8_t> data(read.bytes());
                ok = cd.disc.read(read.lbn, read.sectors, data.data());
                if (ok)
                    memory::write(rdram, read.buffer, data.data(), read.bytes());
            }
            cd.error = ok ? 0 : -1;
            cd.readBytes = ok ? read.bytes() : 0u;
            cd.readEnd = bozo::port::now(runtime);
            if (ok && cd.callback && l.dispatcher())
            {
                bozo::ee::QueuedHandler h;
                h.kind = bozo::ee::kInvokeLibraryCall;
                h.pc = cd.callback;
                h.gp = cd.callbackGp;
                h.sp = cd.callbackStack;
                h.a[0] = 1; // SCECdFuncRead
                l.queueHandler(h, bozo::libs::Resume{});
            }
            setReturnS32(ctx, ok ? 1 : 0);
            ctx->pc = getRegU32(ctx, 31);
        }

        void cdRead(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            static const bool trace = std::getenv("SC3_TRACE_CD") != nullptr;
            if (trace)
                std::fprintf(stderr, "[sc3:cd] f%u %x %x %x\n", memory::frameState(rdram).number, getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 6));
            const DiscRead read{getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 6)};
            textures::noteReadBefore(rdram, read);
            meshes::noteReadBefore(rdram, read);
            twoD::noteReadBefore(rdram, read, runtime);
            loading::noteDiscRead();
            // (30/12, bench) a read whose sectors come after sceCdRead returns (the game's own libcdvd on the bench's
            // IOP): what was read noted once the engine says the buffer has come (bozo/fills.h)
            const bool later = bozo::fills::deviceWrites() && !bozo::port::realTime(runtime);
            if (later)
                bozo::fills::watch(read.buffer, read.bytes(), [read] {
                    meshes::noteReadAfter(read);
                    twoD::noteReadAfter(read);
                });
            // In real time only: a headless or pinned run keeps the library's drive time (its checks against the reference).
            if (bozo::port::realTime(runtime))
                readInstant(rdram, ctx, runtime, read);
            else
                bozo::port::callLibrary(runtime, ctx, addr::CdRead);
            if (later)
                return;
            meshes::noteReadAfter(read);
            twoD::noteReadAfter(read);
        }

        void copy(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            const ModelCopy model{getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 6)};
            textures::noteCopy(rdram, model);
            meshes::noteCopy(rdram, model);
            fn::Copy(rdram, ctx, runtime);
        }
    }

    void install(Registry &runtime)
    {
        runtime.registerFunction(addr::FileRequest, &fileRequest);
        runtime.registerFunction(addr::CdRead, &cdRead);
        runtime.registerFunction(addr::Copy, &copy);
    }
}
