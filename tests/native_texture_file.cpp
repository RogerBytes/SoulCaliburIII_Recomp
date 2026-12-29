#include "sc3_picture_source.h"
#include "sc3_texture_file.h"

#include <cassert>
#include <cstring>

static void check(uint8_t *ram)
{
    using namespace sc3;
    using memory::TextureFile;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    constexpr uint32_t base = 0x800000 - 0x10;
    constexpr uint32_t block = kRamBytes - 0x40000 - 0x10;
    const TextureFile file(ram, base);
    uint32_t address = 123;
    assert(!TextureFile(ram, 0xfffff).valid() && TextureFile(ram, 0x100000).valid());
    assert(TextureFile(ram, 0x7ffffff).valid() && !TextureFile(ram, 0x8000000).valid());
    assert(!file.pageBlock(0, address) && address == 123 && !file.firstPageSize().width);
    set(base, uint8_t{2});
    assert(file.needsRelocation());
    set(base, uint8_t{3});
    assert(file.needsRelocation());
    set(base, uint8_t{0});
    set(base + 5, uint8_t{2});
    set(base + 6, uint8_t{99});
    set(base + 7, uint8_t{1});
    assert(!file.needsRelocation() && file.pageCount() == 258);
    set(base + 7, uint8_t{0});
    set(base + 0xc, 0x70003fffu);
    set(kRamBytes + 0x3ffc, block | 0xbu);
    set(kRamBytes, 0x123457u);
    set(base + 0x10, 0x70003ff9u);
    set(kRamBytes + 4, uint16_t{511});
    assert(file.clutBase(1) == 511);
    assert(file.pageBlock(0, address) && address == block);
    assert(file.pageBlock(20, address) && address == 0x123450);
    assert(file.pageBlock(0xffffffffu, address) && address == 0x123450);
    set(block + 0xc, (240u << 16) | 320u);
    set(block + 0x20, (9ull << 26) | (8ull << 30));
    const auto first = file.firstPageSize();
    assert(first.width == 320 && first.height == 240);
    const auto size = file.pageSize(0);
    assert(size.width == 320 && size.height == 240 && size.textureWidth == 512 && size.textureHeight == 256);
    const auto missing = file.pageSize(2);
    assert(!missing.width && !missing.height && missing.textureWidth == 2 && missing.textureHeight == 2);
    set(base + 0xc, 0x80001004u);
    set(0x1000, block | 1u);
    set(0x1004, 0x88776fu);
    assert(file.pageSize(0xffffffffu).width == 320 && file.page(0).block() == 0x887760);

    using memory::AssetRange;
    static_assert(!AssetRange::fromSize(0, 0).contains(0));
    static_assert(!AssetRange::fromSize(kRamBytes - 1, ~0u).contains(kRamBytes - 1));
    static_assert(AssetRange::fromSize(kRamBytes - 1, 1).contains(kRamBytes - 1));
    std::vector<uint8_t> scratch;
    const memory::LoadedAsset copy{ram, block - 8, AssetRange::fromSize(block, 32)};
    assert(!copy.loaded.remaining(block - 1) && !copy.loaded.remaining(block + 32));
    assert(copy.loaded.remaining(block + 8) == 24);
    set(block + 14, 0x1234abcdu);
    const auto *data = copy.bytes(8, 32, scratch);
    assert(data);
    uint32_t word;
    std::memcpy(&word, data + 14, sizeof(word));
    assert(word == 0x1234abcd);
    assert(!copy.bytes(7, 1, scratch) && !copy.bytes(8, 33, scratch));
    assert(copy.bytes(39, 1, scratch) && !copy.bytes(40, 1, scratch));
    const memory::LoadedAsset partial{ram, -8, AssetRange::fromSize(0, 16)};
    assert(!partial.bytes(7, 1, scratch) && partial.bytes(8, 16, scratch));
    const memory::LoadedAsset wrapped{ram, 1, AssetRange::fromSize(0, 16)};
    assert(!wrapped.bytes(~0u, 1, scratch));

    constexpr uint32_t start = 0x900000 - 0x30;
    constexpr uint32_t pixels = 0x980000 - 8;
    const memory::PictureSource picture(ram, start);
    set(start, 0x123ull << 32);
    set(start + 8, 0x50ull);
    set(start + 0x18, 0x51ull);
    set(start + 0x20, (2ull << 32) | 4);
    set(start + 0x28, 0x52ull);
    set(start + 0x30, (2ull << 58) | 1);
    set(start + 0x40, 0x1111111111111111ull);
    set(start + 0x48, 0x2222222222222222ull);
    set(start + 0x50, (2ull << 58) | 1);
    set(start + 0x60, (uint64_t{0x80000000u | pixels} << 32) | 0x30000001u);
    set(pixels, 0x3333333333333333ull);
    set(pixels + 8, 0x4444444444444444ull);
    assert(picture.upload(0x50, 0x123, 4, 2).empty());
    assert(picture.upload(0x60, 0x123, 4, 2).empty());
    assert(picture.upload(0x6f, 0x123, 4, 2).empty());
    assert(picture.upload(0x70, 0x123, 8, 1).empty());
    assert(picture.upload(0x70, 0x124, 4, 2).empty());
    const auto pieces = picture.upload(0x70, 0x123, 4, 2);
    assert((pieces == live::Pieces{{start + 0x40, 16}, {pixels, 16}}));
    const auto texels = picture.texels(pieces, 32);
    assert(texels.size() == 32);
    for (unsigned i = 0; i < 32; ++i)
        assert(texels[i] == 0x11 * (1 + i / 8));
    assert(picture.texels(pieces, 27).size() == 27);
    assert(picture.texels({{kRamBytes - 8, 16}}, 16).empty());
    const auto hash = picture.hash(pieces);
    set(pixels + 8, 1ull);
    assert(hash != picture.hash(pieces));
    set(start + 0x10, 1ull << 32);
    assert(picture.upload(0x70, 0x123, 4, 2).empty());
    set(start + 0x10, 0ull);
    set(start + 0x60, (uint64_t{kRamBytes - 8} << 32) | 0x30000001u);
    assert(picture.upload(0x70, 0x123, 4, 2).empty());
    set(start + 0x30, (2ull << 58) | 2);
    assert(picture.upload(0x50, 0x123, 4, 2).empty());
    assert(!picture.byteCount(~0u, ~0u) && !picture.byteCount(0, 1));

    constexpr uint32_t end = kRamBytes - 0x40;
    const memory::PictureSource last(ram, end);
    set(end, 0x123ull << 32);
    set(end + 8, 0x50ull);
    set(end + 0x10, (1ull << 32) | 4);
    set(end + 0x18, 0x52ull);
    set(end + 0x20, (2ull << 58) | 1);
    set(end + 0x30, 0x1111111111111111ull);
    assert((last.upload(0x40, 0x123, 4, 1) == live::Pieces{{end + 0x30, 16}}));
    assert(last.upload(0x41, 0x123, 4, 1).empty());
}

int main()
{
    std::vector<uint8_t> flat(sc3::kRamBytes + 0x4000);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    const sc3::memory::TextureFile empty(storage.handle(), 0x800000);
    assert(!empty.pageCount() && !storage.heapBytes());
    check(storage.handle());
#endif
}
