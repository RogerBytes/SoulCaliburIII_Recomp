#pragma once

#include "sc3_storage.h"

namespace sc3::memory
{
    template <class Byte>
    inline Byte *view(Byte *ram, uint32_t offset, uint32_t count)
    {
#ifdef SC3_NATIVE_MEMORY
        if (enabled)
        {
            using Owner = std::conditional_t<std::is_const_v<Byte>, const Storage, Storage>;
            return reinterpret_cast<Owner *>(ram)->span(offset, count);
        }
#endif
        (void)count;
        return ram + offset;
    }

    template <class Byte>
    inline Byte *at(Byte *ram, uint32_t offset, uint32_t count = 1)
    {
        auto *p = view(ram, offset, count);
#ifdef SC3_NATIVE_MEMORY
        if (!p)
            throw std::out_of_range("SC3 non-contiguous memory view");
#endif
        return p;
    }

    inline void read(const uint8_t *ram, uint32_t offset, void *dest, uint32_t count)
    {
        if (!count)
            return;
        if (const auto *p = view(ram, offset, count))
            std::memcpy(dest, p, count);
#ifdef SC3_NATIVE_MEMORY
        else
        {
            auto *out = static_cast<uint8_t *>(dest);
            reinterpret_cast<const Storage *>(ram)->visit(offset, count, [&](const uint8_t *p, uint32_t n) {
                std::memcpy(out, p, n);
                out += n;
            });
        }
#endif
    }

    template <class T>
    inline T load(const uint8_t *ram, uint32_t offset)
    {
        T v;
        read(ram, offset, &v, sizeof(v));
        return v;
    }

    inline void write(uint8_t *ram, uint32_t offset, const void *src, uint32_t count)
    {
        if (!count)
            return;
        if (auto *p = view(ram, offset, count))
            std::memcpy(p, src, count);
#ifdef SC3_NATIVE_MEMORY
        else
        {
            auto *from = static_cast<const uint8_t *>(src);
            reinterpret_cast<Storage *>(ram)->visit(offset, count, [&](uint8_t *p, uint32_t n) {
                std::memcpy(p, from, n);
                from += n;
            });
        }
#endif
    }
}
