#pragma once

#include "sc3_global_record.h"
#include "sc3_region.h"
#include "sc3_ram.h"

#include <utility>

namespace sc3::memory
{
    constexpr uint32_t traceClockOffset(uint32_t address)
    {
        return address & kRamMask & ~3u;
    }

    constexpr uint32_t frameAddress = addr::FrameNumber - offsetof(FrameState, number);
    static_assert(frameAddress + offsetof(FrameState, finished) == addr::FinishFlag);
    static_assert(frameAddress + offsetof(FrameState, inlineEffects) == addr::InlineByte);
    static_assert(frameAddress + offsetof(FrameState, noPackets) == addr::NoPacketsByte);
    static_assert(addr::Game + 0xac1 == addr::InlineByte);
    static_assert(addr::Game + 0xacb == addr::NoPacketsByte);
    static_assert(addr::NoPacketsByte == addr::NoGsPackets);
    static_assert(frameAddress + offsetof(FrameState, overBudget) == addr::OverBudget);
    static_assert(frameAddress + offsetof(FrameState, skipped) == addr::FrameSkipped);
    static_assert(frameAddress + offsetof(FrameState, shadowBlendMode) == addr::Game + 0xad0);
    static_assert(frameAddress + offsetof(FrameState, finishCount) == addr::FinishCount);
#ifdef SC3_NATIVE_MEMORY
    static_assert(frameAddress == frameBase);
    static_assert(addr::KickedFrameNumber == heapStateBase + offsetof(HeapState, kickedFrame));
#endif

    template <class Byte>
    inline auto &frameState(Byte *ram)
    {
        return globalRecord<FrameState, frameAddress>(ram);
    }

    inline uint32_t setPadCallback(uint8_t *ram, uint32_t callback)
    {
        return std::exchange(globalRecord<uint32_t, addr::PadCallback>(ram), callback);
    }

    inline uint32_t &kickedFrame(uint8_t *ram)
    {
        return globalRecord<uint32_t, addr::KickedFrameNumber>(ram);
    }
}
