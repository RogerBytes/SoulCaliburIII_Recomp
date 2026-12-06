// Cheats, switched while playing from the Cheats tab of the settings window (F2), per side of the fight; the environment
// gives their values at launch (SC3_NO_AI, SC3_INFINITE_HEALTH, SC3_ONE_HIT_KO). Off by default, never in the game's save.
//
// What the game keeps, from its own code:
// - The two fighters at Fighters and Fighters + 0x1D780 (the fight's frame, 0x1A3F20, runs both while Scene is 8).
// - A fighter's side at + 0x20C0 (byte, 0 or 1: the per-side table at 0x4F6BF4; its pad is + 0x20C2), who plays it at
//   + 0x2118 (FighterInput: below 2 a pad, 0x40 a branch of its own, the rest the computer).
// - Its input words for the frame at + 0x20D8 to + 0x20E7: FighterInput copies a pad's in, leaves the AI's for the
//   computer, then turns them into the moves' (+ 0x20E8 on).
// - Its health, a float at + 0x37E4 of a full bar at + 0x37E0 (the HUD's bar is health / 240, 0x1A44A8): the life block at
//   + 0x37D0 that the hits' damage (0x1E3E70, 0x1D8C98) is taken from.
#include "sc3_port.h"

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace sc3::cheats
{
    namespace
    {
        constexpr uint32_t kFighterSize = 0x1D780u;
        constexpr uint32_t kSide = 0x20C0u, kPlayedBy = 0x2118u, kInput = 0x20D8u, kInputBytes = 0x10u;
        constexpr uint32_t kHealthFull = 0x37E0u, kHealth = 0x37E4u;
        constexpr uint32_t kFightScene = 8u, kPlayedByOwnBranch = 0x40u;
        constexpr float kOneHit = 1.0f;

        std::atomic<bool> g_noAi{false};
        std::atomic<uint32_t> g_infiniteHealth{0u}, g_oneHitKo{0u}; // one bit per side (bit 0: 1P)
        std::atomic<float> g_health[kSides] = {-1.0f, -1.0f};       // for the tab: < 0 not in a fight
        std::atomic<bool> g_computer[kSides] = {false, false};
        bool g_log = false;

        template <typename T>
        T get(const uint8_t *rdram, uint32_t address)
        {
            T v;
            std::memcpy(&v, rdram + (address & 0x1FFFFFFu), sizeof(T));
            return v;
        }
        template <typename T>
        void put(uint8_t *rdram, uint32_t address, T v)
        {
            std::memcpy(rdram + (address & 0x1FFFFFFu), &v, sizeof(T));
        }

        bool computer(const uint8_t *rdram, uint32_t fighter)
        {
            const uint32_t by = get<uint32_t>(rdram, fighter + kPlayedBy);
            return by >= 2u && by != kPlayedByOwnBranch;
        }

        // Digits 1 and 2 name the sides (SC3_INFINITE_HEALTH=12: both), any other value but 0 both.
        uint32_t envSides(const char *name)
        {
            const char *value = std::getenv(name);
            if (!value || !*value || std::string(value).find_first_not_of('0') == std::string::npos)
                return 0u;
            uint32_t mask = 0u;
            for (const char *c = value; *c; ++c)
            {
                if (*c < '1' || *c > '0' + static_cast<int>(kSides))
                    return kAllSides;
                mask |= 1u << (*c - '1');
            }
            return mask;
        }

        void fighterInput(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t fighter = getRegU32(ctx, 4);
            if (g_noAi.load(std::memory_order_relaxed) && computer(rdram, fighter))
                std::memset(rdram + ((fighter + kInput) & 0x1FFFFFFu), 0, kInputBytes);
            fn::FighterInput(rdram, ctx, runtime);
        }
    }

    bool noAi() { return g_noAi.load(std::memory_order_relaxed); }
    void setNoAi(bool on) { g_noAi.store(on, std::memory_order_relaxed); }
    uint32_t infiniteHealth() { return g_infiniteHealth.load(std::memory_order_relaxed); }
    void setInfiniteHealth(uint32_t sides) { g_infiniteHealth.store(sides & kAllSides, std::memory_order_relaxed); }
    uint32_t oneHitKo() { return g_oneHitKo.load(std::memory_order_relaxed); }
    void setOneHitKo(uint32_t sides) { g_oneHitKo.store(sides & kAllSides, std::memory_order_relaxed); }
    float health(uint32_t side) { return g_health[side].load(std::memory_order_relaxed); }
    bool computerSide(uint32_t side) { return g_computer[side].load(std::memory_order_relaxed); }

    void frame(uint8_t *rdram)
    {
        const bool fight = get<uint32_t>(rdram, addr::Scene) == kFightScene;
        const uint32_t infinite = g_infiniteHealth.load(std::memory_order_relaxed), oneHit = g_oneHitKo.load(std::memory_order_relaxed);
        static float s_logged[kSides] = {-1.0f, -1.0f};
        bool changed = false;
        for (uint32_t i = 0; i < kSides; ++i)
        {
            const uint32_t fighter = addr::Fighters + i * kFighterSize;
            const uint32_t side = get<uint8_t>(rdram, fighter + kSide) & 1u;
            const float full = get<float>(rdram, fighter + kHealthFull);
            const float found = get<float>(rdram, fighter + kHealth);
            float now = found;
            if (fight && full > 0.0f && now > 0.0f)
            {
                // Held while standing: a fighter already down is left to the game's round.
                if ((infinite >> side & 1u) && now < full)
                    put(rdram, fighter + kHealth, now = full);
                else if ((oneHit >> side & 1u) && !(infinite >> side & 1u) && now > kOneHit)
                    put(rdram, fighter + kHealth, now = kOneHit);
            }
            g_health[side].store(fight && full > 0.0f ? now : -1.0f, std::memory_order_relaxed);
            g_computer[side].store(fight && computer(rdram, fighter), std::memory_order_relaxed);
            changed |= fight && found != s_logged[side];
            s_logged[side] = fight ? found : -1.0f;
        }
        if (g_log && changed)
            std::fprintf(stderr, "[sc3:cheats] frame %u: 1P %s health %.1f, 2P %s health %.1f\n", get<uint32_t>(rdram, addr::FrameNumber),
                         computerSide(0) ? "computer" : "pad", s_logged[0], computerSide(1) ? "computer" : "pad", s_logged[1]);
    }

    void install(Registry &runtime)
    {
        const char *noAiValue = std::getenv("SC3_NO_AI");
        g_noAi.store(noAiValue && *noAiValue && *noAiValue != '0');
        g_infiniteHealth.store(envSides("SC3_INFINITE_HEALTH"));
        g_oneHitKo.store(envSides("SC3_ONE_HIT_KO"));
        const char *log = std::getenv("SC3_CHEATS_LOG");
        g_log = log && *log && *log != '0';
        runtime.registerFunction(addr::FighterInput, &fighterInput);
    }
}
