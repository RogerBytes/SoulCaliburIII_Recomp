#include "sc3_mesh_header.h"
#include "sc3_mesh_input.h"

#include <cassert>
#include <vector>

static void checkHeader()
{
    using namespace sc3::meshes;
    alignas(16) uint8_t scratch[0x4000]{};
    const auto set = [&](uint32_t at, auto value) { std::memcpy(scratch + at, &value, sizeof(value)); };
    for (unsigned i = 0x100; i < 0x310; i += 4)
        set(i, i);
    set(0x2a0, 2.0f);
    set(0x2a4, 4.0f);
    set(0x2b0, 1.5f);
    set(0x2b4, -2.0f);
    set(0x300, 0.25f);
    set(0x304, -0.5f);
    set(0x1bfc, 0x2222u);
    const auto &state = setup(scratch);
    Header header;
    header.q[4][3] = 51;
    assert(partFlags(scratch) == 0x2222);
    assert(buildHeader(state, true, 0, 23, header));
    assert(header.valid && !header.shine && header.q[0][0] == 0x140 && header.q[3][3] == 0x17c);
    assert(header.f(4, 0) == 3 && header.f(4, 1) == -8 && header.q[4][3] == 51);
    assert(header.q[12][0] == 0x260 && header.q[16][3] == 0x1cc);
    assert(header.q[17][0] == 0x8000 && header.q[17][1] == 0x19f && header.q[17][2] == 23 && header.q[17][3] == 0x1ac);
    assert(header.f(18, 1) == 4 && header.q[18][3] == 0x2ac);
    assert(buildHeader(state, false, kFlagLights | kFlagProgramA, 7, header));
    assert(header.q[0][0] == 0x100 && header.q[4][3] == 0x1ec && header.q[11][3] == 0x25c && !header.q[17][1]);
    assert(buildHeader(state, false, kFlagLights | kFlagLightRows, 7, header));
    for (unsigned i = 0; i < 4; ++i)
        assert(header.q[4 + i][3] == 0x290 + 4 * i && header.q[11][i] == 0x280 + 4 * i);
    assert(buildHeader(state, true, kFlagLights | kFlagNoLights, 7, header));
    assert(!header.q[4][0] && !header.q[4][1] && header.q[4][3] == 0x290);
    assert(buildHeader(state, true, kFlagShineA, 8, header));
    assert(header.shine && header.q[4][0] == 0x2c0 && header.q[7][0] == 0x180 && header.q[11][0] == 0x2f0);
    assert(header.f(12, 0) == -1 && header.f(12, 1) == -2 && header.f(13, 0) == -1.5f && header.f(13, 1) == 0);
    assert(header.q[12][3] == 0x26c && header.q[14][2] == 8);
    const auto old = header;
    assert(!buildHeader(state, false, kFlagShineB, 0, header));
    assert(header.shine && !std::memcmp(old.q, header.q, sizeof(header.q)));

    for (unsigned i = 0x350; i <= 0x388; i += 4)
        set(i, i);
    auto &tx = transfer(scratch);
    assert(tx.matrices == 0x350 && tx.indices == 0x354 && tx.boneCount == 0x358);
    assert(tx.header == 0x368 && tx.material == 0x36c && tx.materialQwords == 0x370);
    assert(tx.start == 0x374 && tx.cursor == 0x378 && tx.pending == 0x384);
    tx.consume();
    assert(!tx.pending && !tx.header && !tx.material && !tx.matrices);
    assert(tx.indices == 0x354 && tx.boneCount == 0x358 && tx.materialQwords == 0x370);
    tx.start = 0x70001000;
    tx.cursor = tx.start + 16;
    assert(!tx.needsFlush(64, 2) && tx.needsFlush(64, 3));
}

static void check(uint8_t *ram)
{
    using namespace sc3;
    const auto set = [&](uint32_t at, auto value) { memory::write(ram, at, &value, sizeof(value)); };
    constexpr uint32_t base = kRamBytes - 0x40000 - 0x10;
    set(base, 0x12341802u);
    set(base + 0x14, 0x80001000u);
    set(base + 0x18, 0x805u);
    set(base + 0x1c, 0x80002000u);
    set(base + 0x20, 2u);
    const memory::MeshCommand commands(ram, 0x80000000u | base);
    assert(commands.rawPart() == 0x80001000u && commands.qwords() == 0x1234);
    std::vector<std::pair<uint32_t, bool>> parts;
    commands.relocatedParts(0x100, [&](uint32_t part, bool chain) { parts.emplace_back(part, chain); });
    assert(parts.size() == 2 && parts[0].first == 0x1100 && !parts[0].second);
    assert(parts[1].first == 0x2100 && parts[1].second);

    const memory::MeshTextureCommand texture(ram, 0x70001003u);
    set(0xff8, 0x1234u);
    set(0xffc, 0x5678u);
    set(0x1004, 0x80001103u);
    set(0x1008, 0x80001201u);
    set(0x1200, 3.0f);
    set(0x110c, 0x9abcu);
    assert(texture.gifTarget() == 0x1234 && texture.depthTarget() == 0x5678);
    assert(texture.frameBits() == std::bit_cast<uint32_t>(3.0f) && texture.frameTarget(3) == 0x9abc);
    set(0x1004, 0x1000u);
    assert(texture.frameTarget(0xffffffffu) == 0x5678);

    set(kRamBytes + 0x3fff, uint8_t{1});
    set(kRamBytes, uint8_t{0});
    const memory::BonePalette palette(ram, base - 64 + 2, 0x70003fff);
    for (unsigned i = 0; i < 32; ++i)
        set(base - 64 + i * 4, 0x7fc00000u + i);
    for (unsigned i = 0; i < 16; ++i)
    {
        assert(palette.matrix(0)[i] == 0x7fc00010u + i);
        assert(palette.matrix(1)[i] == 0x7fc00000u + i);
    }
    set(base, 0x123u);
    set(base + 4, 0x80002340u);
    set(base + 8, 0x80u);
    const memory::ClipEntry entry(ram, base + 16);
    assert(entry.flags() == 0x123 && entry.part() == 0x2340 && entry.qwords() == 0x80);
    for (unsigned i = 0; i < 16; ++i)
        set(base + 4 * i, float(i + 1));
    set(base + 44, 0xfedcba98u);
    struct Vertex
    {
        float st[2], colour[4], position[3], normal[3];
        uint32_t flags;
    } vertex{};
    memory::ClippedVertices(ram, base - 0x50).read(1, vertex);
    assert(vertex.st[1] == 2 && vertex.colour[3] == 8 && vertex.position[2] == 11);
    assert(vertex.flags == 0xfedcba98 && vertex.normal[2] == 15);

    memory::MeshMarker marker(ram, 0x70003ff5);
    marker.append();
    assert(marker.cursor() == 0x70004005 && memory::load<uint32_t>(ram, kRamBytes + 0x3ff4) == 0x10000000);
    assert(memory::load<uint32_t>(ram, kRamBytes) == 0);
    set(kRamBytes + 0x3fe0, 0x30000003u);
    set(kRamBytes + 0x3fe4, 0x1234u);
    set(kRamBytes, 0x4003u);
    set(kRamBytes + 0x1c, 0x321u);
    const memory::StrandPacket packet(ram, 0x70003ff0);
    assert(packet.reference() == 0x30000003 && packet.material() == 0x1234);
    assert(packet.tag()[0] == 0x4003 && packet.value(0)[3] == 0x321);
}

int main()
{
    checkHeader();
    std::vector<uint8_t> flat(sc3::kRamBytes + 0x4000);
    check(flat.data());
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
    sc3::memory::Storage storage;
    const sc3::memory::BonePalette empty(storage.handle(), 0x800000, 0x900000);
    assert(!empty.matrix(0)[0] && !storage.heapBytes());
    check(storage.handle());
#endif
}
