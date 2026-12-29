#pragma once

#include <iterator>

#include "bozo/recomp.h"
#include "bozo/decomp/call.h"

namespace sc3::decomp
{
    template<uint32_t Address>
    struct Global {};

    struct Memory
    {
#ifdef SC3_NATIVE_MEMORY
        using Binding = sc3::memory::Storage::Binding;
#else
        struct Binding
        {
            uint8_t *direct;
            const void *owner() const { return nullptr; }
            uintptr_t position() const { return reinterpret_cast<uintptr_t>(direct); }
            const uint8_t *read() const { return direct; }
            uint8_t *write() const { return direct; }
        };
#endif
        struct Store
        {
            Binding target;
            uint32_t size;
            uint8_t bytes[16];
        };

        uint8_t *ram;
        bool valid = true;
        Store stores[16];
        size_t count = 0;

        explicit Memory(uint8_t *data) : ram(data) {}

        uint8_t *destination(const Store &store) const { return store.target.write(); }
        bool matches() const;
        void commit() const;

        template <typename T>
        T inspect(T &field) const
        {
            return sample<T>(fieldBinding(field));
        }

        template <typename T>
        void assign(T &field, T value)
        {
            static_assert(sizeof(T) <= sizeof(Store::bytes));
            if (valid)
                stage(fieldBinding(field), &value, sizeof(T));
        }

        template <typename T, uint32_t Address>
        T read(Global<Address> field)
        {
            if (auto *data = global<T>(field))
                return sample<T>(fieldBinding(*data));
            return read<T>(Address);
        }

        template <typename T, uint32_t Address>
        void write(Global<Address> field, T value)
        {
            static_assert(sizeof(T) <= sizeof(Store::bytes));
            if (auto *data = global<T>(field))
            {
                if (valid)
                    stage(fieldBinding(*data), &value, sizeof(T));
                return;
            }
            write<T>(Address, value);
        }

        template <typename T>
        T read(uint32_t address)
        {
            T value{};
            visit(address, sizeof(T), [&](Binding source, uint32_t offset, uint32_t size) {
                auto *out = reinterpret_cast<uint8_t *>(&value) + offset;
                std::memcpy(out, source.read(), size);
                if (count)
                    forwardStores(source, out, size);
            });
            return value;
        }

        template <typename T>
        void write(uint32_t address, T value)
        {
            static_assert(sizeof(T) <= sizeof(Store::bytes));
            visit(address, sizeof(T), [&](Binding target, uint32_t offset, uint32_t size) {
                stage(target, reinterpret_cast<const uint8_t *>(&value) + offset, size);
            });
        }

    private:
        template <typename F>
        void visit(uint32_t address, uint32_t size, F fn)
        {
            for (uint32_t offset = 0; valid && offset < size;)
            {
                uint32_t n = size - offset;
                const Binding part = bind(address + offset, n);
                if (!valid)
                    return;
                fn(part, offset, n);
                offset += n;
            }
        }

        template<typename T, uint32_t Address>
        uint8_t *global(Global<Address>)
        {
#ifdef SC3_NATIVE_MEMORY
            if (sc3::memory::enabled && !bozo::decomp::g_nativeAt)
                return reinterpret_cast<sc3::memory::Storage *>(ram)->global<Address, sizeof(T)>();
#endif
            return nullptr;
        }

        template <typename T>
        static Binding fieldBinding(T &field)
        {
            Binding result{};
            result.direct = reinterpret_cast<uint8_t *>(&field);
            return result;
        }

        template <typename T>
        T sample(Binding source) const
        {
            if (!valid)
                return {};
            T value;
            std::memcpy(&value, source.read(), sizeof(T));
            if (count)
                forwardStores(source, &value, sizeof(T));
            return value;
        }

        Binding bind(uint32_t address, uint32_t &size);
        void forwardStores(Binding source, void *value, uint32_t size) const;
        void stage(Binding target, const void *value, uint32_t size);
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
