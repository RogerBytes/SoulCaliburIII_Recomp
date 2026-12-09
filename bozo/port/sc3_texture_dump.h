// SC3_TEXTURE_DUMP=<folder>: each texture asset the port decodes is written once as <identity>.png, the name BozoEngine's
// texture replacements look for (bozo::render::textureIdentity, docs/texture-replace.md). A player's tool for making a
// texture pack from their own disc: an upscaler, hand edits or a converted pack then fill the texture_pack folder.
// With SC3_TEXTURE_EXPORT=1 as well, every texture the packs hold is written at start, on background threads, without
// playing: the 3D texture pack's keys (in 3d/) and the 2D pack's pages with the palette their TEX0 names (in 2d/). The textures the game
// builds while it runs (a costume's edited colours) are written as they are drawn, as without it.
#pragma once

#include <functional>
#include <string>

namespace bozo::render
{
    struct Texture;
}

namespace sc3::texture_dump
{
    // Queues the texture's level 0 for writing (once per identity) when SC3_TEXTURE_DUMP is set; returns at once
    // (an export thread waits while the queue is long).
    void write(const bozo::render::Texture &texture);

    // The Debug tab of F2, while the game runs: the textures written to `folder` (as SC3_TEXTURE_DUMP; its earlier ones
    // read the first time, not written again) or not. Textures decoded before it is on: when the game decodes them again.
    void setDumping(bool on, const std::string &folder);
    bool dumping();
    // SC3_TEXTURE_DUMP and SC3_TEXTURE_EXPORT=1 are both set.
    bool exportWanted();
    // The dump folder (SC3_TEXTURE_DUMP), empty when not dumping.
    std::string folder();
    // Runs `work` on its own thread (when exportWanted()); `what` names it in the log, what it writes goes to the
    // dump folder's `subfolder` (2d, 3d: a pack's textures sorted by kind for the player's tools).
    void startExport(const char *what, const char *subfolder, std::function<void()> work);
    // True once the port is shutting down: an export's loop stops.
    bool exportStopping();
    // Stops the exports and waits for them (before the packs they read are released).
    void stopExports();

    // SC3_DETECT=<folder> (Detection.bat): the detectors, off otherwise (nothing done, nothing written). Each 2D page
    // (kind "2d"), 3D texture ("3d") and cut-out part of one (a window of it, "autres") the port decodes for the game that has no replacement in the texture pack folder
    // (BozoEngine's texture replacements: not upscaled) written once in erreur.txt ([sc3:nohd], with the screen it was
    // first used on) and as <identity>.png in <folder>/<kind>, ready for the upscaler.
    void checkHd(const bozo::render::Texture &texture, const char *kind);
    // SC3_DETECT is set (or the Debug tab's texture detection): the draws left out for want of their page are written too
    // ([sc3:missing]).
    bool detecting();
    // The Debug tab of F2, while the game runs: the detectors on (their images in `folder`, its earlier ones read the first
    // time) or off. Textures decoded before it is on are not checked until the game decodes them again.
    void setDetecting(bool on, const std::string &folder);
    // A page or texture noted missing ([sc3:missing], once each), for the counts below.
    void noteMissing(bool threeD);
    // This session's detection so far (the Detection tab of F2): textures with no HD (2D, 3D, cut-out parts) and
    // pages or textures missing (2D, 3D).
    struct Counts
    {
        unsigned long long noHd[3] = {0, 0, 0}, missing[2] = {0, 0};
    };
    Counts counts();
}
