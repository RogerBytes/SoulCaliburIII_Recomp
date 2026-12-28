#pragma once

#include <iterator>

#include "bozo/recomp.h"
#include "bozo/decomp/call.h"

namespace sc3::decomp
{
    struct Memory
    {
        struct Store
        {
            uint32_t address;
            uint32_t size;
            uint8_t bytes[16];
        };

        uint8_t *ram;
        bool valid = true;
        Store stores[16];
        size_t count = 0;

        explicit Memory(uint8_t *data) : ram(data) {}

        uint8_t *destination(const Store &store) const
        {
            return bozo::decomp::at(ram, store.address, store.size);
        }

        bool matches() const;
        void commit() const;
        void forwardStores(uint32_t address, void *value, uint32_t size) const;

        template <typename T>
        bool mapped(uint32_t address) const
        {
#ifdef SC3_NATIVE_MEMORY
            if (sc3::memory::enabled && address < bozo::kRamSize)
                return reinterpret_cast<const sc3::memory::Storage *>(ram)->span(address, sizeof(T)) != nullptr;
#endif
            return address <= bozo::kRamSize - sizeof(T) ||
                   address - bozo::kScratchpadAt <= bozo::kScratchpadSize - sizeof(T);
        }

        template <typename T>
        T read(uint32_t address)
        {
            if (!valid || !mapped<T>(address) || (count && bozo::decomp::g_nativeAt))
            {
                valid = false;
                return {};
            }
            T value;
#ifdef SC3_NATIVE_MEMORY
            if (sc3::memory::enabled && address < bozo::kRamSize && !bozo::decomp::g_nativeAt)
                value = sc3::memory::load<T>(ram, address);
            else
#endif
                value = bozo::decomp::load<T>(ram, address);
            if (count)
                forwardStores(address, &value, sizeof(T));
            return value;
        }

        template <typename T>
        void write(uint32_t address, T value)
        {
            static_assert(sizeof(T) <= sizeof(Store::bytes));
            if (!valid || !mapped<T>(address))
            {
                valid = false;
                return;
            }
            for (size_t i = 0; i < count; ++i)
            {
                Store &prior = stores[i];
                if (address >= prior.address && address + sizeof(T) <= prior.address + prior.size)
                {
                    std::memcpy(prior.bytes + (address - prior.address), &value, sizeof(T));
                    return;
                }
                if (address < prior.address + prior.size && prior.address < address + sizeof(T))
                {
                    valid = false;
                    return;
                }
            }
            if (count == std::size(stores))
            {
                valid = false;
                return;
            }
            Store &store = stores[count++];
            store.address = address;
            store.size = sizeof(T);
            std::memcpy(store.bytes, &value, store.size);
        }
    };

    using Original = void (*)(uint8_t *, R5900Context *, Runtime *, uint32_t);
    using Leaf = void (*)(Memory &, R5900Context &);
    void heapHeader(Memory &memory, R5900Context &cpu, uint32_t tag);
    void unlinkHeapBlock(Memory &memory, R5900Context &cpu);
    void advanceHeapCursor(Memory &memory, R5900Context &cpu);
    void resetHeap(Memory &memory, R5900Context &cpu);
    void colourLerp(Memory &memory, R5900Context &cpu);
    void run(uint32_t address, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t entry, Original original, Leaf leaf);
}
