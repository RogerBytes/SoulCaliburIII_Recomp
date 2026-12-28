#include "sc3_functions.h"
#include "sc3_decomp.h"
#include "engine_stubs.h"

#include <cstdio>
#include <random>
#include <vector>

void bozo_resume_failed(uint8_t *, R5900Context *, Runtime *, uint32_t) { std::abort(); }

struct Case
{
    uint32_t address;
    sc3::decomp::Original original, replacement;
    sc3::decomp::Leaf leaf;
};
#include "leaf_cases.inc"

int main()
{
#ifdef _WIN32
    _putenv_s("SC3_DECOMP", "on");
#else
    setenv("SC3_DECOMP", "on", 1);
#endif
    std::mt19937 rng(31);
    std::vector<uint8_t> ram(bozo::kRamSize + 0x5000);
    std::vector<unsigned> checked(std::size(cases));
    unsigned total = 0;
    for (int pattern : {-1, 1, 0})
    {
        for (auto &byte : ram)
            byte = pattern < 0 ? rng() : pattern;
        auto actual = ram;
        for (size_t n = 0; n < std::size(cases); ++n)
        {
            const auto &item = cases[n];
            for (int i = 0; i < 32; ++i)
            {
                R5900Context input;
                for (int j = 1; j < 32; ++j)
                {
                    const uint32_t base = i % 2 ? bozo::kRamSize - bozo::kConsoleRamSize : 0;
                    input.r[j].ud[0] = base + rng() % 0x1000000 + 0x100000;
                    input.r[j].ud[1] = rng();
                    input.fu[j] = rng();
                }
                if (i % 4 == 0)
                    input.r[4] = input.r[5];
                if (pattern == 1)
                    input.r[5].ud[0] = i;
                if (pattern == 0)
                    for (int j = 1; j < 32; ++j)
                        input.r[j].ud[0] = i;
                if (item.address == 0x14f5d0 && i < 3)
                {
                    input.r[4].ud[0] = i;
                    input.r[5].ud[0] = 0xffff;
                }
                if (item.address == 0x14f148 && i < 4)
                {
                    constexpr uint32_t block = 0x800000;
                    input.r[4].ud[0] = block;
                    const uint32_t links[] = {i & 1 ? block - 64 : 0, i & 2 ? bozo::kRamSize - 64 : 0};
                    std::memcpy(ram.data() + block + 20, links, sizeof(links));
                    std::memcpy(actual.data() + block + 20, links, sizeof(links));
                }

                R5900Context probe, copy;
                std::memcpy(&probe, &input, sizeof(input));
                std::memcpy(&copy, &input, sizeof(input));
                sc3::decomp::Memory memory{actual.data()};
                item.leaf(memory, probe);
                if (!memory.valid)
                    continue;
                uint8_t before[std::size(memory.stores)][16];
                for (size_t j = 0; j < memory.count; ++j)
                {
                    const auto &store = memory.stores[j];
                    std::memcpy(before[j], memory.destination(store), store.size);
                }
                item.original(ram.data(), &input, nullptr, 0);
                item.replacement(actual.data(), &copy, nullptr, 0);
                bool mismatch = std::memcmp(&copy, &input, sizeof(input)) != 0;
                for (size_t j = 0; j < memory.count; ++j)
                {
                    const auto &store = memory.stores[j];
                    auto *expected = ram.data() + (memory.destination(store) - actual.data());
                    mismatch |= std::memcmp(memory.destination(store), expected, store.size) != 0;
                    std::memcpy(memory.destination(store), before[j], store.size);
                    std::memcpy(expected, before[j], store.size);
                }
                if (mismatch)
                {
                    std::fprintf(stderr, "mismatch at 0x%x round %d\n", item.address, i);
                    return 1;
                }
                ++checked[n];
                ++total;
            }
        }
        if (ram != actual)
        {
            std::fprintf(stderr, "RAM mismatch after %u calls\n", total);
            return 1;
        }
    }
    unsigned missed = 0;
    for (size_t i = 0; i < checked.size(); ++i)
        if (!checked[i])
        {
            std::fprintf(stderr, "no valid inputs at 0x%x\n", cases[i].address);
            ++missed;
        }
    std::printf("%u calls, %u routines missed, %zu total\n", total, missed, checked.size());
    return missed != 0;
}
