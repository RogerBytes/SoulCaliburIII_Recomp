// SC3_TEXTURE_PRELOAD=1: as the game reads a file from the disc (a stage, a character, a menu, during its loading screen),
// the textures it holds are decoded on a background thread and their replacements (texture_pack) asked for at once, so
// they are loaded before the game first draws them instead of popping in then. Each file once a session.
#pragma once

#include <functional>
#include <memory>

namespace bozo::render
{
    struct Texture;
}

namespace sc3::prefetch
{
    bool on();
    // Runs `job` on the prefetch thread (in order, at a low priority).
    void post(std::function<void()> job);
    // Asks BozoEngine's replacements for this texture's (queued on their workers when there is one).
    void ask(const std::shared_ptr<const bozo::render::Texture> &texture);
    // SC3_STATS: the game draws this texture; on its first draw, counts whether its replacement was already loaded
    // (ready) or not yet (drawn as it is meanwhile: a pop-in). Logged every 10 s.
    void noteDraw(const std::shared_ptr<const bozo::render::Texture> &texture);
    // Drops the jobs not started and waits for the one running (before the packs they read are released).
    void stop();
}
