#pragma once

#include "bozo/render/texture_pack.h"

#include <filesystem>
#include <memory>

namespace sc3::pcsx2
{
    using Image = std::shared_ptr<const bozo::render::Texture>;
    using Record = bozo::render::packs::TextureRecord;

    bool filename(const std::filesystem::path &file, uint64_t &id);
    void note(const Image &image, uint64_t tex0, const Record &record, const uint32_t *palette);
    void crop(const Image &image, const Image &base, uint32_t left, uint32_t top);
    void join(const Image &image, const Image &base, const std::vector<Image> &levels);
    std::vector<uint64_t> aliases(const Image &image);
}
