// HD textures for the textures SC3 recolours as it plays (Character Creation's items, the character select's costumes,
// the Chronicle's armies): the game keeps an item's texels and rewrites its palette, so each colour is another texture,
// with no file of its own in the texture pack folder. Its replacement is made from its first colours' (the disc's palette:
// the pack's texture, <identity>.png): each HD texel's nearest colour of the first palette taken to the same entry of the
// game's, the difference to that colour kept (the upscale's shading and detail), on a worker thread. Upscaling an item
// once gives it in every colour.
#pragma once

#include "sc3_texture_pack.h"

namespace sc3::recolour
{
    // A texture decoded from `base`'s texels with another palette: `from`, `to` its `entries` colours (CT32, GS alpha).
    void note(const TexturePtr &recoloured, const TexturePtr &base, const uint32_t *from, const uint32_t *to, uint32_t entries);
    // Registers the derived replacements with the engine's texture replacements.
    void install();
}
