#pragma once

#include "sc3_draw_data.h"

#include <array>

namespace sc3::memory
{
    class MeshCommand : private DrawData<const uint8_t>
    {
    public:
        MeshCommand(const uint8_t *ram, uint32_t address) : DrawData(ram, address) {}

        uint32_t rawPart() const { return field<uint32_t>(0x14); }
        uint32_t qwords() const { return field<uint32_t>(0) >> 16; }

        void relocatedParts(uint32_t offset, auto visit) const
        {
            auto current = *this;
            current.base = ramOffset(base);
            for (unsigned n = 0; n < 65536; ++n)
            {
                const auto word = current.field<uint32_t>(0);
                const uint32_t command = word & 0xff, size = (word >> 8) & 0xff;
                if (!command || !size)
                    break;
                if (command == 2 || command == 5)
                {
                    const bool chain = command == 5;
                    const uint32_t part = chain ? current.field<uint32_t>(4) : current.rawPart();
                    visit(ramOffset(part + offset), chain);
                }
                current.base += size;
            }
        }
    };

    class MeshTextureCommand
    {
        const uint8_t *ram;
        uint32_t base;

        uint32_t word(uint32_t address) const { return load<uint32_t>(ram, ramOffset(address) & ~3u); }

    public:
        MeshTextureCommand(const uint8_t *ram, uint32_t address) : ram(ram), base(address) {}

        uint32_t gifTarget() const { return word(base - 8); }
        uint32_t depthTarget() const { return word(base - 4); }
        uint32_t frameBits() const { return word(word(base + 8)); }
        uint32_t frameTarget(uint32_t index) const { return word(word(base + 4) + index * 4); }
    };

    class BonePalette : private DrawData<const uint8_t>
    {
        uint32_t matrices;

    public:
        BonePalette(const uint8_t *ram, uint32_t matrices, uint32_t indices) : DrawData(ram, indices), matrices(matrices) {}

        std::array<uint32_t, 16> matrix(uint32_t slot) const
        {
            const uint32_t address = matrices + 64u * field<uint8_t>(slot);
            std::array<uint32_t, 16> result;
            for (unsigned i = 0; i < result.size(); ++i)
                result[i] = load<uint32_t>(ram, fieldOffset<4>(address + 4 * i));
            return result;
        }
    };

    class MeshMarker : private DrawData<uint8_t>
    {
    public:
        MeshMarker(uint8_t *ram, uint32_t cursor) : DrawData(ram, cursor) {}

        void append()
        {
            setField<uint32_t>(0, 0x10000000);
            setField<uint32_t>(4, 0);
            setField<uint32_t>(8, 0);
            setField<uint32_t>(12, 0);
            base += 16;
        }
        uint32_t cursor() const { return base; }
    };

    class ClipEntry : private DrawData<const uint8_t>
    {
    public:
        ClipEntry(const uint8_t *ram, uint32_t next) : DrawData(ram, next - 16) {}

        uint32_t flags() const { return field<uint32_t>(0); }
        uint32_t part() const { return ramOffset(field<uint32_t>(4)); }
        uint32_t qwords() const { return field<uint32_t>(8); }
    };

    class ClippedVertices : private DrawData<const uint8_t>
    {
    public:
        ClippedVertices(const uint8_t *ram, uint32_t address) : DrawData(ram, address) {}

        void read(uint32_t index, auto &vertex) const
        {
            const uint32_t start = index * 0x50;
            const auto copy = [&](auto &values, uint32_t offset)
            {
                for (float &v : values)
                {
                    v = field<float>(start + offset);
                    offset += 4;
                }
            };
            copy(vertex.st, 0);
            copy(vertex.colour, 0x10);
            copy(vertex.position, 0x20);
            vertex.flags = field<uint32_t>(start + 0x2c);
            copy(vertex.normal, 0x30);
        }
    };

    class StrandPacket : private DrawData<const uint8_t>
    {
        std::array<uint32_t, 4> quad(uint32_t offset) const
        {
            return {field<uint32_t>(offset), field<uint32_t>(offset + 4), field<uint32_t>(offset + 8), field<uint32_t>(offset + 12)};
        }

    public:
        StrandPacket(const uint8_t *ram, uint32_t cnt) : DrawData(ram, cnt - 16) {}

        uint32_t reference() const { return field<uint32_t>(0); }
        uint32_t material() const { return field<uint32_t>(4); }
        auto tag() const { return quad(0x20); }
        auto value(uint32_t index) const { return quad(0x30 + index * 16); }
    };
}
