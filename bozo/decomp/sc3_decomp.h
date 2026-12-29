#pragma once

#include <algorithm>
#include <iterator>
#include <memory>
#include <vector>

#include "bozo/recomp.h"
#include "bozo/decomp/call.h"
#include "../port/sc3_records.h"

namespace sc3::decomp
{
    enum class Section { Data, Scratchpad };

    template<Section Area, uint32_t Offset>
    struct Field
    {
        static_assert(Offset < (Area == Section::Data ? memory::dataSize : bozo::kScratchpadSize));

        static constexpr uint32_t guestAddress()
        {
            return (Area == Section::Data ? memory::dataBase : bozo::kScratchpadAt) + Offset;
        }

        static void writeAddress(R5900Context &cpu, unsigned reg)
        {
            setRegU32(&cpu, reg, guestAddress());
        }

        static void writeBase(R5900Context &cpu, unsigned reg)
        {
            setRegU32(&cpu, reg, (guestAddress() + 0x8000u) & 0xffff0000u);
        }
    };

    template<uint32_t Offset>
    using DataField = Field<Section::Data, Offset>;

    template<uint32_t Offset>
    using FrameField = DataField<memory::frameBase - memory::dataBase + Offset>;

    template<uint32_t Offset>
    using HeapField = DataField<memory::heapStateBase - memory::dataBase + Offset>;

    template<uint32_t Offset>
    using Scratchpad = Field<Section::Scratchpad, Offset>;

    inline constexpr uint64_t skipCall = uint64_t{1} << 32;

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
        uint64_t transfer = 0;
        PendingStores stores;
        size_t count = 0;

        explicit Memory(uint8_t *data) : ram(data) {}

        struct View
        {
            struct Segment
            {
                Binding start;
                uint32_t end;
            };

            Binding start;
            uint32_t size;
            uint32_t fallback;
            std::vector<Segment> segments{};

            bool bound() const { return start.direct || start.owner(); }

            static Binding shifted(Binding part, uint32_t offset)
            {
#ifdef SC3_NATIVE_MEMORY
                if (part.page)
                    part.offset += offset;
                else
#endif
                    part.direct += offset;
                return part;
            }
        };

        struct BoundSpan
        {
            uint8_t *ram = nullptr;
            uint32_t base = 0;
            uint32_t size = 0;
            Binding start{};
        };
        struct Bindings
        {
            BoundSpan frame, record;
            uint32_t skippedBytes = 0;
        };
        Bindings *bindings = nullptr;

        uint32_t linkBase(const R5900Context &cpu) const
        {
            return cpu.pc + (bindings ? bindings->skippedBytes : 0u);
        }

        View frame(const R5900Context &cpu, int32_t displacement, uint32_t size);
        View record(const R5900Context &cpu, unsigned reg, int32_t displacement, uint32_t size);
        View record(uint32_t base, int32_t displacement, uint32_t size);
        View view(uint32_t address, uint32_t size);

        struct AlignedView : View
        {
            uint32_t lane;
        };

        template<uint32_t Width>
        AlignedView aligned(uint32_t base, uint32_t skew, int32_t displacement, uint32_t size)
        {
            static_assert(Width == 4 || Width == 8 || Width == 16);
            constexpr uint32_t mask = Width - 1;
            const uint32_t address = base + skew;
            return {record(address & ~mask, displacement, size), address & mask};
        }

        template<uint32_t Width>
        AlignedView aligned(const R5900Context &cpu, unsigned reg, uint32_t skew, int32_t displacement, uint32_t size)
        {
            return aligned<Width>(getRegU32(&cpu, reg), skew, displacement, size);
        }

        template<uint32_t Size, Section Area, uint32_t Offset>
        View view(Field<Area, Offset> field)
        {
            return indexed<Size>(field, 0);
        }

        template<uint32_t Size, Section Area, uint32_t Offset>
        View indexed(Field<Area, Offset> field, uint32_t index)
        {
            if (auto *data = global<uint8_t[Size]>(field, index))
                return {fieldBinding(*data), Size, 0};
            return view(field.guestAddress() + index, Size);
        }

        template <typename T>
        T read(const View &object, uint32_t offset)
        {
            if (!contains(object, offset, sizeof(T)))
                return {};
            if (!object.bound())
                return read<T>(object.fallback + offset);
            if (object.segments.empty())
                return sample<T>(View::shifted(object.start, offset));
            T value{};
            visit(object, offset, sizeof(T), [&](Binding source, uint32_t at, uint32_t n) {
                sampleBytes(source, reinterpret_cast<uint8_t *>(&value) + at, n);
            });
            return value;
        }

        template <typename T>
        void write(const View &object, uint32_t offset, T value)
        {
            static_assert(sizeof(T) <= sizeof(Store::bytes));
            if (!contains(object, offset, sizeof(T)))
                return;
            if (!object.bound())
                return write<T>(object.fallback + offset, value);
            if (object.segments.empty())
                return stage(View::shifted(object.start, offset), &value, sizeof(T));
            visit(object, offset, sizeof(T), [&](Binding target, uint32_t at, uint32_t n) {
                stage(target, reinterpret_cast<const uint8_t *>(&value) + at, n);
            });
        }

        template<Section Area, uint32_t Offset>
        void writeAddress(const View &object, uint32_t offset, Field<Area, Offset> field)
        {
            write<uint32_t>(object, offset, field.guestAddress());
        }

        template<Section Dest, uint32_t At, Section Area, uint32_t Offset>
        void writeAddress(Field<Dest, At> target, Field<Area, Offset> field)
        {
            write<uint32_t>(target, field.guestAddress());
        }

        uint8_t *destination(const Store &store) const { return store.target.write(); }
        bool matches() const;
        void commit() const;

        template <typename T>
        void assign(T &field, T value)
        {
            static_assert(sizeof(T) <= sizeof(Store::bytes));
            if (valid)
                stage(fieldBinding(field), &value, sizeof(T));
        }

        template <typename T, Section Area, uint32_t Offset>
        T read(Field<Area, Offset> field)
        {
            if (auto *data = global<T>(field))
                return sample<T>(fieldBinding(*data));
            return read<T>(field.guestAddress());
        }

        template <typename T, Section Area, uint32_t Offset>
        void write(Field<Area, Offset> field, T value)
        {
            static_assert(sizeof(T) <= sizeof(Store::bytes));
            if (auto *data = global<T>(field))
            {
                if (valid)
                    stage(fieldBinding(*data), &value, sizeof(T));
                return;
            }
            write<T>(field.guestAddress(), value);
        }

        template <typename T>
        T read(uint32_t address)
        {
            T value{};
            visit(address, sizeof(T), [&](Binding source, uint32_t offset, uint32_t size) {
                sampleBytes(source, reinterpret_cast<uint8_t *>(&value) + offset, size);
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
        View cached(BoundSpan &span, uint32_t address, uint32_t size);

        bool contains(const View &object, uint32_t offset, uint32_t size)
        {
            valid = valid && offset <= object.size && size <= object.size - offset;
            return valid;
        }

        template <typename F>
        void visit(const View &object, uint32_t offset, uint32_t size, F fn)
        {
            uint32_t begin = 0, copied = 0;
            for (const auto &part : object.segments)
            {
                if (offset < part.end)
                {
                    const uint32_t n = std::min(size - copied, part.end - offset);
                    fn(View::shifted(part.start, offset - begin), copied, n);
                    copied += n;
                    if (!valid || copied == size)
                        return;
                    offset += n;
                }
                begin = part.end;
            }
            valid = false;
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

        template<typename T, Section Area, uint32_t Offset>
        uint8_t *global(Field<Area, Offset>, uint32_t index = 0)
        {
            if (bozo::decomp::g_nativeAt)
                return nullptr;
            if constexpr (Area == Section::Scratchpad)
            {
                const uint32_t position = Offset + index;
                if (position >= bozo::kScratchpadSize || sizeof(T) > bozo::kScratchpadSize - position)
                    return nullptr;
#ifdef SC3_NATIVE_MEMORY
                if (memory::enabled)
                    return reinterpret_cast<memory::Storage *>(ram)->scratchField<0, 1>() + position;
#endif
                return ram + bozo::kScratchpadInFlat + position;
            }
#ifdef SC3_NATIVE_MEMORY
            else if (memory::enabled)
            {
                auto *storage = reinterpret_cast<memory::Storage *>(ram);
                return storage->dataField<Offset, sizeof(T)>(index);
            }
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

        void sampleBytes(Binding source, void *out, uint32_t size) const
        {
            std::memcpy(out, source.read(), size);
            if (count)
                forwardStores(source, out, size);
        }

        template <typename T>
        T sample(Binding source) const
        {
            if (!valid)
                return {};
            T value;
            sampleBytes(source, &value, sizeof(T));
            return value;
        }

        Binding bind(uint32_t address, uint32_t &size);
        void forwardStores(Binding source, void *value, uint32_t size) const;
        void stage(Binding target, const void *value, uint32_t size);
    };

    using Original = void (*)(uint8_t *, R5900Context *, Runtime *, uint32_t);
    using Guarded = uint64_t (*)(uint8_t *, R5900Context *, Runtime *, uint32_t);
    using Leaf = void (*)(Memory &, R5900Context &);
    void copyMeshLights(Memory &memory, R5900Context &cpu);
    void pushRing16(Memory &memory, R5900Context &cpu);
    void popRing16(Memory &memory, R5900Context &cpu);
    void heapHeader(Memory &memory, R5900Context &cpu, uint32_t tag);
    void unlinkHeapBlock(Memory &memory, R5900Context &cpu);
    void advanceHeapCursor(Memory &memory, R5900Context &cpu);
    void resetHeap(Memory &memory, R5900Context &cpu);
    void colourLerp(Memory &memory, R5900Context &cpu);
    void clipVector(R5900Context &cpu, const Vu0Vector &point, const Vu0Vector &reference);
    enum class Exit { Return, Tail, Continue, Dispatch };
    uint64_t runGuarded(uint32_t address, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t entry,
                        Guarded original, Leaf leaf, Exit exit = Exit::Return, Memory::Bindings *bindings = nullptr);
    void run(uint32_t address, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t entry, Original original,
             Leaf leaf, Exit exit = Exit::Return, Memory::Bindings *bindings = nullptr);
}
