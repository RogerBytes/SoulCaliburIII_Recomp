// What the game loads, told to the subsystems that find their data by where it was read from (ROOT.OLK's leaves): its first
// index request (0x150418: ROOT.OLK's sector), each sceCdRead, each memcpy of a model.
#include "sc3_frame_state.h"
#include "sc3_memory.h"
#include "sc3_draw.h"
#include "sc3_meshes.h"
#include "sc3_textures.h"

#include "bozo/ee/kernel.h"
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
        void notePending();

        void fileRequest(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            notePending(); // a read still to note belongs to the file before
            const FileRequest file{getRegU32(ctx, 5), getRegU32(ctx, 6), getRegU32(ctx, 8)};
            static const bool trace = std::getenv("SC3_TRACE_CD") != nullptr;
            if (trace)
                std::fprintf(stderr, "[sc3:cd] f%u request partition %u position %#x to %#x\n", memory::frameState(rdram).number,
                             file.partition, file.position, file.destination);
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

        // (30/12, bench A904-A907: no logo, title background or menu book drawn with PS2X_NO_NATIVE=cd) a read that ends
        // after sceCdRead returns (the game's own libcdvd on the bench's IOP, or PS2X_CD_TIMED): its sectors are in
        // memory only once the drive has ended, so what was read is noted then, not at sceCdRead's return (the 2D and
        // the meshes found their leaves in a buffer the sectors had not reached yet). The read noted when sceCdSync
        // says the drive is idle, or at the next read at the latest.
        bool readsLater()
        {
            static const bool later = [] {
                if (std::getenv("PS2X_CD_TIMED"))
                    return true;
                const char *e = std::getenv("PS2X_NO_NATIVE");
                return e && std::string(",").append(e).append(",").find(",cd,") != std::string::npos;
            }();
            return later;
        }

        bool g_pending = false;
        DiscRead g_pendingRead{0, 0, 0};

        void notePending()
        {
            if (!g_pending)
                return;
            g_pending = false;
            meshes::noteReadAfter(g_pendingRead);
            twoD::noteReadAfter(g_pendingRead);
        }

        void cdSync(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            fn::CdSync(rdram, ctx, runtime);
            if (g_pending && getRegU32(ctx, 2) == 0)
                notePending();
        }

        void cdRead(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            notePending();
            static const bool trace = std::getenv("SC3_TRACE_CD") != nullptr;
            if (trace)
                std::fprintf(stderr, "[sc3:cd] f%u %x %x %x\n", memory::frameState(rdram).number, getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 6));
            const DiscRead read{getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 6)};
            textures::noteReadBefore(rdram, read);
            meshes::noteReadBefore(rdram, read);
            twoD::noteReadBefore(rdram, read, runtime);
            loading::noteDiscRead();
            // In real time only: a headless or pinned run keeps the library's drive time (its checks against the reference).
            if (bozo::port::realTime(runtime))
                readInstant(rdram, ctx, runtime, read);
            else
                bozo::port::callLibrary(runtime, ctx, addr::CdRead);
            if (!bozo::port::realTime(runtime) && readsLater())
            {
                if (getRegU32(ctx, 2) != 0) // the read started (0: the drive busy, nothing read)
                {
                    g_pending = true;
                    g_pendingRead = read;
                }
                return;
            }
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
        if (readsLater())
            runtime.registerFunction(addr::CdSync, &cdSync);
        runtime.registerFunction(addr::Copy, &copy);
    }
}
