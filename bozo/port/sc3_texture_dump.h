// SC3_TEXTURE_DUMP=<folder>: each texture asset the port decodes is written once as <identity>.png, the name BozoEngine's
// texture replacements look for (bozo::render::textureIdentity, docs/texture-replace.md). A player's tool for making a
// texture pack from their own disc: an upscaler, hand edits or a converted pack then fill the texture_pack folder.
#pragma once

namespace bozo::render
{
    struct Texture;
}

namespace sc3::texture_dump
{
    // Queues the texture's level 0 for writing (once per identity) when SC3_TEXTURE_DUMP is set; returns at once.
    void write(const bozo::render::Texture &texture);
}
