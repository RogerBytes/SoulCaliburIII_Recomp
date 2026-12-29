#pragma once

#include <iterator>
#include <memory>

#include "bozo/recomp.h"
#include "bozo/decomp/call.h"

namespace sc3::decomp
{
    template<uint32_t Address>
    struct Global {};

    template<uint32_t Offset>
    using Scratchpad = Global<bozo::kScratchpadAt + Offset>;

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

        class PendingStores
        {
            static constexpr size_t localCount = 16;
            Store local[localCount];
            std::unique_ptr<Store[]> extra;

        public:
            static constexpr size_t capacity = 128;

            Store &operator[](size_t i)
            {
                if (i < localCount)
                    return local[i];
                if (!extra)
                    extra = std::make_unique_for_overwrite<Store[]>(capacity - localCount);
                return extra[i - localCount];
            }

            const Store &operator[](size_t i) const
            {
                return i < localCount ? local[i] : extra[i - localCount];
            }
        };

        uint8_t *ram;
        bool valid = true;
        PendingStores stores;
        size_t count = 0;

        explicit Memory(uint8_t *data) : ram(data) {}

        struct View
        {
            Binding start;
            uint32_t size;
            uint32_t fallback;

            bool bound() const { return start.direct || start.owner(); }

            Binding at(uint32_t offset) const
            {
                Binding part = start;
#ifdef SC3_NATIVE_MEMORY
                if (part.page)
                    part.offset += offset;
                else
#endif
                    part.direct += offset;
                return part;
            }
        };

        View view(uint32_t address, uint32_t size);

        template<uint32_t Size, uint32_t Address>
        View view(Global<Address> field)
        {
            if (auto *data = global<uint8_t[Size]>(field))
                return {fieldBinding(*data), Size, 0};
            return view(Address, Size);
        }

        template <typename T>
        T read(const View &object, uint32_t offset)
        {
            if (!contains(object, offset, sizeof(T)))
                return {};
            if (!object.bound())
                return read<T>(object.fallback + offset);
            return sample<T>(object.at(offset));
        }

        template <typename T>
        void write(const View &object, uint32_t offset, T value)
        {
            static_assert(sizeof(T) <= sizeof(Store::bytes));
            if (!contains(object, offset, sizeof(T)))
                return;
            if (!object.bound())
                return write<T>(object.fallback + offset, value);
            stage(object.at(offset), &value, sizeof(T));
        }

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
        bool contains(const View &object, uint32_t offset, uint32_t size)
        {
            valid = valid && offset <= object.size && size <= object.size - offset;
            return valid;
        }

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
            constexpr uint32_t offset = Address - bozo::kScratchpadAt;
            if constexpr (offset < bozo::kScratchpadSize)
            {
                if (bozo::decomp::g_nativeAt || sizeof(T) > bozo::kScratchpadSize - offset)
                    return nullptr;
                constexpr uint32_t at = bozo::kScratchpadInFlat + offset;
#ifdef SC3_NATIVE_MEMORY
                if (sc3::memory::enabled)
                    return reinterpret_cast<sc3::memory::Storage *>(ram)->span(at, sizeof(T));
#endif
                return ram + at;
            }
#ifdef SC3_NATIVE_MEMORY
            else if (sc3::memory::enabled && !bozo::decomp::g_nativeAt)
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
    void copyMeshLights(Memory &memory, R5900Context &cpu);
    void pushRing16(Memory &memory, R5900Context &cpu);
    void popRing16(Memory &memory, R5900Context &cpu);
    void heapHeader(Memory &memory, R5900Context &cpu, uint32_t tag);
    void unlinkHeapBlock(Memory &memory, R5900Context &cpu);
    void advanceHeapCursor(Memory &memory, R5900Context &cpu);
    void resetHeap(Memory &memory, R5900Context &cpu);
    void colourLerp(Memory &memory, R5900Context &cpu);
    void run(uint32_t address, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t entry, Original original, Leaf leaf);
}
