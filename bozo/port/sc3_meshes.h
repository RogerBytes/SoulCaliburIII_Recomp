// The mesh side's notes of what the game loads (sc3_loads.cpp) and of its frames (sc3_ot.cpp).
#pragma once

#include "sc3_port.h"

namespace sc3::meshes
{
    void frameStart();
        void frameDone();
    void noteRequest(R5900Context *ctx);
    void noteReadBefore(uint8_t *rdram, R5900Context *ctx);
    void noteReadAfter(uint8_t *rdram, R5900Context *ctx);
    void noteCopy(uint8_t *rdram, R5900Context *ctx);
    void state(bozo::state::Archive &a, Runtime *runtime);
    // Where an EE address in a model the mesh side found (a leaf loaded in place, or a copy the game made of one) is in
    // ROOT.OLK; lo/hi: the EE bytes that hold that leaf or copy. False: no model of the pack's there.
    bool leafBytesAt(uint32_t address, uint64_t &olk, uint32_t &lo, uint32_t &hi);
}
