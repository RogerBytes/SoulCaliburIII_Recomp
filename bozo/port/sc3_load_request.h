#pragma once

#include "sc3_ram.h"

#include <optional>

namespace sc3::loads
{
    constexpr uint32_t sectorBytes = 2048;

    struct FileRequest
    {
        uint32_t partition, position, destination;
    };

    struct DiscRead
    {
        uint32_t lbn, sectors, buffer;

        DiscRead(uint32_t first, uint32_t count, uint32_t address)
            : lbn(first), sectors(count), buffer(memory::ramOffset(address)) {}

        bool fits() const { return sectors <= (kRamBytes - buffer) / sectorBytes; }
        uint32_t bytes() const { return sectors * sectorBytes; }
    };

    struct ModelCopy
    {
        uint32_t to, from, size;

        ModelCopy(uint32_t target, uint32_t source, uint32_t bytes)
            : to(memory::ramOffset(target)), from(memory::ramOffset(source)), size(bytes) {}

        bool tracked() const
        {
            return size >= 0x1000 && size < kRamBytes && size <= kRamBytes - to && size <= kRamBytes - from;
        }
    };

    struct OlkIndex
    {
        int64_t firstSector = -1;
        uint32_t destination = 0, position = 0;
        bool pending = false;

        void request(FileRequest file)
        {
            if (file.partition == 1 && firstSector < 0)
            {
                destination = file.destination;
                position = file.position;
                pending = true;
            }
        }

        void locate(DiscRead read)
        {
            if (firstSector < 0 && pending && read.sectors && read.fits() &&
                read.buffer == memory::ramOffset(destination) && position % sectorBytes == 0)
                firstSector = static_cast<int64_t>(read.lbn) - position / sectorBytes;
        }

        std::optional<uint64_t> offset(DiscRead read) const
        {
            if (firstSector < 0 || read.lbn < firstSector || !read.sectors || !read.fits())
                return {};
            return static_cast<uint64_t>(read.lbn - firstSector) * sectorBytes;
        }
    };
}
