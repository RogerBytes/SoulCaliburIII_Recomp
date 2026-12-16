#include "../bozo/port/sc3_texture_pack.h"
#include "../bozo/port/sc3_recolour.h"
#include "bozo/render/png_write.h"
#include "bozo/render/texture_replace.h"

#include <cassert>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <thread>

namespace sc3::texture_dump
{
    void write(const bozo::render::Texture &) {}
    bool exportStopping() { return false; }
}

static std::filesystem::path writeTexture(const char *folder, const sc3::TexturePtr &texture, uint32_t colour)
{
    char name[24];
    std::snprintf(name, sizeof(name), "%016llx.png", static_cast<unsigned long long>(bozo::render::textureIdentity(*texture)));
    const uint32_t pixels[] = {colour, colour, colour, colour};
    std::filesystem::create_directories(folder);
    const auto path = std::filesystem::path(folder) / name;
    assert(bozo::render::writePng(path.string(), reinterpret_cast<const uint8_t *>(pixels), 2, 2, true));
    return path;
}

static void writeBc7(std::filesystem::path path)
{
    uint32_t dds[37 + 8] = {};
    dds[0] = 0x20534444;
    dds[1] = 124;
    dds[3] = dds[4] = dds[7] = 2;
    dds[19] = 32;
    dds[20] = 4;
    dds[21] = 0x30315844;
    dds[32] = 98;
    dds[33] = 3;
    dds[35] = 1;
    dds[37] = dds[41] = 0x40; // BC7 mode 6 with zero endpoints at both mip levels.
    std::ofstream out(path.replace_extension(".DDS"), std::ios::binary);
    out.write(reinterpret_cast<const char *>(dds), sizeof(dds));
    assert(out);
}

static sc3::TexturePtr replacement(const sc3::TexturePtr &source)
{
    using namespace std::chrono;
    const auto deadline = steady_clock::now() + seconds(5);
    for (;;)
    {
        bool loading = false;
        auto copy = bozo::render::TextureReplacements::instance().find(source, loading);
        if (!loading)
            return copy;
        assert(steady_clock::now() < deadline);
        std::this_thread::sleep_for(milliseconds(1));
    }
}

int main()
{
    using namespace bozo::render::packs;
    using sc3::TextureKeys;
    TextureKeys pack;
    TextureKeys::List list;
    std::vector<TextureRecord> records = {{PSMT4, 1, 1, {0}}, {PSMCT32, 16, 1, std::vector<uint8_t>(64)}};
    list.records = &records;
    list.sources.assign(16, 0xffffffffu);
    list.sources[0] = 0;
    auto &key = list.keys.emplace_back();
    key.tex0 = uint64_t{PSMT4} << 20;
    key.width = key.height = 1;
    key.firstEntry = 1u << 31;
    key.paletteEntries = 16;
    key.palette = 1;
    list.byKey.emplace(key.tex0 ^ 2u ^ (1u << 17), 0);
    TextureKeys::Entry entry{&list};
    uint8_t ram[] = {1, 2, 3, 4};
    TextureKeys::GameData game{ram, 0, 0, 4, 0, 1};
    auto lookup = [&] { return pack.texture(entry, key.tex0, 1, 1, &game, true); };
    assert(!pack.texture(entry, key.tex0, 1, 1, &game));
    assert(!pack.texture(entry, key.tex0 ^ 6u, 2, 1, &game, true)); // same hash, different texture
    entry.index = 1;
    assert(!lookup());
    entry.index = 0;
    key.palette = 0xffffffffu;
    assert(!lookup());
    key.palette = 1;
    assert(lookup()->rgba[0] == 0x04030201);
    ram[0] = 5;
    ++game.upload;
    assert(lookup()->rgba[0] == 0x04030205);
    ram[0] = 6;
    pack.forgetLive();
    assert(lookup()->rgba[0] == 0x04030206);

    const auto base = pack.texture(entry, key.tex0, 1, 1, nullptr, true);
    const auto source = lookup();
    sc3::recolour::install();
    auto &replacements = bozo::render::TextureReplacements::instance();
    writeTexture("first", base, 0x10101010u);
    const auto path = writeTexture("second", base, 0x20202020u);
    replacements.setFolder("first");
    const auto first = replacement(source);
    assert(first && first->rgba[0] == 0x14131216u);
    assert(first->levels.size() == 1 && first->levels[0] == source->rgba);
    assert(replacement(source) == first);

    replacements.setFolder("second");
    const auto second = replacement(source);
    assert(second && second->rgba[0] == 0x24232226u);
    writeTexture("second", first, 0x40404040u);
    std::filesystem::remove(path);
    assert(replacements.rescan());
    assert(!replacement(source));
    auto addedPath = writeTexture("second", base, 0x30303030u);
    std::filesystem::rename(path, addedPath.replace_extension(".PNG"));
    assert(replacements.rescan());
    const auto added = replacement(source);
    assert(added && added->rgba[0] == 0x34333236u);
    writeBc7(path);
    assert(replacements.rescan());
    const auto dds = replacement(source);
    assert(dds && dds->rgba == std::vector<uint32_t>(4, source->rgba[0]));
    writeTexture("second", source, 0x50505050u);
    assert(replacements.rescan());
    const auto direct = replacement(source);
    assert(direct && direct->rgba[0] == 0x50505050u);
}
