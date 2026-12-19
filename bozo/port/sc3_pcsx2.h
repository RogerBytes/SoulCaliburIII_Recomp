#pragma once

#include "bozo/render/texture_pack.h"

#include <filesystem>
#include <functional>
#include <memory>

namespace sc3::pcsx2
{
    using Image = std::shared_ptr<const bozo::render::Texture>;
    using Record = bozo::render::packs::TextureRecord;

    struct Page
    {
        unsigned block;
        Record record;
    };

    struct Selection
    {
        uint64_t base = 0, cache = 0;
        std::vector<std::pair<size_t, uint64_t>> mips;
    };

    Selection select(const Image &image, uint64_t native, const std::function<bool(uint64_t)> &available);
    bool filename(const std::filesystem::path &file, uint64_t &id);
    void setBackgrounds(std::vector<Page> pages);
    void note(const Image &image, uint64_t tex0, const Record &record, const uint32_t *palette);
    void crop(const Image &image, const Image &base, uint32_t left, uint32_t top);
    void join(const Image &image, const Image &base, const std::vector<Image> &levels);
    std::vector<uint64_t> aliases(const Image &image, size_t first = 0);
}
