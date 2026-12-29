#pragma once

#include "sc3_records.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifdef SC3_NATIVE_MEMORY
#include <algorithm>
#include <array>
#include <cstdlib>
#include <type_traits>
#include <utility>
#include <memory>
#include <new>
#include <stdexcept>
#endif

namespace sc3::memory
{
#ifdef SC3_NATIVE_MEMORY
    // Selected before the first GuestMemory. Call-log tools and v1 plugins need the flat ABI.
    inline bool enabled = false;
#endif

#ifdef SC3_NATIVE_MEMORY
    class Storage
    {
        static constexpr uint32_t program = 0x100000, heap = dataBase + dataSize;
        static constexpr uint32_t afterFrame = frameBase + sizeof(FrameState);
        static constexpr uint32_t afterHeapState = heapStateBase + sizeof(HeapState);
#ifdef BOZO_EE_RAM_MB
        static constexpr uint32_t devices = BOZO_EE_RAM_MB * 0x100000u;
#else
        static constexpr uint32_t devices = 0x2000000;
#endif
        static constexpr uint32_t end = devices + 0x5000;
        static constexpr uint32_t cuts[] = {0, program, dataBase, frameBase, afterFrame, heapStateBase, afterHeapState, heap};
        static constexpr uint32_t pageSize = 256 * 1024;
        static constexpr uint32_t firstPage = heap / pageSize;
        static constexpr uint32_t pageCount = devices / pageSize - firstPage;
        alignas(16) static inline constexpr uint8_t zeroPage[pageSize]{};

        struct Free
        {
            void operator()(uint8_t *p) const { std::free(p); }
        };
        using Block = std::unique_ptr<uint8_t, Free>;
        Block blocks_[7], scratch_;
        std::array<Block, pageCount> pages_;

        static Block allocate(uint32_t bytes)
        {
            Block block(static_cast<uint8_t *>(std::calloc(1, bytes)));
            if (!block)
                throw std::bad_alloc();
            return block;
        }

        static constexpr unsigned region(uint32_t offset)
        {
            if (offset >= heapStateBase)
                return offset < afterHeapState ? 5 : 6;
            if (offset >= frameBase)
                return offset < afterFrame ? 3 : 4;
            return offset >= dataBase ? 2 : offset >= program ? 1 : 0;
        }

        template <class Self, class F>
        static void walk(Self &self, uint32_t offset, uint32_t count, F &&fn)
        {
            if (offset > end || count > end - offset)
                throw std::out_of_range("SC3 memory range");
            if (!count)
                return void(fn(offset == end ? self.span(end - 1, 1) + 1 : self.span(offset, 0), 0));
            while (count)
            {
                const uint32_t n = std::min(self.available(offset), count);
                fn(self.span(offset, n), n);
                offset += n;
                count -= n;
            }
        }

    public:
        struct Binding
        {
            uint8_t *direct;
            Block *page;
            uint32_t offset;

            const void *owner() const { return page; }
            uintptr_t position() const { return page ? offset : reinterpret_cast<uintptr_t>(direct); }

            const uint8_t *read() const
            {
                if (!page)
                    return direct;
                return (*page ? page->get() : zeroPage) + offset;
            }

            uint8_t *write() const
            {
                if (!page)
                    return direct;
                if (!*page)
                    *page = allocate(pageSize);
                return page->get() + offset;
            }
        };

        template<uint32_t Offset, uint32_t Size>
        uint8_t *dataField(uint32_t index = 0)
        {
            static_assert(Offset < dataSize);
            constexpr unsigned i = region(dataBase + Offset);
            constexpr uint32_t extent = cuts[i + 1] - cuts[i];
            const uint32_t offset = Offset - (cuts[i] - dataBase) + index;
            if (offset >= extent || Size > extent - offset)
                return nullptr;
            if constexpr (i == 3)
                return reinterpret_cast<uint8_t *>(&frame) + offset;
            else if constexpr (i == 5)
                return reinterpret_cast<uint8_t *>(&allocator) + offset;
            else
                return blocks_[i].get() + offset;
        }

        template<uint32_t Offset, uint32_t Size>
        uint8_t *scratchField()
        {
            static_assert(Offset < 0x4000 && Size <= 0x4000 - Offset);
            return scratch_.get() + Offset;
        }

        Binding bind(uint32_t offset, uint32_t count)
        {
            if (offset >= end || count > available(offset))
                return {nullptr, nullptr, 0};
            if (enabled && offset >= heap && offset < devices)
                return {nullptr, &pages_[offset / pageSize - firstPage], offset % pageSize};
            return {span(offset, count), nullptr, 0};
        }

        FrameState frame{};
        HeapState allocator{};

        Storage()
        {
            if (!enabled)
            {
                blocks_[0] = allocate(end);
                return;
            }
            for (unsigned i : {0u, 1u, 2u, 4u, 6u})
                blocks_[i] = allocate(cuts[i + 1] - cuts[i]);
            scratch_ = allocate(end - devices);
        }

        uint8_t *handle() { return enabled ? reinterpret_cast<uint8_t *>(this) : blocks_[0].get(); }
        const uint8_t *handle() const { return enabled ? reinterpret_cast<const uint8_t *>(this) : blocks_[0].get(); }

        void discardExtended()
        {
            constexpr uint32_t base = 0x2000000;
            if (!enabled)
                std::memset(blocks_[0].get() + base, 0, devices - base);
            else
                for (uint32_t i = base / pageSize - firstPage; i < pageCount; ++i)
                    pages_[i].reset();
        }

        size_t heapBytes() const
        {
            return pageSize * std::count_if(pages_.begin(), pages_.end(), [](const Block &p) { return bool(p); });
        }

        bool unbacked(uint32_t offset) const
        {
            return enabled && offset >= heap && offset < devices && !pages_[offset / pageSize - firstPage];
        }

        uint32_t available(uint32_t offset) const
        {
            if (offset >= end)
                return 0;
            if (!enabled || offset >= devices)
                return end - offset;
            if (offset >= heap)
                return pageSize - offset % pageSize;
            return cuts[region(offset) + 1] - offset;
        }

        const uint8_t *span(uint32_t offset, uint32_t count) const
        {
            if (offset >= end || count > available(offset))
                return nullptr;
            if (!enabled)
                return blocks_[0].get() + offset;
            if (offset >= devices)
                return scratch_.get() + (offset - devices);
            if (offset >= heap)
            {
                const Block &p = pages_[offset / pageSize - firstPage];
                return (p ? p.get() : zeroPage) + offset % pageSize;
            }
            const unsigned i = region(offset);
            if (i == 3)
                return reinterpret_cast<const uint8_t *>(&frame) + (offset - frameBase);
            if (i == 5)
                return reinterpret_cast<const uint8_t *>(&allocator) + (offset - heapStateBase);
            return blocks_[i].get() + (offset - cuts[i]);
        }

        uint8_t *span(uint32_t offset, uint32_t count)
        {
            if (enabled && offset >= heap && offset < devices)
            {
                if (count > available(offset))
                    return nullptr;
                Block &p = pages_[offset / pageSize - firstPage];
                if (!p && !count)
                    return nullptr;
                if (!p)
                    p = allocate(pageSize);
                return p.get() + offset % pageSize;
            }
            return const_cast<uint8_t *>(std::as_const(*this).span(offset, count));
        }

        template <class F>
        void visit(uint32_t offset, uint32_t count, F &&fn)
        {
            walk(*this, offset, count, fn);
        }

        template <class F>
        void visit(uint32_t offset, uint32_t count, F &&fn) const
        {
            walk(*this, offset, count, fn);
        }

        template <class Archive>
        void archive(Archive &a, uint32_t offset, uint32_t count)
        {
            Block temp;
            while (count)
            {
                const uint32_t n = std::min(available(offset), count);
                if (!n)
                    throw std::out_of_range("SC3 archive range");
                if (!enabled || offset < heap || offset >= devices)
                    a.raw(span(offset, n), n);
                else if (a.loading())
                {
                    if (!temp)
                        temp = allocate(pageSize);
                    a.raw(temp.get(), n);
                    const bool whole = (offset == heap || offset % pageSize == 0) && n == available(offset);
                    if (whole && std::all_of(temp.get(), temp.get() + n, [](uint8_t b) { return b == 0; }))
                        pages_[offset / pageSize - firstPage].reset();
                    else
                        std::memcpy(span(offset, n), temp.get(), n);
                }
                else
                    a.raw(const_cast<uint8_t *>(std::as_const(*this).span(offset, n)), n);
                offset += n;
                count -= n;
            }
        }
    };
#endif
}
