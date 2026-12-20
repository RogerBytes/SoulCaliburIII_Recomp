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

            uint64_t regionGroup() const
            {
                const unsigned psm = bits & 63;
                const unsigned w = 1u << ((bits >> 6) & 15), h = 1u << ((bits >> 10) & 15);
                const unsigned x = width ? width : w, y = height ? height : h;
                if (!palette || !((psm == PSMT8 && x == w && y < h && y % 16) ||
                                  (psm == PSMT4 && x < w && y < h)))
                    return 0;
                return Key{0, palette, bits, x, y}.id();
            }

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

        struct Partial
        {
            uint32_t palette[16];
            std::weak_ptr<const bozo::render::Texture> previous;
            Image combined;
        };

        struct Source
        {
            std::weak_ptr<const bozo::render::Texture> image;
            Key key;
            std::vector<Record> records;
            std::vector<Key> mipKeys;
            unsigned block = 0, stride = 0;
            bool character = false;
            std::vector<uint8_t> written;
            std::unique_ptr<Partial> upload;
        };

        std::mutex mutex;
        std::vector<Page> backgrounds;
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

        bool partial(const Record &r)
        {
            return r.psm == PSMT4 && std::any_of(r.texels.begin(), r.texels.end(), [](uint8_t v) { return v & 128; });
        }

        void remember(Source source, const Image &image, const uint32_t *palette = nullptr)
        {
            static unsigned insertions = 0;
            if (++insertions % 512 == 0)
                std::erase_if(sources, [](const auto &item) { return item.second.image.expired(); });
            const auto &base = source.records.front();
            if (source.written.empty() && partial(base))
            {
                source.character = false;
                source.written.reserve(base.texels.size());
                for (uint8_t v : base.texels)
                    source.written.push_back(!(v & 128));
                if (palette)
                {
                    source.upload = std::make_unique<Partial>();
                    std::copy_n(palette, 16, source.upload->palette);
                }
            }
            source.image = image;
            sources[image.get()] = std::move(source);
        }

        unsigned blockAt(unsigned base, unsigned stride, unsigned x, unsigned y)
        {
            const unsigned page = (y / 64) * stride + x / 128;
            constexpr unsigned columns[] = {0, 1, 4, 5, 16, 17, 20, 21};
            constexpr unsigned rows[] = {0, 2, 8, 10};
            return base + page * 32 + rows[y / 16 % 4] + columns[x / 16 % 8];
        }

        // PCSX2 hashes the entire last GS block, including rows the foreground upload never touched.
        void paddedNames(const Source &source, std::vector<uint64_t> &ids)
        {
            const Record &base = source.records.front();
            const unsigned width = base.width, top = base.height & ~15u, rows = base.height - top;
            XXH3_state_t prefix;
            XXH3_64bits_reset(&prefix);
            blocks(prefix, {base.psm, width, top, bozo::render::packs::TexelBytes::view(base.texels.data(), size_t(width) * top)});
            const unsigned written = ((rows + 3) / 4) * 64;
            std::vector<uint8_t> tail(width * 16);
            for (unsigned left = 0; left < width; left += 16)
                packBlock(tail.data() + left * 16, base, left, top);
            Key key = source.key;
            key.height = base.height;
            const unsigned first = blockAt(source.block, source.stride, 0, top);
            for (const Page &page : backgrounds)
            {
                const Record &back = page.record;
                const unsigned stride = (back.width + 127) / 128;
                const bool four = back.psm == PSMT4;
                const unsigned pageHeight = four ? 128 : 64;
                if (page.block > first || (first - page.block) / 32 >= stride * ((back.height + pageHeight - 1) / pageHeight))
                    continue;
                unsigned left = 0;
                for (; left < width; left += 16)
                {
                    const unsigned at = blockAt(source.block, source.stride, left, top) - page.block;
                    const unsigned column = (at & 1) | ((at >> 1) & 2) | ((at >> 2) & 4);
                    const unsigned line = ((at >> 1) & 1) | ((at >> 2) & 2);
                    const unsigned x = at / 32 % stride * 128 + (four ? line * 32 : column * 16);
                    const unsigned y = at / 32 / stride * pageHeight + (four ? column : line) * 16;
                    if (x + (four ? 32 : 16) > back.width || y + 16 > back.height)
                        break;
                    uint8_t block[256] = {};
                    packBlock(block, back, x, y);
                    std::memcpy(tail.data() + left * 16 + written, block + written, 256 - written);
                }
                if (left != width)
                    continue;
                XXH3_state_t tiled;
                XXH3_copyState(&tiled, &prefix);
                XXH3_64bits_update(&tiled, tail.data(), tail.size());
                key.texels = XXH3_64bits_digest(&tiled);
                ids.push_back(key.id());
            }
        }

        std::vector<uint64_t> names(const Source &source, size_t first, bool omitPalette = false)
        {
            std::vector<uint64_t> ids;
            if (!first && !source.written.empty() && partial(source.records.front()))
                return ids;
            const auto &base = source.records[first];
            Key key = first ? source.mipKeys[first - 1] : source.key;
            if (omitPalette)
                key.palette = 0;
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
            if (!omitPalette && !first && source.stride && !backgrounds.empty())
                paddedNames(source, ids);
            return ids;
        }

        unsigned distanceSquared(uint32_t a, uint32_t b)
        {
            unsigned total = 0;
            for (unsigned shift = 0; shift < 32; shift += 8)
            {
                const int delta = int((a >> shift) & 255) - int((b >> shift) & 255);
                total += delta * delta;
            }
            return total;
        }
    }

    PaletteGuide::PaletteGuide(const bozo::render::Texture &image, bool comparePixels, std::span<const uint8_t> written)
        : source(image), m_written(written)
    {
        if (comparePixels)
        {
            const size_t count = written.empty() ? image.rgba.size() : std::count(written.begin(), written.end(), uint8_t{1});
            m_error = uint64_t(count) * 4 * 16 * 16;
        }
    }

    void PaletteGuide::consider(unsigned scale, std::vector<uint32_t> pixels)
    {
        if (scale < 2 || scale > 16 || source.rgba.empty() || source.rgba.size() != size_t(source.width) * source.height ||
            (!m_written.empty() && m_written.size() != source.rgba.size()) ||
            pixels.size() != source.rgba.size() * scale * scale)
            return;
        std::vector<uint32_t> small(source.rgba.size());
        uint64_t error = 0;
        for (size_t i = 0; i < small.size(); ++i)
        {
            const size_t start = (i / source.width * source.width * scale + i % source.width) * scale;
            unsigned sum[4] = {};
            for (unsigned y = 0; y < scale; ++y)
                for (unsigned x = 0; x < scale; ++x)
                {
                    const uint32_t c = pixels[start + y * source.width * scale + x];
                    for (int ch = 0; ch < 4; ++ch)
                        sum[ch] += (c >> (8 * ch)) & 255;
                }
            const unsigned count = scale * scale;
            for (int ch = 0; ch < 4; ++ch)
                small[i] |= ((sum[ch] + count / 2) / count) << (8 * ch);
            if (m_written.empty() || m_written[i])
                error += distanceSquared(source.rgba[i], small[i]);
            if (error >= m_error)
                return;
        }
        m_error = error;
        m_scale = scale;
        m_small = std::move(small);
        m_hd = std::move(pixels);
    }

    std::vector<uint32_t> PaletteGuide::render()
    {
        // Joint bilateral upsampling. Only the weights depend on the other costume's colours.
        const unsigned width = source.width * m_scale, height = source.height * m_scale;
        const unsigned step = 2 * m_scale;
        for (unsigned y = 0; y < height; ++y)
            for (unsigned x = 0; x < width; ++x)
            {
                const unsigned u = std::max(2 * x + 1, m_scale) - m_scale;
                const unsigned v = std::max(2 * y + 1, m_scale) - m_scale;
                uint32_t &pixel = m_hd[size_t(y) * width + x];
                unsigned sum[4] = {}, total = 0;
                for (unsigned j = 0; j < 2; ++j)
                    for (unsigned i = 0; i < 2; ++i)
                    {
                        const unsigned sx = std::min(u / step + i, source.width - 1);
                        const unsigned sy = std::min(v / step + j, source.height - 1);
                        const size_t at = size_t(sy) * source.width + sx;
                        const unsigned spatial = (i ? u % step : step - u % step) * (j ? v % step : step - v % step);
                        const unsigned weight = spatial * (262144 / (256 + distanceSquared(pixel, m_small[at])));
                        total += weight;
                        for (int ch = 0; ch < 4; ++ch)
                            sum[ch] += weight * ((source.rgba[at] >> (8 * ch)) & 255);
                    }
                pixel = 0;
                for (int ch = 0; ch < 4; ++ch)
                    pixel |= ((sum[ch] + total / 2) / total) << (8 * ch);
            }
        return std::move(m_hd);
    }

    Selection select(const Image &image, uint64_t native, const std::function<bool(uint64_t)> &available,
                     const PaletteGroups &groups)
    {
        Selection result;
        result.base = result.cache = native;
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
        if (result.base == native && result.mips.empty() && !groups.empty())
        {
            std::lock_guard lock(mutex);
            if (const auto *source = find(image))
            {
                if (source->character)
                {
                    for (uint64_t group : names(*source, 0, true))
                        if (groups.contains(group))
                        {
                            result.group = group;
                            break;
                        }
                }
                else
                {
                    Key key = source->key;
                    key.width = image->width;
                    key.height = image->height;
                    if (const auto region = key.regionGroup(); region && groups.contains(region))
                    {
                        result.group = region;
                        result.comparePixels = true;
                        result.written = source->written;
                    }
                }
                if (result.group)
                {
                    result.cache = XXH3_64bits_withSeed(&result.group, sizeof(result.group), native);
                    if (!result.written.empty())
                        result.cache = XXH3_64bits_withSeed(result.written.data(), result.written.size(), result.cache);
                }
            }
        }
        if (!result.mips.empty() || (result.base != native && !image->levels.empty()))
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

    bool filename(const std::filesystem::path &file, uint64_t &id, PaletteGroups *groups)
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
        if (groups && palette)
        {
            if (const auto region = key.regionGroup())
                (*groups)[region].push_back(id);
            key.palette = 0;
            (*groups)[key.id()].push_back(id);
        }
        return true;
    }

    void clearSources()
    {
        std::lock_guard lock(mutex);
        sources.clear();
    }

    void setBackgrounds(std::vector<Page> pages)
    {
        std::erase_if(pages, [](const Page &page) {
            const Record &r = page.record;
            return (r.psm != PSMT8 && r.psm != PSMT4) || !r.width || r.width > 1024 || r.height > 1024 ||
                   r.texels.size() != size_t(r.width) * r.height || partial(r);
        });
        std::lock_guard lock(mutex);
        backgrounds = std::move(pages);
    }

    void decode(bozo::render::Texture &image, unsigned width, unsigned height, const Record &record, uint32_t (&palette)[256])
    {
        if (record.psm == PSMT4)
            std::copy_n(palette, 16, palette + 128);
        bozo::render::packs::decodeRecord(image, width, height, record.psm, record, palette, 0);
    }

    void note(const Image &image, uint64_t tex0, const Record &record, const uint32_t *palette, std::string_view leaf)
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
            source.character = leaf.starts_with("/5/") || leaf.starts_with("/6/");
            source.key.palette = XXH3_64bits(palette, psmEightBit(psm) ? 1024 : 64);
            source.records.push_back(record);
            if (psm == PSMT8 && record.width >= 16 && record.width == (1u << ((tex0 >> 26) & 15)) &&
                record.height >= 16 && record.height % 16 && record.height % 16 <= 12 &&
                record.height < (1u << ((tex0 >> 30) & 15)))
            {
                source.block = tex0 & 0x3fff;
                source.stride = (tex0 >> 15) & 31;
            }
        }
        else
        {
            if (image->rgba.size() != size_t(record.width) * record.height)
                return;
            source.records.push_back(direct(record.width, record.height, image->rgba));
        }
        std::lock_guard lock(mutex);
        remember(std::move(source), image, palette);
    }

    Image overPrevious(const Image &image, const Image &previous)
    {
        std::lock_guard lock(mutex);
        auto *front = find(image);
        const auto *back = find(previous);
        if (!front || !front->upload || !back || back->key.bits != front->key.bits ||
            image->rgba.size() != front->written.size() || back->records.front().texels.size() != front->written.size() ||
            previous->width != image->width || previous->height != image->height)
            return image;
        Partial &upload = *front->upload;
        if (upload.combined && upload.previous.lock() == previous)
            return upload.combined;
        const auto &old = back->records.front().texels;
        const auto &fresh = front->records.front().texels;
        std::vector<uint8_t> indices(fresh.size());
        auto merged = std::make_shared<bozo::render::Texture>(*image);
        bool added = false, incomplete = false;
        for (size_t i = 0; i < fresh.size(); ++i)
        {
            if (front->written[i] || (old[i] & 128))
                indices[i] = fresh[i];
            else
            {
                indices[i] = old[i];
                added = true;
            }
            if (indices[i] & 0x70)
                return image;
            incomplete |= (indices[i] & 128) != 0;
            merged->rgba[i] = upload.palette[indices[i] & 15];
        }
        if (!added)
            return image;
        merged->key = XXH3_64bits_withSeed(indices.data(), indices.size(), image->key);
        Source source;
        source.key = front->key;
        if (!incomplete)
            source.written = front->written;
        source.records.push_back({PSMT4, image->width, image->height, std::move(indices)});
        upload.previous = previous;
        upload.combined = merged;
        remember(std::move(source), merged, upload.palette);
        return merged;
    }

    void join(const Image &image, const Image &base, const std::vector<Image> &levels)
    {
        std::lock_guard lock(mutex);
        const auto *first = find(base);
        if (!first || (first->records.front().psm == PSMCT32 && image->rgba.size() != size_t(image->width) * image->height))
            return;
        Source source;
        source.key = first->key;
        source.character = first->character;
        if (!first->upload)
            source.written = first->written;
        const bool indexed = psmIndexed(source.key.bits & 63);
        source.records.push_back(indexed ? first->records.front() : direct(image->width, image->height, image->rgba));
        for (size_t n = 0; n < levels.size(); ++n)
        {
            const auto &level = levels[n];
            const auto *part = find(level);
            if (!part || part->upload || (part->key.bits & 63) != (source.key.bits & 63))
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
        source.character = first->character;
        const unsigned psm = source.key.bits & 63;
        if (psmIndexed(psm))
        {
            std::vector<uint8_t> indices;
            indices.reserve(size_t(image->width) * image->height);
            for (unsigned y = 0; y < image->height; ++y)
            {
                const size_t offset = size_t(top + y) * base->width + left;
                const auto *row = first->records.front().texels.data() + offset;
                indices.insert(indices.end(), row, row + image->width);
                if (!first->written.empty())
                {
                    const auto *mask = first->written.data() + offset;
                    source.written.insert(source.written.end(), mask, mask + image->width);
                }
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
