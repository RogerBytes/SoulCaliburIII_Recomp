// SC3_TEXTURE_DUMP=<folder>: each texture asset the port decodes is written once as <identity>.png, the name BozoEngine's
// texture replacements look for (bozo::render::textureIdentity, docs/texture-replace.md). A player's tool for making a
// texture pack from their own disc: an upscaler, hand edits or a converted pack then fill the texture_pack folder.
// With SC3_TEXTURE_EXPORT=1 as well, every texture the packs hold is written at start, on background threads, without
// playing: the 3D texture pack's keys (in 3d/) and the 2D pack's pages with the palette their TEX0 names (in 2d/). The textures the game
// builds while it runs (a costume's edited colours) are written as they are drawn, as without it.
#pragma once

#include <cstdint>
#include <functional>
#include <string>

namespace bozo::render
{
    struct Texture;
}

namespace sc3::texture_dump
{
    // Queues the texture's level 0 for writing (once per identity) when SC3_TEXTURE_DUMP is set; waits while the queue
    // is full (256 textures for an export thread, 1024 for the game's, which an export leaves room in).
    void write(const bozo::render::Texture &texture);

    // SC3_TEXTURE_DUMP and SC3_TEXTURE_EXPORT=1 are both set.
    bool exportWanted();
    // Runs `work` on its own thread (when exportWanted()); `what` names it in the log, what it writes goes to the
    // dump folder's `subfolder` (2d, 3d: a pack's textures sorted by kind for the player's tools).
    void startExport(const char *what, const char *subfolder, std::function<void()> work);
    // True once the port is shutting down: an export's loop stops.
    bool exportStopping();
    // Stops the exports and waits for them (before the packs they read are released).
    void stopExports();

    // The Debug tab's texture dump (F2): on from now in `folder` (a dump already on keeps its folder), off from now (the
    // textures already queued still written). Any thread.
    void start(const std::string &folder);
    void stop();
    bool on();
    // The dump's folder ("" before any start) and the textures written this session.
    std::string folder();
    uint64_t written();
}
