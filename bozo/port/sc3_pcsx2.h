#pragma once

#include "bozo/render/texture_pack.h"

#include <filesystem>
#include <functional>
#include <memory>
#include <span>
#include <string_view>
#include <unordered_map>

namespace sc3::pcsx2
{
    using Image = std::shared_ptr<const bozo::render::Texture>;
    using Record = bozo::render::packs::TextureRecord;

    struct Page
    {
        unsigned block;
        Record record;
    };

    using PaletteGroups = std::unordered_map<uint64_t, std::vector<uint64_t>>;

    class PaletteGuide
    {
    public:
        explicit PaletteGuide(const bozo::render::Texture &image, bool comparePixels = false,
                              std::span<const uint8_t> written = {});
        void consider(unsigned scale, std::vector<uint32_t> pixels);
        unsigned scale() const { return m_scale; }
        std::vector<uint32_t> render();

    private:
        const bozo::render::Texture &source;
        std::span<const uint8_t> m_written;
        unsigned m_scale = 0;
        uint64_t m_error = UINT64_MAX;
        std::vector<uint32_t> m_small, m_hd;
    };

    struct Selection
    {
        uint64_t base = 0, cache = 0;
        std::vector<std::pair<size_t, uint64_t>> mips;
        uint64_t group = 0;
        bool comparePixels = false;
        std::vector<uint8_t> written{};
    };

    Selection select(const Image &image, uint64_t native, const std::function<bool(uint64_t)> &available,
                     const PaletteGroups &groups = {});
    bool filename(const std::filesystem::path &file, uint64_t &id, PaletteGroups *groups = nullptr);
    void setBackgrounds(std::vector<Page> pages);
    void clearSources();
    void decode(bozo::render::Texture &image, unsigned width, unsigned height, const Record &record, uint32_t (&palette)[256]);
    void note(const Image &image, uint64_t tex0, const Record &record, const uint32_t *palette, std::string_view leaf = {});
    Image overPrevious(const Image &image, const Image &previous);
    void crop(const Image &image, const Image &base, uint32_t left, uint32_t top);
    void join(const Image &image, const Image &base, const std::vector<Image> &levels);
    std::vector<uint64_t> aliases(const Image &image, size_t first = 0);
}
