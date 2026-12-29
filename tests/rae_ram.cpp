#include "sc3_rae.cpp"

#include <cassert>

bool sc3::options::quickSaves() { return true; }
bool sc3::draw::cardTells(uint32_t) { return true; }
void sc3::draw::cardMessage(uint32_t, uint32_t) {}

static int motions;
RecompiledFunction sc3::guestFunction(uint32_t) { return [](uint8_t *, R5900Context *, Runtime *) { ++motions; }; }

int main()
{
    using namespace sc3;
    static_assert(kRamBytes == bozo::kRamSize);
    std::vector<uint8_t> ram(kRamBytes);
    R5900Context ctx{};
    auto *data = ram.data();
    constexpr uint32_t base = kRamBytes - 0x200000;

    setRegU32(&ctx, 3, 0x30u);
    setRegU32(&ctx, 16, 0x80000000u | base);
    rae::fighterSlotA(data, &ctx, nullptr);
    assert(memory::load<uint16_t>(data, base + 0x1c8) == 9);
    if (kRamBytes > bozo::kConsoleRamSize)
        assert(memory::load<uint16_t>(data, (base + 0x1c8) % bozo::kConsoleRamSize) == 0);

    setRegU32(&ctx, 4, base);
    rae::setMotion(data, &ctx, nullptr);
    assert(motions == 1);
    setRegU32(&ctx, 4, kRamBytes - 0x2000u);
    rae::setMotion(data, &ctx, nullptr);
    assert(motions == 1);

    setRegU32(&ctx, 31, rae::kTextWrapperReturn);
    setRegU32(&ctx, 29, kRamBytes - 4);
    setRegU32(&ctx, 17, base);
    const auto set = [&](uint32_t at, uint32_t value) { memory::write(data, at, &value, sizeof(value)); };
    set(kRamBytes - 4, rae::kCardStates);
    set(base + 0x64, 60);
    rae::cardWait(data, &ctx, 0);
    assert(memory::load<uint32_t>(data, base + 0x64) == 1);
    set(0x54, 60);
    setRegU32(&ctx, 17, 0xfffffff0);
    rae::cardWait(data, &ctx, 0);
    assert(memory::load<uint32_t>(data, 0x54) == 60);
}
