// The mesh side's notes of what the game loads (sc3_loads.cpp) and of its frames (sc3_ot.cpp).
#pragma once

#include "sc3_port.h"
#include "sc3_asset_range.h"
#include "sc3_load_request.h"

namespace sc3::meshes
{
    void frameStart();
        void frameDone();
    void noteRequest(loads::FileRequest file);
    void noteReadBefore(uint8_t *rdram, loads::DiscRead read);
    void noteReadAfter(loads::DiscRead read);
    void noteCopy(uint8_t *rdram, loads::ModelCopy copy);
    void state(bozo::state::Archive &a, Runtime *runtime);
    // Where an EE address in a model the mesh side found (a leaf loaded in place, or a copy the game made of one) is in
    // ROOT.OLK; loaded: the EE bytes that hold that leaf or copy. False: no model of the pack's there.
    bool leafBytesAt(uint32_t address, uint64_t &olk, memory::AssetRange &loaded);
}
