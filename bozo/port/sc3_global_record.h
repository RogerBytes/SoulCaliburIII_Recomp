#pragma once

#include "sc3_memory.h"

#include <type_traits>

namespace sc3::memory
{
    template <class T, uint32_t Base>
    inline T &globalRecord(uint8_t *ram)
    {
        static_assert(std::is_trivially_copyable_v<T> && std::is_standard_layout_v<T>);
        static_assert(Base % alignof(T) == 0);
#ifdef SC3_NATIVE_MEMORY
        if (enabled)
        {
            auto *storage = reinterpret_cast<Storage *>(ram);
            auto *bytes = storage->dataField<Base - dataBase, sizeof(T)>();
            if (!bytes)
                throw std::out_of_range("SC3 global record crosses storage boundary");
            return *reinterpret_cast<T *>(bytes);
        }
#endif
        return *reinterpret_cast<T *>(ram + Base);
    }

    template <class T, uint32_t Base>
    inline const T &globalRecord(const uint8_t *ram)
    {
        return globalRecord<T, Base>(const_cast<uint8_t *>(ram));
    }
}
