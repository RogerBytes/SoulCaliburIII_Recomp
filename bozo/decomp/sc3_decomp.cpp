#include "sc3_decomp.h"
#include "../port/sc3_mesh_header.h"
#include "../port/sc3_records.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>

namespace sc3::decomp
{
    namespace
    {
        enum class Mode { Original, Check, Native };

        Mode mode()
        {
            const char *s = std::getenv("SC3_DECOMP");
#ifdef SC3_NATIVE_MEMORY
            if (!s && memory::enabled)
                return Mode::Native;
#endif
            if (!s || !std::strcmp(s, "off"))
                return Mode::Original;
            if (!std::strcmp(s, "on"))
                return Mode::Native;
            if (!std::strcmp(s, "check"))
                return Mode::Check;
            std::fprintf(stderr, "SC3_DECOMP must be off, check or on\n");
            std::abort();
        }

        struct Coverage
        {
            std::map<uint32_t, uint64_t> checked;
            uint64_t fallback = 0;

            ~Coverage()
            {
                uint64_t total = 0;
                for (auto [address, count] : checked)
                {
                    std::fprintf(stderr, "[sc3:decomp] 0x%08x %llu checks\n", address, static_cast<unsigned long long>(count));
                    total += count;
                }
                std::fprintf(stderr, "[sc3:decomp] %zu routines, %llu checks, %llu fallbacks\n",
                             checked.size(), static_cast<unsigned long long>(total), static_cast<unsigned long long>(fallback));
            }
        };
    }

    Memory::View Memory::frame(const R5900Context &cpu, int32_t displacement, uint32_t size)
    {
        const uint32_t address = getRegU32(&cpu, 29) + displacement;
        return bindings ? cached(bindings->frame, address, size) : view(address, size);
    }

    Memory::View Memory::record(const R5900Context &cpu, unsigned reg, int32_t displacement, uint32_t size)
    {
        return record(getRegU32(&cpu, reg), displacement, size);
    }

    Memory::View Memory::record(uint32_t base, int32_t displacement, uint32_t size)
    {
        const uint32_t address = base + displacement;
        return bindings ? cached(bindings->record, address, size) : view(address, size);
    }

    Memory::View Memory::cached(BoundSpan &span, uint32_t address, uint32_t size)
    {
#ifdef SC3_NATIVE_MEMORY
        if (!memory::enabled)
            return view(address, size);
#endif
        if (!valid || bozo::decomp::g_nativeAt)
            return view(address, size);
        const uint32_t physical = bozo::physicalAddress(address);
        const uint32_t offset = physical - span.base;
        if (span.ram == ram && size && size <= span.size && offset <= span.size - size)
            return {View::shifted(span.start, offset), size, 0};

        auto bound = view(address, size);
        if (bound.start.owner() && bound.segments.empty())
            span = {ram, physical, size, bound.start};
        return bound;
    }

    Memory::View Memory::view(uint32_t address, uint32_t size)
    {
        const uint32_t physical = bozo::physicalAddress(address);
        if (physical < bozo::kRamSize && size <= bozo::kRamSize - physical)
            address = physical;
        if (valid && !bozo::decomp::g_nativeAt && size &&
            ((address < bozo::kRamSize && size <= bozo::kRamSize - address) ||
             (size <= bozo::kScratchpadSize && address - bozo::kScratchpadAt <= bozo::kScratchpadSize - size)))
        {
            uint32_t first = size;
            View result{bind(address, first), size, 0};
            if (valid && first < size)
            {
                result.segments.push_back({result.start, first});
                visit(address + first, size - first, [&](Binding start, uint32_t at, uint32_t n) {
                    result.segments.push_back({start, first + at + n});
                });
            }
            return result;
        }
        return {{}, size, address};
    }

    Memory::Binding Memory::bind(uint32_t address, uint32_t &size)
    {
        if (!valid)
            return {};
        address = bozo::physicalAddress(address);
        uint32_t offset = address;
        if (address > bozo::kRamSize - size)
        {
            if (address - bozo::kScratchpadAt > bozo::kScratchpadSize - size)
            {
                valid = false;
                return {};
            }
            offset = bozo::kScratchpadInFlat + (address - bozo::kScratchpadAt);
        }
        Binding result{};
        if (bozo::decomp::g_nativeAt)
            result.direct = bozo::decomp::g_nativeAt(address, size);
        if (!result.direct)
        {
#ifdef SC3_NATIVE_MEMORY
            if (sc3::memory::enabled)
            {
                auto *storage = reinterpret_cast<sc3::memory::Storage *>(ram);
                if (!bozo::decomp::g_nativeAt)
                    size = std::min(size, storage->available(offset));
                result = storage->bind(offset, size);
            }
            else
#endif
                result.direct = ram + offset;
        }
        valid = result.read() != nullptr;
        return result;
    }

    void Memory::forwardStores(Binding source, void *value, uint32_t size) const
    {
        auto *bytes = static_cast<uint8_t *>(value);
        const auto start = source.position();
        for (size_t i = 0; i < count; ++i)
        {
            const Store &store = stores[i];
            if (source.owner() != store.target.owner())
                continue;
            const auto prior = store.target.position();
            const auto first = std::max(start, prior);
            const auto end = std::min(start + size, prior + store.size);
            if (first < end)
                std::memcpy(bytes + (first - start), store.bytes + (first - prior), end - first);
        }
    }

    void Memory::stage(Binding target, const void *value, uint32_t size)
    {
        const auto start = target.position();
        for (size_t i = count; i != 0;)
        {
            Store &store = stores[--i];
            if (target.owner() != store.target.owner())
                continue;
            const auto prior = store.target.position();
            if (start >= prior && start + size <= prior + store.size)
            {
                std::memcpy(store.bytes + (start - prior), value, size);
                return;
            }
            if (prior >= start && prior + store.size <= start + size)
            {
                --count;
                if (i != count)
                    store = stores[count];
                continue;
            }
            if (prior < start && start < prior + store.size)
            {
                store.size = static_cast<uint32_t>(start - prior);
            }
            else if (start < prior && prior < start + size)
            {
                const auto covered = static_cast<uint32_t>(start + size - prior);
                store.target = View::shifted(store.target, covered);
                store.size -= covered;
                std::memmove(store.bytes, store.bytes + covered, store.size);
            }
        }
        if (count == PendingStores::capacity)
        {
            valid = false;
            return;
        }
        Store &store = stores[count++];
        store.target = target;
        store.size = size;
        std::memcpy(store.bytes, value, size);
    }

    bool Memory::matches() const
    {
        for (size_t i = 0; i < count; ++i)
            if (std::memcmp(stores[i].target.read(), stores[i].bytes, stores[i].size))
                return false;
        return true;
    }

    void Memory::commit() const
    {
        for (size_t i = 0; i < count; ++i)
            std::memcpy(destination(stores[i]), stores[i].bytes, stores[i].size);
    }

    void clipVector(R5900Context &cpu, const Vu0Vector &point, const Vu0Vector &reference)
    {
        const uint32_t limit = reference.u[3] & 0x7fffffffu;
        uint32_t flags = 0;
        for (unsigned axis = 0; axis < 3; ++axis)
        {
            if (bozo::ps2f::lt(limit, point.u[axis]))
                flags |= 1u << (2 * axis);
            if (bozo::ps2f::lt(point.u[axis], limit | 0x80000000u))
                flags |= 2u << (2 * axis);
        }
        cpu.vu0_clip_flags = ((cpu.vu0_clip_flags << 6) | flags) & 0xffffffu;
    }

    void copyMeshLights(Memory &memory, R5900Context &cpu)
    {
        using meshes::MeshSetup;
        constexpr uint32_t directions = meshes::setupOffset + offsetof(MeshSetup, lightDirections);
        constexpr uint32_t colours = meshes::setupOffset + offsetof(MeshSetup, lightColours);
        const auto srcDirections = memory.view<sizeof(MeshSetup::lightDirections)>(Scratchpad<directions>{});
        const auto srcColours = memory.view<sizeof(MeshSetup::lightColours)>(Scratchpad<colours>{});
        const uint32_t header = getRegU32(&cpu, 4);
        const auto dstDirections = memory.record(cpu, 4, 0x40, sizeof(MeshSetup::lightDirections));
        const auto dstColours = memory.aligned<16>(cpu, 4, 0, 0x80, sizeof(MeshSetup::lightColours));
        for (uint32_t i = 0; i < sizeof(MeshSetup::lightDirections); i += 8)
        {
            const auto pair = memory.read<uint64_t>(srcDirections, i);
            memory.write(dstDirections, i, pair);
            if (i + 8 == sizeof(MeshSetup::lightDirections))
                cpu.r[5].ud[0] = pair;
        }
        for (uint32_t i = 0; i < 4; ++i)
        {
            auto &row = cpu.r[2 + (i & 1)];
            row = memory.read<Gpr128>(srcColours, i * 16);
            memory.write(dstColours, i * 16, row);
        }
        setRegU32(&cpu, 4, header + 0x80u);
        Scratchpad<directions>::writeAddress(cpu, 6);
        setRegU32(&cpu, 7, header + 0x40u);
        Scratchpad<colours>::writeAddress(cpu, 8);
    }

    struct RingHeader
    {
        uint16_t reserved, cursor, mask, padding;
        uint32_t data;
    };
    static_assert(sizeof(RingHeader) == 12);

    void pushRing16(Memory &memory, R5900Context &cpu)
    {
        const auto ring = memory.record(cpu, 4, 0, sizeof(RingHeader));
        const auto cursor = memory.read<uint16_t>(ring, offsetof(RingHeader, cursor));
        const auto mask = memory.read<uint16_t>(ring, offsetof(RingHeader, mask));
        const auto data = memory.read<uint32_t>(ring, offsetof(RingHeader, data));
        const auto previous = static_cast<int16_t>((cursor - 1u) & mask);
        const auto displacement = previous * 2;
        memory.write<uint16_t>(memory.record(data, displacement, sizeof(uint16_t)), 0, getRegU32(&cpu, 5));
        memory.write<uint16_t>(ring, offsetof(RingHeader, cursor), previous);
        setReturnU32(&cpu, data + displacement);
        setRegU32(&cpu, 3, previous);
        setRegU32(&cpu, 6, data);
    }

    void popRing16(Memory &memory, R5900Context &cpu)
    {
        const auto ring = memory.record(cpu, 4, 0, sizeof(RingHeader));
        const auto cursor = memory.read<int16_t>(ring, offsetof(RingHeader, cursor));
        const auto data = memory.read<uint32_t>(ring, offsetof(RingHeader, data));
        const auto mask = memory.read<uint16_t>(ring, offsetof(RingHeader, mask));
        const auto displacement = cursor * 2;
        const auto next = static_cast<uint16_t>((cursor + 1) & mask);
        const auto value = memory.read<int16_t>(memory.record(data, displacement, sizeof(int16_t)), 0);
        memory.write(ring, offsetof(RingHeader, cursor), next);
        setReturnS32(&cpu, value);
        setRegU32(&cpu, 3, data + displacement);
        setRegU32(&cpu, 5, next);
        setRegU32(&cpu, 6, cursor + 1);
    }

    void heapHeader(Memory &memory, R5900Context &cpu, uint32_t tag)
    {
        using sc3::memory::HeapBlock;
        const uint32_t block = getRegU32(&cpu, 4);
        const uint32_t payload = block + sizeof(HeapBlock);
        const uint32_t previous = getRegU32(&cpu, 8);
        const auto header = memory.record(cpu, 4, 0, sizeof(HeapBlock));
        setReturnU64(&cpu, tag);
        cpu.r[3].ud[0] = bozo::sx32(payload);
        memory.write(header, offsetof(HeapBlock, tag), tag);
        memory.write(header, offsetof(HeapBlock, payload), payload);
        memory.write(header, offsetof(HeapBlock, arg2), getRegU32(&cpu, 6));
        memory.write(header, offsetof(HeapBlock, arg3), getRegU32(&cpu, 7));
        memory.write(header, offsetof(HeapBlock, arg1), getRegU32(&cpu, 5));
        memory.write(header, offsetof(HeapBlock, previous), previous);
        memory.write(header, offsetof(HeapBlock, next), 0u);
        if (getRegU64(&cpu, 8))
            memory.write(memory.record(cpu, 8, 0, sizeof(HeapBlock)), offsetof(HeapBlock, next), block);
    }

    void unlinkHeapBlock(Memory &memory, R5900Context &cpu)
    {
        using sc3::memory::HeapBlock;
        const auto block = memory.record(cpu, 4, 0, sizeof(HeapBlock));
        const auto previous = memory.read<uint32_t>(block, offsetof(HeapBlock, previous));
        if (previous)
        {
            const auto next = memory.read<uint32_t>(block, offsetof(HeapBlock, next));
            setReturnU32(&cpu, next);
            memory.write(memory.record(previous, 0, sizeof(HeapBlock)), offsetof(HeapBlock, next), next);
        }
        const auto next = memory.read<uint32_t>(block, offsetof(HeapBlock, next));
        setRegU32(&cpu, 3, next);
        if (next)
        {
            const auto link = memory.read<uint32_t>(block, offsetof(HeapBlock, previous));
            setReturnU32(&cpu, link);
            memory.write(memory.record(next, 0, sizeof(HeapBlock)), offsetof(HeapBlock, previous), link);
        }
    }

    static memory::HeapState *nativeHeap(Memory &trial)
    {
#ifdef SC3_NATIVE_MEMORY
        if (memory::enabled && !bozo::decomp::g_nativeAt)
            return &reinterpret_cast<memory::Storage *>(trial.ram)->allocator;
#endif
        return nullptr;
    }

    void advanceHeapCursor(Memory &trial, R5900Context &cpu)
    {
        using memory::HeapState;
        constexpr HeapField<offsetof(HeapState, cursor)> cursor;
        const auto heap = trial.record(cpu, 4, 0, sizeof(HeapState));
        const uint32_t start = trial.read<uint32_t>(heap, offsetof(HeapState, top))
                                   ? trial.read<uint32_t>(cursor)
                                   : trial.read<uint32_t>(heap, offsetof(HeapState, begin));
        const uint32_t end = start + getRegU32(&cpu, 5);
        setReturnU32(&cpu, start);
        cursor.writeAddress(cpu, 3);
        setRegU32(&cpu, 4, end);
        trial.write(cursor, end);
    }

    void resetHeap(Memory &trial, R5900Context &cpu)
    {
        setReturnU32(&cpu, 1);
        if (getRegU64(&cpu, 5) != 0xffffu)
            return;
        constexpr HeapField<0> allocator;
        allocator.writeBase(cpu, 2);
        if (getRegU64(&cpu, 4) != 1)
            return;

        allocator.writeAddress(cpu, 2);
        DataField<memory::heapStateBase - memory::dataBase - 0x60>::writeAddress(cpu, 3);
        if (auto *state = nativeHeap(trial))
        {
            state->reset([&]<typename T>(T &field, uint32_t value) { trial.assign(field, static_cast<T>(value)); });
            return;
        }
        memory::HeapState layout{};
        const auto target = trial.view<sizeof(layout)>(allocator);
        layout.reset([&]<typename T>(T &field, uint32_t value) {
            const auto offset = reinterpret_cast<uintptr_t>(&field) - reinterpret_cast<uintptr_t>(&layout);
            trial.write<T>(target, static_cast<uint32_t>(offset), static_cast<T>(value));
        });
    }

    void colourLerp(Memory &memory, R5900Context &cpu)
    {
        const auto first = memory.read<Vu0Vector>(memory.aligned<16>(cpu, 5, 0, 0, sizeof(Vu0Vector)), 0);
        const auto second = memory.read<Vu0Vector>(memory.aligned<16>(cpu, 6, 0, 0, sizeof(Vu0Vector)), 0);
        const auto weight = bozo::vu0::broadcast(cpu.fu[12]);
        setReturnU64(&cpu, getRegU64(&cpu, 4));
        setRegU32(&cpu, 3, cpu.fu[12]);
        std::memcpy(&cpu.vu0_vf[3], &cpu.r[3], 16);
        cpu.vu0_vf[2] = second;
        bozo::vu0::mul(&cpu, cpu.vu0_acc, first, bozo::vu0::bc(cpu.vu0_vf[0], 3), 15);
        bozo::vu0::msub(&cpu, cpu.vu0_acc, cpu.vu0_acc, first, weight, 15);
        bozo::vu0::madd(&cpu, cpu.vu0_vf[1], cpu.vu0_acc, second, weight, 15);
        memory.write(memory.aligned<16>(cpu, 4, 0, 0, sizeof(Vu0Vector)), 0, cpu.vu0_vf[1]);
    }

    static uint64_t execute(uint32_t address, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t entry,
                            Original original, Guarded guarded, Leaf leaf, Exit exit, Memory::Bindings *bindings)
    {
        const auto reference = [&]() -> uint64_t {
            if (guarded)
                return guarded(ram, ctx, rt, entry);
            original(ram, ctx, rt, entry);
            return 0;
        };
        static const Mode selected = mode();
        if (selected == Mode::Original || entry)
            return reference();

        R5900Context result;
        std::memcpy(&result, ctx, sizeof(result));
        Memory memory{ram};
        memory.bindings = bindings;
        leaf(memory, result);
        if (exit == Exit::Tail || (exit == Exit::Return && memory.transfer))
            result.pc = address;
        else if (exit == Exit::Return || (exit == Exit::Dispatch && !memory.transfer))
            result.pc = getRegU32(&result, 31);
        if (selected == Mode::Check)
        {
            static thread_local Coverage coverage;
            const auto transfer = reference();
            if (!memory.valid)
            {
                ++coverage.fallback;
                return transfer;
            }
            const bool mismatch = !memory.matches();
            if (mismatch || transfer != memory.transfer || std::memcmp(&result, ctx, sizeof(result)))
            {
                const char *reason = mismatch ? "memory" : transfer != memory.transfer ? "transfer" : "context";
                std::fprintf(stderr, "[sc3:decomp] 0x%08x %s mismatch returning to 0x%08x\n",
                             address, reason, ctx->pc);
                std::abort();
            }
            ++coverage.checked[address];
            return transfer;
        }
        if (!memory.valid)
            return reference();
        memory.commit();
        std::memcpy(ctx, &result, sizeof(result));
        return memory.transfer;
    }

    void run(uint32_t address, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t entry, Original original,
             Leaf leaf, Exit exit, Memory::Bindings *bindings)
    {
        execute(address, ram, ctx, rt, entry, original, nullptr, leaf, exit, bindings);
    }

    uint64_t runGuarded(uint32_t address, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t entry,
                        Guarded original, Leaf leaf, Exit exit, Memory::Bindings *bindings)
    {
        return execute(address, ram, ctx, rt, entry, nullptr, original, leaf, exit, bindings);
    }
}
