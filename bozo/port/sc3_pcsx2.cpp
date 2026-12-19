#include "sc3_pcsx2.h"

#define XXH_INLINE_ALL
#include "third_party/xxhash.h"

#include <algorithm>
#include <cstring>
#include <bit>
#include <charconv>
#include <mutex>
#include <unordered_map>

namespace sc3::pcsx2
{
    namespace
    {
        using namespace bozo::render::packs;

        struct Key
        {
            uint64_t texels = 0, palette = 0;
            uint32_t bits = 0, width = 0, height = 0;

            uint64_t id() const
            {
                const uint64_t fields[] = {texels, palette, bits, width, height};
                return XXH3_64bits(fields, sizeof(fields));
            }
        };

        template <class T>
        bool number(std::string_view text, T &value, int base = 16)
        {
            auto result = std::from_chars(text.data(), text.data() + text.size(), value, base);
            return result.ec == std::errc{} && result.ptr == text.data() + text.size();
        }

        bool region(std::string_view text, Key &key)
        {
            const size_t x = text.find('x');
            if (x != text.npos)
                return number(text.substr(0, x), key.width, 10) && number(text.substr(x + 1), key.height, 10);
            uint64_t rect;
            if (!number(text, rect))
                return false;
            key.width = uint16_t((rect >> 16) - rect);
            key.height = uint16_t((rect >> 48) - (rect >> 32));
            return true;
        }

        unsigned column(unsigned x, unsigned y, unsigned psm)
        {
            if (psm == PSMCT32)
                return (y / 2) * 16 + (x / 2) * 4 + (y % 2) * 2 + x % 2;
            const unsigned lane = psm == PSMT4 ? 8 : 4;
            const unsigned word = (x & 1) + 2 * (y & 1) + 2 * (x & 6);
            return (y / 4) * 64 * (lane / 4) + (word ^ (((y >> 1) ^ (y >> 2)) & 1) * 8) * lane +
                   (x / 8) * 2 + ((y >> 1) & 1);
        }

        void packBlock(uint8_t *block, const Record &record, unsigned left, unsigned top)
        {
            const unsigned psm = record.psm, w = record.width, h = record.height;
            const unsigned bw = psm == PSMCT32 ? 8 : psm == PSMT8 ? 16 : 32;
            const unsigned bh = psm == PSMCT32 ? 8 : 16;
            for (unsigned y = 0; y < std::min(bh, h - top); ++y)
                for (unsigned x = 0; x < bw; ++x)
                {
                    const unsigned at = (top + y) * w + left + x, offset = column(x, y, psm);
                    if (psm == PSMCT32)
                        std::memcpy(block + offset * 4, record.texels.data() + at * 4, 4);
                    else if (psm == PSMT8)
                        block[offset] = record.texels[at];
                    else
                        block[offset / 2] |= record.texels[at] << ((offset & 1) * 4);
                }
        }

        void blocks(XXH3_state_t &state, const Record &record)
        {
            const unsigned psm = record.psm, w = record.width, h = record.height;
            const unsigned bw = psm == PSMCT32 ? 8 : psm == PSMT8 ? 16 : 32;
            const unsigned bh = psm == PSMCT32 ? 8 : 16;
            if (w < bw || h < bh || psmIsH(psm))
            {
                XXH3_64bits_update(&state, record.texels.data(), record.texels.size());
                return;
            }
            for (unsigned top = 0; top < h; top += bh)
                for (unsigned left = 0; left < w; left += bw)
                {
                    uint8_t block[256] = {};
                    packBlock(block, record, left, top);
                    XXH3_64bits_update(&state, block, sizeof(block));
                }
        }

        struct Source
        {
            std::weak_ptr<const bozo::render::Texture> image;
            Key key;
            std::vector<Record> records;
            std::vector<Key> mipKeys;
        };

        std::mutex mutex;
        std::unordered_map<const bozo::render::Texture *, Source> sources;

        Source *find(const Image &image)
        {
            const auto it = sources.find(image.get());
            return it != sources.end() && it->second.image.lock() == image ? &it->second : nullptr;
        }

        Record direct(uint32_t width, uint32_t height, const std::vector<uint32_t> &rgba)
        {
            const auto *data = reinterpret_cast<const uint8_t *>(rgba.data());
            return {PSMCT32, width, height, TexelBytes::view(data, rgba.size() * 4)};
        }

        void remember(Source source, const Image &image)
        {
            if (sources.size() > 16384 && sources.size() % 1024 == 0)
                std::erase_if(sources, [](const auto &item) { return item.second.image.expired(); });
            source.image = image;
            sources[image.get()] = std::move(source);
        }

        std::vector<uint64_t> names(const Source &source, size_t first)
        {
            std::vector<uint64_t> ids;
            const auto &base = source.records[first];
            Key key = first ? source.mipKeys[first - 1] : source.key;
            const unsigned w = 1u << ((key.bits >> 6) & 15), h = 1u << ((key.bits >> 10) & 15);
            XXH3_state_t linear, tiled;
            XXH3_64bits_reset(&linear);
            XXH3_64bits_reset(&tiled);
            bool canTile = w == base.width;
            for (size_t i = first; i < source.records.size(); ++i)
            {
                const Record &record = source.records[i];
                XXH3_64bits_update(&linear, record.texels.data(), record.texels.size());
                key.texels = XXH3_64bits_digest(&linear);
                key.width = base.width;
                key.height = base.height;
                ids.push_back(key.id());
                if (base.height == h)
                {
                    key.height = 0;
                    ids.push_back(key.id());
                }
                if (base.width == w)
                {
                    key.width = 0;
                    key.height = base.height;
                    ids.push_back(key.id());
                }
                canTile = canTile && std::has_single_bit(record.width);
                if (canTile)
                {
                    blocks(tiled, record);
                    key.texels = XXH3_64bits_digest(&tiled);
                    key.width = 0;
                    key.height = base.height;
                    ids.push_back(key.id());
                    if (base.height == h)
                    {
                        key.height = 0;
                        ids.push_back(key.id());
                    }
                }
            }
            std::reverse(ids.begin(), ids.end());
            return ids;
        }
    }

    Selection select(const Image &image, uint64_t native, const std::function<bool(uint64_t)> &available)
    {
        Selection result{native, native, {}};
        if (available(native))
            return result;
        for (size_t n = 0; n <= image->levels.size(); ++n)
        {
            for (uint64_t id : aliases(image, n))
            {
                if (!available(id))
                    continue;
                if (n == 0)
                    result.base = result.cache = id;
                else
                    result.mips.emplace_back(n, id);
                break;
            }
        }
        if (!result.mips.empty())
        {
            for (const auto &[level, id] : result.mips)
            {
                const uint64_t fields[] = {level, id};
                result.cache = XXH3_64bits_withSeed(fields, sizeof(fields), result.cache);
            }
            for (const auto &level : image->levels)
                result.cache = XXH3_64bits_withSeed(level.data(), level.size() * sizeof(uint32_t), result.cache);
        }
        return result;
    }

    bool filename(const std::filesystem::path &file, uint64_t &id)
    {
        const auto ext = file.extension();
        if (ext != ".dds" && ext != ".DDS" && ext != ".png" && ext != ".PNG")
            return false;
        const std::string stem = file.stem().string();
        std::string_view rest(stem);
        auto part = [&] {
            const auto dash = rest.find('-');
            auto value = rest.substr(0, dash);
            rest.remove_prefix(dash == rest.npos ? rest.size() : dash + 1);
            return value;
        };
        Key key;
        if (!number(part(), key.texels))
            return false;
        const bool palette = rest.find('-') != rest.npos && rest.front() != 'r';
        if (palette && !number(part(), key.palette))
            return false;
        if (rest.starts_with('r') && !region(part().substr(1), key))
            return false;
        if (rest.size() != 8 || !number(rest, key.bits) || palette != psmIndexed(key.bits & 63))
            return false;
        key.bits &= ~0x4000u;
        id = key.id();
        return true;
    }

    void note(const Image &image, uint64_t tex0, const Record &record, const uint32_t *palette)
    {
        const auto psm = record.psm;
        if (!image || !record.width || !record.height || psm != ((tex0 >> 20) & 63) ||
            (!psmIndexed(psm) && psm != PSMCT32) || record.width != image->width || record.height != image->height ||
            record.texels.size() != size_t(record.width) * record.height * (psm == PSMCT32 ? 4 : 1))
            return;
        Source source;
        source.key.bits = (tex0 >> 20) & 0x3fff;
        if (psmIndexed(psm))
        {
            source.key.palette = XXH3_64bits(palette, psmEightBit(psm) ? 1024 : 64);
            source.records.push_back(record);
        }
        else
        {
            if (image->rgba.size() != size_t(record.width) * record.height)
                return;
            source.records.push_back(direct(record.width, record.height, image->rgba));
        }
        std::lock_guard lock(mutex);
        remember(std::move(source), image);
    }

    void join(const Image &image, const Image &base, const std::vector<Image> &levels)
    {
        std::lock_guard lock(mutex);
        const auto *first = find(base);
        if (!first || (first->records.front().psm == PSMCT32 && image->rgba.size() != size_t(image->width) * image->height))
            return;
        Source source;
        source.key = first->key;
        const bool indexed = psmIndexed(source.key.bits & 63);
        source.records.push_back(indexed ? first->records.front() : direct(image->width, image->height, image->rgba));
        for (size_t n = 0; n < levels.size(); ++n)
        {
            const auto &level = levels[n];
            const auto *part = find(level);
            if (!part || (part->key.bits & 63) != (source.key.bits & 63))
                break;
            if (indexed)
                source.records.push_back(part->records.front());
            else if (n < image->levels.size() && image->levels[n].size() == size_t(level->width) * level->height)
                source.records.push_back(direct(level->width, level->height, image->levels[n]));
            else
                break;
            source.mipKeys.push_back(part->key);
        }
        remember(std::move(source), image);
    }

    void crop(const Image &image, const Image &base, uint32_t left, uint32_t top)
    {
        std::lock_guard lock(mutex);
        const auto *first = find(base);
        if (!first || image->rgba.size() != size_t(image->width) * image->height ||
            left > base->width || image->width > base->width - left ||
            top > base->height || image->height > base->height - top)
            return;
        Source source;
        source.key = first->key;
        const unsigned psm = source.key.bits & 63;
        if (psmIndexed(psm))
        {
            std::vector<uint8_t> indices;
            indices.reserve(size_t(image->width) * image->height);
            for (unsigned y = 0; y < image->height; ++y)
            {
                const auto *row = first->records.front().texels.data() + (top + y) * base->width + left;
                indices.insert(indices.end(), row, row + image->width);
            }
            source.records.push_back({psm, image->width, image->height, std::move(indices)});
        }
        else
            source.records.push_back(direct(image->width, image->height, image->rgba));
        remember(std::move(source), image);
    }

    std::vector<uint64_t> aliases(const Image &image, size_t first)
    {
        std::lock_guard lock(mutex);
        if (const auto *source = find(image); source && first < source->records.size())
            return names(*source, first);
        return {};
    }
}
