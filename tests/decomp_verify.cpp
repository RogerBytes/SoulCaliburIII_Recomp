#include "sc3_functions.h"
#include "sc3_decomp.h"
#define bozo_memory_slow stub_memory_slow
#include "engine_stubs.h"
#undef bozo_memory_slow

#include <bit>
#include <cstdio>
#include <random>
#include <span>
#include <vector>

uint8_t *bozo_memory_slow(uint8_t *ram, Runtime *rt, uint32_t address, uint32_t size, bool write)
{
    const uint32_t physical = bozo::physicalAddress(address);
    if (physical < bozo::kRamSize && size <= bozo::kRamSize - physical)
        return bozo::decomp::at(ram, physical, size);
    return stub_memory_slow(ram, rt, address, size, write);
}

void bozo_resume_failed(uint8_t *, R5900Context *, Runtime *, uint32_t) { std::abort(); }

struct Resume
{
    sc3::decomp::Leaf continuation;
    uint32_t pc, cycles;
};

struct Loop
{
    sc3::decomp::Leaf step, finish;
    uint32_t pc, cycles, cleanup;
};

struct Case
{
    uint32_t address;
    sc3::decomp::Original original, replacement;
    sc3::decomp::Leaf leaf;
    unsigned tails;
    std::span<const Resume> resumes{};
    bool guarded = false;
    sc3::decomp::Leaf cleanup = nullptr;
    bool joinsResume = false;
    unsigned guards = 0;
    Loop loop{};
    bool rejoin = false;
};
static unsigned tailCalls;
enum class Flow { Return, Yield, Leave, Redirect, Resume, Enter };
static Flow flow;
static unsigned calls, stop;
static uint64_t callResult;
static bool alternateReturns;
static uint32_t floatResult = 0xbf800000;
static bool alternateFloats;
static R5900Context arguments[16], expectedArguments[16];
static uint32_t destinations[16], expectedDestinations[16];

void bozo_yield(uint8_t *, R5900Context *ctx, Runtime *) { ctx->leaving = 1; }

static void simulateCall(R5900Context *ctx, uint32_t destination = 0)
{
    if (calls >= std::size(arguments))
        std::abort();
    const bool selected = calls == stop;
    destinations[calls] = destination;
    std::memcpy(&arguments[calls++], ctx, sizeof(*ctx));
    ctx->pc = getRegU32(ctx, 31) + (selected && flow == Flow::Redirect ? 4 : 0);
    ctx->leaving = selected && flow == Flow::Leave;
    ctx->r[2].ud[0] = callResult ^ (alternateReturns && !(calls & 1) ? 1u : 0u);
    ctx->r[31].ud[0] = 0x11223344;
    ctx->fu[0] = floatResult ^ (alternateFloats && !(calls & 1) ? 0x80000000u : 0u);
}

#include "leaf_cases.inc"

#ifdef SC3_NATIVE_MEMORY
struct NativeImage
{
    sc3::memory::Storage storage;
    struct Region
    {
        uint8_t *base;
        uint32_t offset, size;
    };
    std::vector<Region> regions;

    explicit NativeImage(const std::vector<uint8_t> &bytes)
    {
        uint32_t offset = 0;
        storage.visit(0, bytes.size(), [&](uint8_t *p, uint32_t n) {
            std::memcpy(p, bytes.data() + offset, n);
            regions.push_back({p, offset, n});
            offset += n;
        });
    }

    uint8_t *data() { return storage.handle(); }
    uint8_t *at(uint32_t offset, uint32_t size) { return storage.span(offset, size); }

    uint32_t offsetOf(const uint8_t *p) const
    {
        for (auto region : regions)
        {
            const auto delta = reinterpret_cast<uintptr_t>(p) - reinterpret_cast<uintptr_t>(region.base);
            if (delta < region.size)
                return region.offset + delta;
        }
        std::abort();
    }

    bool operator==(const NativeImage &other) const
    {
        for (auto region : regions)
            if (std::memcmp(region.base, other.storage.span(region.offset, region.size), region.size))
                return false;
        return true;
    }
};
#endif

static void prepareLoop(const Case &item, int i, R5900Context &input, uint8_t *ram, uint8_t *actual)
{
    constexpr uint32_t base = 0x810000;
    const uint32_t length = 2 - i;
    input.r[4].ud[0] = base;
    if (item.address == 0x226488)
    {
        input.r[5].ud[0] = 0x820000;
        input.r[6].ud[0] = 0;
        input.r[7].ud[0] = length;
        input.r[8].ud[0] = 4;
    }
    for (auto *image : {ram, actual})
    {
        using bozo::decomp::store;
        switch (item.address)
        {
        case 0x15e7f8:
            store<uint32_t>(image, base + 0x5c, length);
            store<uint32_t>(image, base + 0x60, 0);
            store<uint32_t>(image, base + 0x68, 0);
            break;
        case 0x1dd280:
            input.r[5].ud[0] = 0;
            store<uint16_t>(image, base + 10, i == 2 ? 0xffff : 0);
            break;
        case 0x29e368:
        case 0x29e3c8:
            input.r[5].ud[0] = 0x830000;
            store<uint32_t>(image, base + 0x54, 0x820000);
            store<uint8_t>(image, 0x820001, length);
            store<uint32_t>(image, 0x820010, 0x840000);
            store<uint32_t>(image, 0x820014, 0x840010);
            break;
        case 0x3da150: store<uint32_t>(image, 0x63bafc, length); break;
        case 0x3db4c0: store<uint32_t>(image, 0x63f390, length); break;
        case 0x41bec8: store<uint32_t>(image, base + 0xa00, length); break;
        case 0x42b5a8:
            input.r[6].ud[0] = 0x820000;
            input.r[7].ud[0] = 0x830000;
            store<uint32_t>(image, base, length ? 12 : 0);
            store<uint32_t>(image, base + 16, length == 2 ? 12 : 0);
            store<uint32_t>(image, base + 32, 0);
            break;
        case 0x1a02a0:
            store<uint16_t>(image, base, i == 2 ? 0xffff : 0);
            store<uint16_t>(image, base + 8, i == 1 ? 0xffff : 0);
            break;
        case 0x2cd270: store<uint8_t>(image, 0x5a7c38, i == 2 ? 0xff : 0); break;
        case 0x2e8810:
        case 0x2e8930:
            store<uint8_t>(image, base + 0x144, length);
            store<uint32_t>(image, base + 0x50, 0x820000);
            store<uint32_t>(image, base + 0x54, 0x830000);
            break;
        case 0x2e8f60:
        case 0x44ad68:
            store<uint8_t>(image, base + 0xa4, length);
            store<uint32_t>(image, base + 0x5c, 0x820000);
            store<uint32_t>(image, base + 0x60, 0x830000);
            break;
        case 0x39a1e0:
        case 0x39a250:
            store<uint32_t>(image, 0x62d7b4, length);
            store<uint32_t>(image, 0x54d248, base);
            break;
        case 0x39fe48:
            store<uint32_t>(image, 0x54d244, 0x820000);
            store<uint32_t>(image, 0x821a48, length);
            break;
        case 0x44f108:
            store<uint8_t>(image, base + 0x110, length);
            store<uint32_t>(image, base + 0x108, 0x820000);
            store<uint32_t>(image, base + 0x10c, 0x830000);
            break;
        }
    }
}

static void prepareGuard(const Case &item, int i, R5900Context &input, uint8_t *ram, uint8_t *actual)
{
    const bool alternate = i >= 6;
    constexpr uint32_t base = 0x810000;
    for (auto *image : {ram, actual})
    {
        using bozo::decomp::store;
        switch (item.address)
        {
        case 0x1212f8: input.r[5].ud[0] = alternate ? ~uint64_t{} : 0; break;
        case 0x1cac78:
            input.r[4].ud[0] = input.r[17].ud[0] = base;
            store<uint16_t>(image, base + 0x12, alternate ? 0xff : 0);
            break;
        case 0x1d2660:
            input.r[2].ud[0] = callResult = base;
            store<uint32_t>(image, base + 4, alternate ? 0 : 0xffffffffu);
            break;
        case 0x202118:
            input.r[4].ud[0] = base;
            store<uint32_t>(image, base + 0x50, alternate ? 3 : 0);
            break;
        case 0x2241a0:
        case 0x224a40:
        case 0x224b58:
        case 0x224cc0:
        case 0x224e58: store<uint16_t>(image, 0x4ed708, !alternate); break;
        case 0x22deb8:
            input.r[4].ud[0] = input.r[17].ud[0] = base;
            store<uint32_t>(image, base + 0x18, alternate ? 0 : 0x820000);
            break;
        case 0x239820:
            input.r[4].ud[0] = input.r[16].ud[0] = base;
            store<uint32_t>(image, base + 0x1c8, alternate);
            store<uint32_t>(image, base + 0x148, alternate);
            break;
        case 0x2a52a8: input.r[5].ud[0] = alternate ? ~uint64_t{} : 0; break;
        case 0x2b4378: store<uint32_t>(image, 0x4ee010, alternate ? 41 : 0); break;
        case 0x2c5130:
        case 0x2c5180:
            store<uint32_t>(image, flow == Flow::Resume ? 0x400000 : 0x3fffe0,
                            alternate ? 0 : item.address == 0x2c5130 ? 0x40800000 : 0x41900000);
            break;
        case 0x2dac30: input.r[6].ud[0] = 8; break;
        case 0x2e9760:
            input.r[4].ud[0] = base;
            input.r[6].ud[0] = 1;
            store<uint32_t>(image, base + 0x4c, 0x820000);
            store<uint32_t>(image, 0x82008c, alternate ? 0xffffffffu : 0);
            break;
        case 0x2fd5c0:
            input.r[4].ud[0] = input.r[16].ud[0] = base;
            store<uint32_t>(image, base + 0x5c, 0x820000);
            store<uint8_t>(image, 0x8200cc, alternate ? 0 : 2);
            break;
        case 0x314460:
            alternateReturns = alternate;
            if (flow == Flow::Resume)
                input.r[2].ud[0] = 2;
            break;
        case 0x316da8: store<uint32_t>(image, 0x4ee010, alternate ? 0 : 6); break;
        case 0x393150:
            input.r[4].ud[0] = 0;
            callResult = alternate ? base : 0;
            break;
        case 0x3c96a0:
            input.r[4].ud[0] = base;
            input.r[5].ud[0] = input.r[6].ud[0] = 0;
            store<uint32_t>(image, base + 0x1f3c, alternate ? 0 : 0x820000);
            store<uint32_t>(image, 0x820000, 0x123450);
            break;
        case 0x3c4290:
            input.r[4].ud[0] = base;
            store<uint32_t>(image, base + 0xa5c, alternate ? 0 : 0xfffffffcu);
            break;
        case 0x3c4db0:
            input.r[4].ud[0] = base;
            store<uint32_t>(image, base + 0x48, alternate);
            break;
        case 0x3cbca8: input.r[2].ud[0] = callResult = alternate ? 0xe0 : 0; break;
        case 0x4196f0: callResult = alternate ? 0xffffffff80000000ull : 0; break;
        case 0x43bdf8:
        case 0x43f668: input.r[2].ud[0] = 1; break;
        case 0x4432a0:
            input.r[4].ud[0] = input.r[16].ud[0] = alternate ? ~uint64_t{} : 0;
            break;
        case 0x4463e8:
        case 0x4465a8:
        case 0x446770:
            input.r[4].ud[0] = base;
            input.r[16].ud[0] = !alternate;
            store<uint16_t>(image, base + (item.address == 0x446770 ? 0x90 : 0x78), alternate ? 0 : 0x8000);
            break;
        case 0x45ce40: input.r[2].ud[0] = callResult = alternate ? 2 : 0; break;
        case 0x14dc38:
            store<uint32_t>(image, 0x469234, base);
            store<uint32_t>(image, bozo::kScratchpadAt + 0x24, 0x820000);
            store<uint8_t>(image, base + 0xef, alternate ? 0 : 0xff);
            break;
        case 0x151220:
            input.r[5].ud[0] = 0;
            store<uint32_t>(image, 0x473928, base);
            store<uint32_t>(image, base + 0x1c, alternate ? 0xffffffffu : 0);
            break;
        case 0x195478: input.r[5].ud[0] = alternate ? 0xff : 0; break;
        case 0x1958c0: input.r[6].ud[0] = !alternate; break;
        case 0x19a6f0: input.r[4].ud[0] = alternate ? 0 : 35; break;
        case 0x19afd0:
        case 0x1ad2f0: store<uint32_t>(image, 0x4ee008, alternate ? 0 : 8); break;
        case 0x1a3b30: store<uint16_t>(image, 0x4ed6de, alternate ? 0 : 21); break;
        case 0x1a23b0:
        case 0x1a3488: store<uint16_t>(image, 0x4ee2c8, alternate ? 0xffff : 0); break;
        case 0x1b01d8:
            store<uint16_t>(image, 0x4ed708, !alternate);
            store<uint32_t>(image, 0x4ed7ec, 1);
            store<uint32_t>(image, 0x4ed7dc, base);
            break;
        case 0x1e0750:
            input.r[4].ud[0] = base;
            store<uint32_t>(image, base + 0x496c, alternate ? 0 : 5);
            break;
        case 0x20d490:
        case 0x20d4e0:
        case 0x20d5c0:
            input.r[4].ud[0] = item.address == 0x20d4e0 ? 0x507278 : 0;
            input.r[5].ud[0] = item.address == 0x20d5c0 && alternate ? base : 0;
            store<uint32_t>(image, 0x507280, base);
            store<uint32_t>(image, 0x507284, alternate ? base : 0x820000);
            break;
        case 0x2479d0: input.r[4].ud[0] = alternate ? 0xffffffb0u : base; break;
        case 0x263450: store<uint8_t>(image, 0x46db89, !alternate); break;
        case 0x2634d8: store<uint8_t>(image, 0x46dc59, !alternate); break;
        case 0x26c898:
            store<uint32_t>(image, 0x529e40, alternate ? base : 0);
            store<uint32_t>(image, 0x529e44, base);
            break;
        case 0x290cb0:
        case 0x30b240:
            input.r[4].ud[0] = base;
            store<uint32_t>(image, base + 0x54, alternate ? 0xffffffffu : 0x820000);
            break;
        case 0x2a64f8: store<uint32_t>(image, 0x616b20, !alternate); break;
        case 0x2ac960:
        case 0x2ac990: store<uint32_t>(image, 0x507e4c, !alternate); break;
        case 0x2b3578: store<uint16_t>(image, 0x4ed708, !alternate); break;
        case 0x2bc660: store<uint16_t>(image, 0x4ed6de, alternate ? 0 : 15); break;
        case 0x2f2998:
            input.r[5].ud[0] = base;
            store<uint8_t>(image, base + 0x6ba, alternate ? 0xff : 0);
            break;
        case 0x2c2910:
            input.r[4].ud[0] = 0;
            store<uint32_t>(image, 0x5324d0, base);
            store<uint8_t>(image, base + 0x6ba, alternate ? 0xff : 0);
            break;
        case 0x30fc20:
        case 0x44f5b8:
            input.r[4].ud[0] = base;
            store<uint16_t>(image, base + 0x5a, alternate ? 0xffff : 0);
            break;
        case 0x3c2b80:
            input.r[4].ud[0] = base;
            store<uint32_t>(image, base + 0x1fc0, 0x820000);
            store<uint32_t>(image, 0x821144, alternate);
            break;
        case 0x3e9d08:
            input.r[4].ud[0] = base;
            store<uint32_t>(image, base + 4, alternate ? 0 : 3);
            break;
        case 0x40e8a8: input.r[4].ud[0] = alternate ? 0 : ~uint64_t{}; break;
        case 0x3f1598:
        case 0x3f1690: store<uint32_t>(image, 0x55eda0, alternate ? 2 : 0); break;
        case 0x3f1618: store<uint32_t>(image, 0x55eda0, alternate); break;
        case 0x40b278: store<uint32_t>(image, 0x5741e0, !alternate); break;
        case 0x447d50: store<uint32_t>(image, 0x4ee008, alternate ? 0 : 11); break;
        case 0x43b3e0: store<uint32_t>(image, 0x5792c8, alternate ? 0 : 0xffffffffu); break;
        case 0x43ba70: store<uint32_t>(image, 0x5792c4, alternate ? 0 : 0xffffffffu); break;
        }
    }
}

int main()
{
#ifdef SC3_NATIVE_MEMORY
    sc3::memory::enabled = true;
#endif
#ifdef _WIN32
    _putenv_s("SC3_DECOMP", "on");
#else
    setenv("SC3_DECOMP", "on", 1);
#endif
    std::mt19937 imageRng(31);
    std::vector<uint8_t> bytes(bozo::kRamSize + 0x5000);
    std::vector<unsigned> checked(std::size(cases));
    std::vector<unsigned> bypassed(std::size(cases));
    std::vector<unsigned> loopPaths(std::size(cases));
    std::vector<std::vector<unsigned>> paths;
    for (const auto &item : cases)
        paths.emplace_back(item.resumes.size());
    unsigned total = 0;
    for (int pattern : {-1, 1, 0})
    {
        for (auto &byte : bytes)
            byte = pattern < 0 ? imageRng() : pattern;
#ifdef SC3_NATIVE_MEMORY
        NativeImage ram(bytes), actual(bytes);
        auto expectedAt = [&](uint8_t *p, uint32_t size) { return ram.at(actual.offsetOf(p), size); };
#else
        auto &ram = bytes;
        auto actual = ram;
        auto expectedAt = [&](uint8_t *p, uint32_t) { return ram.data() + (p - actual.data()); };
#endif
        for (size_t n = 0; n < std::size(cases); ++n)
        {
            const auto &item = cases[n];
            std::seed_seq seed{31u, item.address, static_cast<uint32_t>(pattern)};
            std::mt19937 rng(seed);
            if (item.address == 0x1305f8)
            {
                constexpr uint32_t entry = 0x130620;
                R5900Context expected{}, result{};
                expected.r[3].ud[0] = 1;
                expected.r[4].ud[0] = 3;
                expected.r[5].ud[0] = 0x810000;
                expected.cycleLimit = 64;
                std::memcpy(&result, &expected, sizeof(result));
                item.original(ram.data(), &expected, nullptr, entry);
                item.replacement(actual.data(), &result, nullptr, entry);
                if (std::memcmp(&result, &expected, sizeof(result)) || result.leaving ||
                    result.r[4].ud[0] != 1 || result.r[5].ud[0] != 0x810004)
                {
                    std::fprintf(stderr, "loop resume mismatch at 0x%x\n", entry);
                    return 1;
                }
                ++total;
            }
            if (item.address == 0x118b00)
            {
                constexpr uint32_t entry = 0x118b50;
                R5900Context expected{}, result{};
                expected.r[29].ud[0] = 0x400000;
                std::memcpy(&result, &expected, sizeof(result));
                tailCalls = calls = 0;
                item.original(ram.data(), &expected, nullptr, entry);
                item.replacement(actual.data(), &result, nullptr, entry);
                if (calls || tailCalls || std::memcmp(&result, &expected, sizeof(result)) ||
                    result.r[29].ud[0] != 0x400020)
                {
                    std::fprintf(stderr, "dispatch resume mismatch at 0x%x\n", entry);
                    return 1;
                }
                ++total;
            }
            if (item.address == 0x445098 || item.address == 0x235ee8)
            {
                const bool second = item.address == 0x235ee8;
                const uint32_t entry = second ? 0x235f30 : 0x4450b0;
                R5900Context expected{}, result{};
                expected.r[29].ud[0] = 0x400000;
                expected.r[4].ud[0] = 0x810000;
                std::memcpy(&result, &expected, sizeof(result));
                flow = Flow::Return;
                calls = stop = 0;
                callResult = 1;
                alternateReturns = false;
                floatResult = 0xbf800000;
                alternateFloats = false;
                item.original(ram.data(), &expected, nullptr, entry);
                if (calls != 1)
                    return 1;
                std::memcpy(expectedArguments, arguments, sizeof(arguments[0]));
                calls = 0;
                item.replacement(actual.data(), &result, nullptr, entry);
                if (calls != 1 || std::memcmp(&result, &expected, sizeof(result)) ||
                    std::memcmp(expectedArguments, arguments, sizeof(arguments[0])) ||
                    (second && bozo::decomp::load<uint32_t>(actual.data(), 0x810058) != 0))
                {
                    std::fprintf(stderr, "setup resume mismatch at 0x%x\n", entry);
                    return 1;
                }
                ++total;
            }
            const auto passes = std::max<size_t>(1, item.resumes.size());
            for (size_t trial = 0; trial < 40 * passes; ++trial)
            {
                const int i = trial % 40;
                stop = trial / 40;
                R5900Context input;
                input.hi = 0xabcdef0187654321ull;
                input.lo = 0x87654321abcdef01ull;
                input.hi1 = 0x1234567887654321ull;
                input.lo1 = 0x8765432112345678ull;
                input.facc = 0xbf800000;
                input.fcr31 = i & 1 ? bozo::ps2f::kFlagC : 0;
                input.vu0_clip_flags = 0xabcdef;
                input.vu0_status = 0xabc;
                input.vu0_mac = 0xabcd;
                input.vu0_q_bits = i & 1 ? 0x3f800000 : 0x80000000;
                input.vu0_i_bits = i & 1 ? 0x7fffffff : 0xbf800000;
                for (unsigned lane = 0; lane < 4; ++lane)
                    input.vu0_acc.u[lane] = 0x3f000000u + (lane << 23);
                for (int j = 1; j < 32; ++j)
                {
                    const uint32_t base = i % 2 ? bozo::kRamSize - bozo::kConsoleRamSize : 0;
                    input.r[j].ud[0] = base + rng() % 0x1000000 + 0x100000;
                    input.r[j].ud[1] = rng();
                    input.fu[j] = rng();
                    for (int lane = 0; lane < 4; ++lane)
                        input.vu0_vf[j].u[lane] = input.fu[j] ^ (0x12345678u * lane);
                }
                if (i % 4 == 0)
                    input.r[4] = input.r[5];
                if (pattern == 1)
                    input.r[5].ud[0] = i;
                if (pattern == 0)
                    for (int j = 1; j < 32; ++j)
                        input.r[j].ud[0] = i;
                if (i >= 32)
                {
                    constexpr uint64_t integers[] = {
                        0, 1, 0x7fffffffu, 0x80000000u, 0xffffffffu, 0x7fffffffffffffffull,
                        0x8000000000000000ull, 0xffffffffffffffffull
                    };
                    constexpr uint32_t floats[] = {
                        0, 0x80000000, 1, 0x00800000, 0x3f800000, 0xbf800000, 0x7fffffff, 0xffffffff
                    };
                    for (int j = 0; j < 32; ++j)
                    {
                        if (j && (pattern == 0 || (j + i) % 2))
                            input.r[j].ud[0] = integers[(j + i) % std::size(integers)];
                        input.fu[j] = floats[(j + i) % std::size(floats)];
                    }
                    input.fcr31 = i & 1 ? 0x01000001u : 0u;
                }
                const bool colourAlias = item.address == 0x102fa0 && i < 4;
                if (colourAlias)
                {
                    constexpr uint32_t first = bozo::kRamSize - 1;
                    constexpr uint32_t second = bozo::kScratchpadAt + bozo::kScratchpadSize - 3;
                    input.r[4].ud[0] = (i & 1) ? first : second;
                    input.r[5].ud[0] = first;
                    input.r[6].ud[0] = second;
                    input.fu[12] = i < 2 ? 0 : 0x3f800000;
                }
                if (item.address == 0x10af28 && i < 6)
                {
                    constexpr uint32_t headers[] = {
                        0x800000, 0x83ffa0, 0x83ff81, bozo::kRamSize - 0xc0,
                        bozo::kScratchpadAt + 0x1a8, bozo::kScratchpadAt + 0x1e0
                    };
                    input.r[4].ud[0] = headers[i];
                }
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
                    std::memcpy(bozo::decomp::at(ram.data(), block + 20, sizeof(links)), links, sizeof(links));
                    std::memcpy(bozo::decomp::at(actual.data(), block + 20, sizeof(links)), links, sizeof(links));
                }

                if ((item.address == 0x1b5100 || item.address == 0x1b5130) && i < 8)
                {
                    constexpr uint32_t header = 0x810000;
                    constexpr uint16_t cursors[] = {0, 1, 7, 0xffff, 0x8000, 0x7fff, 0, 0};
                    const uint16_t mask = i < 3 ? 7 : i == 7 ? 0 : 0xffff;
                    const uint32_t data = i == 7 ? header + 2 : 0x910000;
                    input.r[4].ud[0] = header;
                    input.r[5].ud[0] = 0xfacebeef;
                    for (auto *image : {ram.data(), actual.data()})
                    {
                        bozo::decomp::store<uint16_t>(image, header + 2, cursors[i]);
                        bozo::decomp::store<uint16_t>(image, header + 4, mask);
                        bozo::decomp::store<uint32_t>(image, header + 8, data);
                        if (i != 7)
                            bozo::decomp::store<uint16_t>(image, data + 2 * static_cast<int16_t>(cursors[i]), 0x8001);
                    }
                }

                const bool sharedExit = item.address == 0x2cbfc8 && i < 4;
                const bool advance = item.address == 0x2cbf50 && i < 4;
                constexpr uint32_t record = bozo::kRamSize - 0x40008;
                if (sharedExit || advance)
                {
                    constexpr uint32_t object = bozo::kRamSize - 0x100, table = 0x800000;
                    input.r[4].ud[0] = record;
                    for (auto *image : {ram.data(), actual.data()})
                    {
                        bozo::decomp::store<uint32_t>(image, record, object);
                        const unsigned index = advance ? (i == 3 ? 3 : 1) : 1 + (i & 1);
                        bozo::decomp::store<uint32_t>(image, record + 4, index);
                        if (advance)
                        {
                            bozo::decomp::store<uint32_t>(image, record + 8, i == 1 ? 0x1235 : 0x1220);
                            bozo::decomp::store<uint32_t>(image, table + 8, 0x789a);
                        }
                        bozo::decomp::store<uint8_t>(image, object + 0x26, i >> 1);
                        bozo::decomp::store<uint32_t>(image, 0x53cc8c, table);
                        bozo::decomp::store<uint32_t>(image, table, 0x1234);
                        bozo::decomp::store<uint32_t>(image, table + 4, 0x5678);
                    }
                }
                const bool guardedStore = item.address == 0x3c98f8 && i < 4;
                if (guardedStore)
                {
                    constexpr int64_t counts[] = {-1, 0, 1, 0x100000000ll};
                    input.r[4].ud[0] = counts[i] > 0 ? bozo::kRamSize - 0x14 : 0x10000000;
                    input.r[5].ud[0] = counts[i];
                }
                const bool crossing = item.address == 0x18db48 && i < 3;
                if (crossing)
                    input.r[4].ud[0] = i == 2 ? 7 : i;
                const bool pairedTails = item.address == 0x19c5c8 && i < 2;
                if (pairedTails)
                {
                    input.r[4].ud[0] = i;
                    input.r[29].ud[0] = 0x400000;
                }
                const bool chooseByte = item.address == 0x1d8270 && i < 2;
                if (chooseByte)
                {
                    const auto base = bozo::kRamSize - 0x21a9u;
                    input.r[4].ud[0] = base;
                    for (auto *image : {ram.data(), actual.data()})
                    {
                        bozo::decomp::store<uint8_t>(image, base + 0x21a8, i);
                        bozo::decomp::store<uint8_t>(image, base + 0x21a1, 0x12);
                        bozo::decomp::store<uint8_t>(image, base + 0x216e, 0x34);
                    }
                }
                const bool partialCopy = item.address == 0x366910 && i < 16;
                constexpr uint64_t payload = 0x8123456789abcdefull;
                if (partialCopy)
                {
                    constexpr uint32_t boundary = bozo::kRamSize - 0x40000u;
                    input.r[4].ud[0] = boundary - 0x58u + (i & 7);
                    input.r[5].ud[0] = (i < 8 ? bozo::kScratchpadAt + 0x80 : boundary - 12) + (i & 7);
                    for (auto *image : {ram.data(), actual.data()})
                        for (unsigned j = 0; j < 8; ++j)
                            bozo::decomp::store<uint8_t>(image, getRegU32(&input, 5) + j, payload >> (j * 8));
                }
                if (item.address == 0x1243f8 && i < 16)
                    input.r[4].ud[0] = bozo::kRamSize - 64 + i;
                if (pattern == 0 && i < 24)
                    input.r[29].ud[0] = 0x400000;
                if ((item.address == 0x343430 || item.address == 0x343b38) && i < 3)
                {
                    input.r[4].ud[0] = 0x810000;
                    input.r[5].ud[0] = 0x820000;
                    input.r[29].ud[0] = 0x400000;
                    for (auto *image : {ram.data(), actual.data()})
                    {
                        bozo::decomp::store<uint32_t>(image, 0x8200e0, 0x830000);
                        bozo::decomp::store<uint32_t>(image, 0x830020, i ? 0x840000 : 0);
                        bozo::decomp::store<uint32_t>(image, 0x840050, i == 2 ? 0x850000 : 0);
                        bozo::decomp::store<uint32_t>(image, 0x850990, 1);
                    }
                }
                uint32_t entry = 0;
                if (item.loop.step)
                {
                    if (item.loop.cleanup && pattern == 0 && i < 3)
                        prepareLoop(item, i, input, ram.data(), actual.data());
                    if (item.loop.cleanup && i % 10 == 7)
                        entry = item.loop.cleanup;
                    if (i % 5 == 4)
                    {
                        entry = item.loop.pc;
                        if (i == 4 && item.address == 0x15e7f8)
                            input.r[8].ud[0] = input.r[7].ud[0] = 0;
                        if (i == 4 && item.address == 0x244848)
                        {
                            constexpr uint32_t base = 0x810000;
                            input.r[9].ud[0] = base;
                            input.r[10].ud[0] = 126;
                            input.r[11].ud[0] = base + 16;
                            input.r[12].ud[0] = base + 12;
                            input.r[13].ud[0] = base + 8;
                            input.r[14].ud[0] = base + 4;
                        }
                        if (i == 4 && item.address == 0x2f11c8)
                            input.r[9].ud[0] = 0;
                        if (i == 4 && item.address == 0x447880)
                            input.r[8].ud[0] = 0;
                        if (i <= 14)
                            input.r[4 + i / 5].ud[0] = 0;
                        if (i == 19)
                            input.r[8].ud[0] = input.r[9].ud[0] = getRegU32(&input, 5) + 32;
                        if (i == 24)
                            input.r[16].ud[0] = 31;
                    }
                    input.cycleLimit = item.loop.cycles * (1 + i % 4);
                }
                if (!item.resumes.empty())
                {
                    flow = static_cast<Flow>(i % 6);
                    entry = flow == Flow::Resume ? item.resumes[stop].pc : flow == Flow::Enter ? item.address : 0;
                    if (flow == Flow::Yield)
                    {
                        input.cycleLimit = 0;
                        for (unsigned j = 0; j <= stop; ++j)
                            input.cycleLimit += item.resumes[j].cycles;
                    }
                    callResult = 0x810000;
                    alternateReturns = false;
                    floatResult = 0xbf800000;
                    alternateFloats = false;
                    if (pattern == 0 && i < 24)
                    {
                        constexpr uint32_t small[] = {0, 1, 0x1000, 0x10000};
                        for (int j = 1; j < 32; ++j)
                            input.r[j].ud[0] = small[i / 6];
                        input.r[29].ud[0] = 0x400000;
                        callResult = i / 6;
                        if (item.guards > 1)
                        {
                            constexpr uint64_t returns[] = {0, 1, ~uint64_t{}, 0x810000};
                            constexpr uint32_t floats[] = {0xbf800000, 0x3f800000, 0x40800000, 0x41900000};
                            input.r[2].ud[0] = callResult = returns[i / 6];
                            input.fu[0] = floatResult = floats[i / 6];
                            alternateFloats = i < 12;
                        }
                    }
                    if (item.guards && pattern == 0 && i < 12)
                        prepareGuard(item, i, input, ram.data(), actual.data());
                    if ((item.address == 0x16c298 || item.address == 0x16e6d8) && i < 6)
                    {
                        input.r[29].ud[0] = 0x400000;
                        input.r[4].ud[0] = input.r[17].ud[0] = 0x810000;
                        input.r[5].ud[0] = input.r[16].ud[0] = 0x820000;
                        input.r[6].ud[0] = input.r[18].ud[0] = 0x830000;
                        if (item.address == 0x16e6d8)
                        {
                            input.r[8].ud[0] = 0x870000;
                            input.r[16].ud[0] = 0x850010;
                            input.r[17].ud[0] = 0x830000;
                            input.r[18].ud[0] = 0x820000;
                        }
                        for (auto *image : {ram.data(), actual.data()})
                        {
                            bozo::decomp::store<uint32_t>(image, 0x820058, 0x840000);
                            bozo::decomp::store<uint32_t>(image, 0x840000, 0x850010);
                            bozo::decomp::store<uint32_t>(image, 0x84000c, 0x860000);
                        }
                    }
                    if (item.address == 0x345df8 && i < 6)
                    {
                        input.r[4].ud[0] = input.r[16].ud[0] = 0x810000;
                        input.r[29].ud[0] = 0x400000;
                        for (auto *image : {ram.data(), actual.data()})
                        {
                            bozo::decomp::store<uint32_t>(image, 0x810060, 0x820000);
                            bozo::decomp::store<uint32_t>(image, 0x820004, 1);
                            bozo::decomp::store<uint32_t>(image, 0x53cd38, 0x830000);
                        }
                    }
                    if (item.address == 0x1283a8 && i == 4)
                    {
                        entry = 0x1283cc;
                        input.r[2].ud[0] = 0;
                        input.r[16].ud[0] = 0x810000;
                        input.r[29].ud[0] = 0x400000;
                        for (auto *image : {ram.data(), actual.data()})
                            bozo::decomp::store<uint32_t>(image, 0x810000, 0xdeadbeef);
                    }
                }
                R5900Context probe, copy;
                std::memcpy(&probe, &input, sizeof(input));
                std::memcpy(&copy, &input, sizeof(input));
                sc3::decomp::Memory memory{actual.data()};
                sc3::decomp::Memory::Bindings bindings;
                if (item.rejoin)
                    memory.bindings = &bindings;
                unsigned skipped = 0;
                unsigned predictedCalls = 0;
                bool skipLoop = false;
                if (item.loop.step)
                {
                    probe.pc = entry ? entry : item.address;
                    if (!entry)
                        item.leaf(memory, probe);
                    skipLoop = item.loop.cleanup && (entry == item.loop.cleanup || memory.transfer);
                    if (skipLoop)
                        item.loop.finish(memory, probe);
                    while (memory.valid && !skipLoop)
                    {
                        memory.transfer = 0;
                        item.loop.step(memory, probe);
                        if (!memory.transfer)
                        {
                            item.loop.finish(memory, probe);
                            break;
                        }
                        if (bozo::checkpoint(actual.data(), &probe, nullptr, item.loop.cycles, item.loop.pc))
                            break;
                    }
                }
                else if (item.resumes.empty())
                    item.leaf(memory, probe);
                else
                {
                    probe.pc = entry ? entry : item.address;
                    calls = 0;
                    size_t first = flow == Flow::Resume ? stop + 1 : 0;
                    if (first)
                        item.resumes[first - 1].continuation(memory, probe);
                    else
                        item.leaf(memory, probe);
                    auto bypass = [&](size_t block) {
                        return memory.transfer == sc3::decomp::skipCall ? item.guards & (1u << block) : 0u;
                    };
                    skipped = bypass(first);
                    bool finished = true;
                    for (size_t j = first; (!skipped || item.rejoin) && j < item.resumes.size(); ++j)
                    {
                        if (skipped & (1u << j))
                        {
                            bindings.skippedBytes = item.resumes[j].pc - probe.pc;
                            memory.transfer = 0;
                            item.resumes[j].continuation(memory, probe);
                            continue;
                        }
                        if (bozo::checkpoint(actual.data(), &probe, nullptr, item.resumes[j].cycles, item.resumes[j].pc))
                        {
                            finished = false;
                            break;
                        }
                        simulateCall(&probe);
                        if (probe.pc != item.resumes[j].pc || probe.leaving)
                        {
                            finished = false;
                            break;
                        }
                        memory.transfer = 0;
                        item.resumes[j].continuation(memory, probe);
                        skipped |= bypass(j + 1);
                    }
                    predictedCalls = calls;
                    if (item.cleanup && finished && (!item.joinsResume || skipped))
                        item.cleanup(memory, probe);
                }
                if (advance)
                {
                    constexpr uint32_t indices[] = {1, 1, 2, 3};
                    constexpr uint32_t positions[] = {0x1220, 0x1234, 0x5664, 0x1220};
                    constexpr uint32_t limits[] = {0x1234, 0x1234, 0x5678, 0x789a};
                    if (!memory.valid || memory.read<uint32_t>(record + 4) != indices[i] ||
                        memory.read<uint32_t>(record + 8) != positions[i] ||
                        memory.read<uint32_t>(record + 12) != limits[i])
                    {
                        std::fprintf(stderr, "incorrect record advance at 0x%x round %d\n", item.address, i);
                        return 1;
                    }
                }
                if ((colourAlias && (!memory.valid || !memory.count || probe.r[2].ud[0] != input.r[4].ud[0])) ||
                    (partialCopy && (!memory.valid || probe.r[2].ud[0] != payload ||
                                     memory.read<uint64_t>(getRegU32(&input, 4) + 0x50) != payload)) ||
                    (sharedExit && (!memory.valid || memory.read<uint32_t>(record + 4) != (i == 1 ? 2u : 1u) ||
                                    memory.read<uint32_t>(record + 8) != (i == 1 ? 0x5678u : 0x1234u) ||
                                    memory.read<uint32_t>(record + 12) != (i == 1 ? 0x5678u : 0x1234u))) ||
                    (guardedStore && (!memory.valid || memory.count != (i >= 2 ? 1u : 0u))) ||
                    (crossing && (!memory.valid || probe.r[2].ud[0] != (i == 2 ? 18u : 17u) ||
                                  probe.r[3].ud[0] != 7)) ||
                    (pairedTails && (!memory.valid || memory.transfer != (i ? 2u : 1u) ||
                                     probe.r[4].ud[0] != (i ? 11u : 8u) || probe.r[29].ud[0] != 0x400000)) ||
                    (chooseByte && (!memory.valid || probe.r[2].ud[0] != (i ? 0x12u : 0x34u))))
                {
                    std::fprintf(stderr, "incorrect branch at 0x%x round %d\n", item.address, i);
                    return 1;
                }
                if (!memory.valid)
                    continue;
                uint8_t before[sc3::decomp::Memory::PendingStores::capacity][16];
                for (size_t j = 0; j < memory.count; ++j)
                {
                    const auto &store = memory.stores[j];
                    std::memcpy(before[j], memory.destination(store), store.size);
                }
                tailCalls = calls = 0;
                item.original(ram.data(), &input, nullptr, entry);
                const auto expectedCalls = calls;
                const auto expectedTails = item.resumes.empty() && !item.guarded ? item.tails : tailCalls;
                if (!item.resumes.empty())
                {
                    size_t count = item.resumes.size();
                    if (flow == Flow::Resume)
                        count -= stop + 1;
                    if (flow == Flow::Yield)
                        count = stop;
                    if (flow == Flow::Leave || flow == Flow::Redirect)
                        count = stop + 1;
                    if (skipped && item.rejoin)
                        count = predictedCalls;
                    else if (skipped)
                        count = std::countr_zero(skipped) - (flow == Flow::Resume ? stop + 1 : 0);
                    const bool finishes = flow == Flow::Resume || flow == Flow::Return || flow == Flow::Enter;
                    const auto transfer = item.guarded ? memory.transfer : item.tails;
                    if (expectedCalls != count || expectedTails != (finishes ? transfer : 0))
                    {
                        std::fprintf(stderr, "unexpected call count at 0x%x round %d\n", item.address, i);
                        return 1;
                    }
                }
                const size_t argumentBytes = calls * sizeof(arguments[0]);
                const size_t destinationBytes = calls * sizeof(destinations[0]);
                std::memcpy(expectedArguments, arguments, argumentBytes);
                std::memcpy(expectedDestinations, destinations, destinationBytes);
                tailCalls = calls = 0;
                item.replacement(actual.data(), &copy, nullptr, entry);
                bool mismatch = tailCalls != expectedTails || calls != expectedCalls ||
                                std::memcmp(expectedDestinations, destinations, destinationBytes) ||
                                std::memcmp(expectedArguments, arguments, argumentBytes) ||
                                std::memcmp(&copy, &input, sizeof(input)) != 0;
                if (item.address == 0x1283a8 && entry == 0x1283cc)
                    mismatch |= bozo::decomp::load<uint32_t>(actual.data(), 0x810000) != 0xdeadbeef;
                for (size_t j = 0; j < memory.count; ++j)
                {
                    const auto &store = memory.stores[j];
                    auto *expected = expectedAt(memory.destination(store), store.size);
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
                if (item.loop.step)
                {
                    if (skipLoop)
                        loopPaths[n] |= entry ? 16u : 32u;
                    else
                    {
                        loopPaths[n] |= entry ? 1u : 2u;
                        loopPaths[n] |= copy.leaving ? 4u : 8u;
                    }
                }
                if (skipped)
                    bypassed[n] |= skipped;
                else if (!item.resumes.empty())
                    paths[n][stop] |= 1u << static_cast<unsigned>(flow);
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
    {
        if (cases[i].loop.step && loopPaths[i] != (cases[i].loop.cleanup ? 63u : 15u))
        {
            std::fprintf(stderr, "no valid loop path at 0x%x (mask 0x%x)\n", cases[i].address, loopPaths[i]);
            ++missed;
        }
        if (!checked[i] || bypassed[i] != cases[i].guards)
        {
            std::fprintf(stderr, "no valid inputs at 0x%x (guards 0x%x, hit 0x%x)\n",
                         cases[i].address, cases[i].guards, bypassed[i]);
            ++missed;
        }
        for (size_t j = 0; j < paths[i].size(); ++j)
            if (paths[i][j] != 0x3f)
            {
                std::fprintf(stderr, "no valid inputs for all paths at 0x%x call %zu (mask 0x%x)\n",
                             cases[i].address, j, paths[i][j]);
                ++missed;
                break;
            }
    }
    std::printf("%u calls, %u routines missed, %zu total\n", total, missed, checked.size());
    return missed != 0;
}
