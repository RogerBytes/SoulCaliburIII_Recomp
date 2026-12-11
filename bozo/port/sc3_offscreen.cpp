// What the game does with the frame drawn so far, with no GS. The sun flare's depth probe: 0x163650 reads an 8 x 8 block of Z
// around the sun through 0x13BDF0 (sceGsExecStoreImage, PSMZ32 into a0's buffer), answered from the Renderer's depth read back.
// The glow: 0x1725C0 builds a chain at the layer's end (the frame to half size, to quarter size, blurred back and forth half a
// texel, back to half size, added onto the frame with FIX), drawn here on the Renderer's targets. The shadows: tasks 0x1F70E0
// (set up), 0x1F8598 (each object's volume: two GIF streams by the sign of a triangle's winding, adding and taking away in a
// count target), 0x1F7530 (the count resolved) and 0x1F6C48 (the frame blended toward the shadow colour where it counted): the
// count is the Renderer's stencil.
#include "sc3_log.h"
#include "sc3_draw.h"

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <map>

namespace sc3::offscreen
{
    namespace
    {
        constexpr float kOffsetX = 2048.0f - 320.0f - 0.5f, kOffsetY = 2048.0f - 224.0f - 0.5f;
        constexpr uint8_t kHalf = kGlowHalf, kQuarter = 2u, kBlur = 3u;

        constexpr uint32_t kSpr = 0x70000000u;
        constexpr float kFadeOn = 1.0f / 255.0f;

        uint32_t load32(const uint8_t *rdram, uint32_t address)
        {
            uint32_t value = 0;
            std::memcpy(&value, rdram + (address & 0x01FFFFFFu), 4u);
            return value;
        }

        uint8_t *g_rdram = nullptr, *g_spr = nullptr;
        uint64_t g_frames = 0, g_glows = 0, g_setups = 0, g_volumes = 0, g_volumesDropped = 0, g_triangles = 0, g_darkens = 0;

        uint8_t *guest(uint32_t address)
        {
            return (address & 0xF0000000u) == kSpr ? g_spr + (address & 0x3FFFu) : g_rdram + (address & kRamMask);
        }

        template <typename T>
        T peek(uint32_t address)
        {
            T value;
            std::memcpy(&value, guest(address), sizeof(T));
            return value;
        }

        template <typename T>
        void poke(uint32_t address, T value)
        {
            std::memcpy(guest(address), &value, sizeof(T));
        }

        uint32_t peek32(uint32_t address) { return peek<uint32_t>(address); }
        float peekFloat(uint32_t address) { return peek<float>(address); }

        void returnFrom(R5900Context *ctx) { ctx->pc = getRegU32(ctx, 31); }

        // A game function on the override's own context: a0.. from the list, f12, the result in v0.
        uint32_t callGame(uint32_t address, uint8_t *rdram, R5900Context *ctx, Runtime *runtime, std::initializer_list<uint32_t> args, float f12 = 0.0f)
        {
            auto own = std::make_unique<R5900Context>(*ctx);
            own->leaving = 0;
            int reg = 4;
            for (uint32_t arg : args)
                setRegU32(own.get(), reg++, arg);
            own->f[12] = f12;
            setRegU32(own.get(), 31, 0u);
            own->pc = address;
            guestFunction(address)(rdram, own.get(), runtime);
            ctx->cycles = own->cycles;
            ctx->checkpoints = own->checkpoints;
            return getRegU32(own.get(), 2);
        }

        struct Glow
        {
            uint32_t mode = 0, colour = 0, fix = 0, blurs = 0, reference = 0;
        };

        void io(bozo::state::Archive &a, Glow &glow) { bozo::state::fields(a, glow.mode, glow.colour, glow.fix, glow.blurs, glow.reference); }

        // A quad over the whole target: its corners in GS coordinates, u and v over the source.
        void wholeTarget(bozo::render::Renderer &renderer, const bozo::render::Material &material, uint32_t colour, float shiftU, float shiftV)
        {
            bozo::render::Vertex v[6];
            const float corners[6][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 0}, {1, 1}, {0, 1}};
            for (int i = 0; i < 6; ++i)
            {
                v[i].x = kOffsetX + corners[i][0] * 640.0f;
                v[i].y = kOffsetY + corners[i][1] * 448.0f;
                v[i].u = corners[i][0] + shiftU;
                v[i].v = corners[i][1] + shiftV;
                v[i].rgba = colour;
            }
            renderer.draw(material, draw::kIdentity, v, 6u);
        }

        bozo::render::Material targetCopy(uint8_t target, uint8_t source)
        {
            bozo::render::Material m;
            m.textured = true;
            m.blend = bozo::render::Material::Blend::Opaque;
            m.depthTest = m.depthWrite = false;
            m.fromFrame = 1u;
            m.target = target;
            m.source = source;
            m.frameWidth = 640u;
            m.frameHeight = 448u;
            return m;
        }

        void drawGlow(bozo::render::Renderer &renderer, const Glow &glow)
        {
            constexpr uint32_t kWhite = 0x80808080u;
            renderer.setTargetSize(kHalf, 320u, 224u);
            renderer.setTargetSize(kQuarter, 160u, 112u);
            renderer.setTargetSize(kBlur, 160u, 112u);
            // The frame to half size only where its alpha is at or above the glow's reference: the game's copy has TEST
            // ATE, ATST GEQUAL, AREF the reference, AFAIL KEEP (0x170100 on SCES, the reference shifted into TEST_2),
            // over the half image cleared to black first. Without the test, the whole frame was added back onto itself:
            // the title screen and the menus showed 1.3 to 1.6 times brighter than on the console (the comparison bench,
            // 11/12; glows of the menus: mode 0x48, fix 0x1E and 0x88, references 0x28 and 0xDE). The frame keeps alpha
            // up to 0x80: a reference above it lets nothing through, as on the console for every pixel drawn at 0x80 or
            // below. Reference 0 (the layer's end, 0x1725C0) passes everything: the copy as it was.
            bozo::render::Material toHalf = targetCopy(kHalf, 0u);
            if (glow.reference != 0u)
            {
                bozo::render::Material clear = targetCopy(kHalf, 0u);
                clear.textured = false;
                clear.fromFrame = 0u;
                wholeTarget(renderer, clear, 0x80000000u, 0.0f, 0.0f);
                toHalf.frameAlpha = true;
                toHalf.alphaTest = true;
                toHalf.alphaFunc = bozo::render::Material::AlphaFunc::GreaterEqual;
                toHalf.alphaRef = static_cast<uint8_t>(std::min<uint32_t>(glow.reference, 0xFFu));
            }
            wholeTarget(renderer, toHalf, kWhite, 0.0f, 0.0f);
            wholeTarget(renderer, targetCopy(kQuarter, kHalf), kWhite, 0.0f, 0.0f);
            const float texelU = 0.5f / 160.0f, texelV = 0.5f / 112.0f;
            for (uint32_t i = 0; i < glow.blurs; ++i)
            {
                wholeTarget(renderer, targetCopy(kBlur, kQuarter), kWhite, texelU, -texelV);
                wholeTarget(renderer, targetCopy(kQuarter, kBlur), kWhite, -texelU, texelV);
            }
            wholeTarget(renderer, targetCopy(kHalf, kQuarter), kWhite, 0.0f, 0.0f);
            bozo::render::Material add = targetCopy(0u, kHalf);
            const uint32_t code = glow.mode == 0x44u ? 0x64u : glow.mode == 0x42u ? 0x62u : glow.mode == 0x48u ? 0x68u : 0x0Au;
            if (code != 0x0Au)
            {
                add.blend = bozo::render::Material::Blend::Alpha;
                add.gsBlend = true;
                add.blendA = static_cast<uint8_t>(code & 3u);
                add.blendB = static_cast<uint8_t>((code >> 2) & 3u);
                add.blendC = static_cast<uint8_t>((code >> 4) & 3u);
                add.blendD = static_cast<uint8_t>((code >> 6) & 3u);
                add.blendFix = static_cast<uint8_t>(glow.fix);
            }
            add.colourMask = 7u;
            wholeTarget(renderer, add, glow.colour, 0.0f, 0.0f);
        }

        // 0x1725C0 (mode, colour, fix, reference, blurs): linked at the current layer's end as 0x10E1F8 links it. Its alpha test
        // on the frame's alpha has reference 0 from its one caller, which passes everything.
        void glowLayerEnd(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            Glow glow;
            glow.mode = getRegU32(ctx, 4);
            glow.colour = getRegU32(ctx, 5);
            glow.fix = getRegU32(ctx, 6);
            glow.blurs = std::min<uint32_t>(getRegU32(ctx, 8), 16u);
            uint32_t each;
            std::memcpy(&each, rdram + addr::Renderer + 0x64u, 4);
            ++g_glows;
            if (twoD::dump2d())
            {
                static uint32_t before[4] = {};
                if (glow.mode != before[0] || glow.colour != before[1] || glow.fix != before[2] || glow.blurs != before[3])
                    sc3::log::printf("[sc3:glow] mode %#x colour %#x fix %#x blurs %u\n", glow.mode, glow.colour, glow.fix, glow.blurs);
                before[0] = glow.mode, before[1] = glow.colour, before[2] = glow.fix, before[3] = glow.blurs;
            }
            if (ot::linkLayerBucket(rdram, static_cast<int>(each) - 1, [glow](bozo::render::Renderer &renderer) { drawGlow(renderer, glow); }))
            {
                uint8_t *spr = bozo::port::scratchpad(runtime);
                uint32_t half, base;
                std::memcpy(&half, spr + 4u, 4);
                half ^= 1u;
                std::memcpy(spr + 4u, &half, 4);
                std::memcpy(&base, spr + 8u + half * 4u, 4);
                std::memcpy(spr, &base, 4);
            }
            ctx->pc = getRegU32(ctx, 31);
        }

        void sunFlare(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            if (ot::hidden(addr::SunFlare))
                returnFrom(ctx);
            else
                fn::SunFlare(rdram, ctx, runtime);
        }

        void storeImage(uint8_t *rdram, R5900Context *ctx, Runtime *)
        {
            const int32_t x = getRegS32(ctx, 7);
            const int32_t y = getRegS32(ctx, 8);
            const uint32_t w = std::min<uint32_t>(getRegU32(ctx, 9), 64u), h = std::min<uint32_t>(getRegU32(ctx, 10), 64u);
            const uint32_t dest = getRegU32(ctx, 6) & kRamMask;
            // In 16:9 the place is left as the game works it out: the view's matrix (+0x448) it projects the sun by has the 3D's
            // 16:9 width in it, as the sky's has (brought in three quarters, the block sat off the sun, on what stands before
            // it, and the flare showed in front of the monuments).
            bozo::render::Renderer &renderer = bozo::render::Renderer::instance();
            // PS2X_DETERMINISTIC=1 (the robot, the proofs, later the netplay): the block read as nothing drawn (the sun
            // shows), never from the GPU. The depth read back is the frame the PC presented last or the one before, at the
            // PC's resolution and anti-aliasing: two runs with the same pad script parted on the flare's strength (a few
            // floats at 0x88CDDD and 0x89BB14, the title's demo fight, frame 9780, 09/12), and two players with other
            // settings would. A character before the sun no longer dims its flare in this mode.
            static const bool deterministic = [] {
                const char *e = std::getenv("PS2X_DETERMINISTIC");
                return e && *e == '1';
            }();
            if (!deterministic)
                renderer.wantDepth();
            uint32_t zMin = ~0u, zMax = 0u, rawSeen = 0u, seen = 0u;
            float sunZ = 0.0f, slack = 0.0f;
            std::memcpy(&sunZ, rdram + dest + 0x120u, 4);
            std::memcpy(&slack, rdram + dest + 0x124u, 4);
            for (uint32_t j = 0; j < h; ++j)
                for (uint32_t i = 0; i < w; ++i)
                {
                    uint32_t z = 0;
                    if (!deterministic)
                        renderer.depthAt(kOffsetX + static_cast<float>(x + static_cast<int32_t>(i)), kOffsetY + static_cast<float>(y + static_cast<int32_t>(j)), z);
                    z &= 0xFFFFFFu;
                    zMin = std::min(zMin, z), zMax = std::max(zMax, z);
                    rawSeen += static_cast<float>(z) - sunZ < sunZ * slack ? 1u : 0u;
                    // The far scenery (1 / w under 0.004: Z under about 5500) read as nothing drawn: the sun sits among
                    // it, and its see-through layers (the Egyptian sea's glitter, clouds), their depth written a little
                    // nearer, covered the sun in the probe from frame to frame: the flare came and went.
                    if (z < 5500u)
                        z = 0u;
                    seen += static_cast<float>(z) - sunZ < sunZ * slack ? 1u : 0u;
                    std::memcpy(rdram + dest + (j * w + i) * 4u, &z, 4);
                }
            // Test (SC3_2D_DUMP): the sun's probe as it changes: the sun's Z and slack, the block's Z, the texels counted
            // as showing the sun (of w x h) as read and once the far scenery is taken away.
            if (twoD::dump2d())
            {
                static uint32_t before = ~0u;
                if (seen != before || rawSeen != seen)
                    sc3::log::printf("[sc3:sun] at %d %d sun z %.0f slack %.3f block z %u..%u shows %u (read %u) of %u\n", x, y, sunZ, slack,
                                 zMin, zMax, seen, rawSeen, w * h);
                before = seen;
            }
            ctx->pc = getRegU32(ctx, 31);
        }

        // The glow an object keeps: 0x1705B0 (buffer, mode, colour, fix, reference, blurs) builds it into the object's buffer, then
        // 0x172E90 (object, its +0x50 the buffer) has it CALLed each frame through 0x104350's batch list, under the last 2D.
        std::map<uint32_t, Glow> g_glowBuffers;

        void glowBufferBuild(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            Glow &glow = g_glowBuffers[getRegU32(ctx, 4)];
            glow.mode = getRegU32(ctx, 5);
            glow.colour = getRegU32(ctx, 6);
            glow.fix = getRegU32(ctx, 7);
            glow.blurs = std::min<uint32_t>(getRegU32(ctx, 9), 16u);
            glow.reference = getRegU32(ctx, 8);
            sc3::log::printf("[sc3:offscreen] glow buffer %#x: mode %#x colour %#x fix %#x reference %#x blurs %u\n", getRegU32(ctx, 4), glow.mode, glow.colour, glow.fix, glow.reference, glow.blurs);
            fn::GlowBufferBuild(rdram, ctx, runtime);
        }

        void glowBufferDraw(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            if (ot::hidden(addr::GlowBufferDraw))
            {
                returnFrom(ctx);
                return;
            }
            const auto it = g_glowBuffers.find(peek32(getRegU32(ctx, 4) + 0x50u));
            if (it == g_glowBuffers.end())
            {
                fn::GlowBufferDraw(rdram, ctx, runtime);
                return;
            }
            const Glow glow = it->second;
            ++g_glows;
            ot::linkLayerBucket(rdram, static_cast<int>(peek32(addr::Renderer + 0x64u)) - 1, [glow](bozo::render::Renderer &renderer) { drawGlow(renderer, glow); });
            returnFrom(ctx);
        }

        // ---- the shadows

        void taskDone() { poke<uint8_t>(peek32(kSpr + 0x24u) + 0x25u, 1u); }

        bozo::render::Material volumeMaterial()
        {
            bozo::render::Material m;
            m.textured = false;
            m.blend = bozo::render::Material::Blend::Opaque;
            m.depthTest = true;
            m.depthWrite = false;
            m.colourMask = 0u;
            return m;
        }

        // 0x1F70E0: whether this frame has shadows (0x4F8403: bit 0 on, bit 2 none this frame), then the count emptied.
        void shadowSetup(uint8_t *rdram, R5900Context *ctx, Runtime *)
        {
            returnFrom(ctx);
            const int8_t before = peek<int8_t>(addr::ShadowFlags);
            uint8_t flags = peek<uint8_t>(addr::Game + 0xAC1u) == 0u && peek<int8_t>(addr::ShadowWanted) > 0 ? 1u : 0u;
            poke<uint8_t>(addr::ShadowFlags, flags);
            if (flags == 0u)
            {
                poke<uint8_t>(addr::ShadowWanted, 0u);
                taskDone();
                return;
            }
            if (peek<uint8_t>(addr::Game + 0xACBu) != 0u || peek32(peek32(addr::EnvState) + 0x158u) == 0u)
                poke<uint8_t>(addr::ShadowFlags, flags | 4u);
            if (peek32(peek32(kSpr + 0x24u) + 0x40u) == 0u)
            {
                flags = peek<uint8_t>(addr::ShadowFlags);
                uint32_t which = peek32(addr::ShadowFighter1) == 0u ? 1u : 0u;
                if (peek32(addr::ShadowFighter2) == 0u)
                    which |= 2u;
                if ((flags & 4u) == 0u)
                {
                    if (which == 1u)
                        poke<uint8_t>(addr::ShadowFlags, flags | 3u);
                    else if (which == 2u)
                        poke<uint8_t>(addr::ShadowFlags, static_cast<uint8_t>((flags & ~3u) | 2u));
                    else if (which == 3u)
                        poke<uint8_t>(addr::ShadowFlags, flags | 4u);
                }
            }
            if (peek<uint8_t>(addr::ShadowFlags) & 4u)
            {
                poke<uint8_t>(addr::ShadowFlags, static_cast<uint8_t>((peek<uint8_t>(addr::ShadowFlags) & 0xFEu) | (static_cast<uint8_t>(before) & 1u)));
                return;
            }
            ++g_setups;
            ot::appendGif(rdram, [](bozo::render::Renderer &renderer)
                          {
                              bozo::render::Material m = volumeMaterial();
                              m.depthTest = false;
                              m.stencilClear = true;
                              wholeTarget(renderer, m, 0u, 0.0f, 0.0f);
                          });
            poke<uint32_t>(kSpr + 0x64u, 0xFFFFu);
            poke<uint32_t>(kSpr + 0x6Cu, 0u);
            poke<uint32_t>(kSpr + 0x60u, 0xFFFFu);
            poke<uint32_t>(kSpr + 0x68u, 0u);
        }

        struct V4
        {
            float x = 0, y = 0, z = 0, w = 0;
        };

        // 0x1F8598 (object): the volume as a triangle strip (+8 count, at most 247; +0xC 0x40-byte entries, the point at +0x10, +0xC
        // not 0 for a vertex that only starts a strip), taken to the screen by the view's matrix (times the object's +0x10 when
        // +0x1D), each triangle counted up or down by the sign of its screen winding and which way the object's +0 goes. A point
        // nearer than w 0.08 or off the GS's coordinate range drops the object (+0x2C -1). +0xA: the GIF list (0), else depth 0.1.
        void shadowVolumes(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            returnFrom(ctx);
            const uint32_t object = getRegU32(ctx, 4);
            if (peek<uint8_t>(object + 0x1Eu) == 0u)
                return;
            uint32_t entry = peek32(object + 0xCu);
            const uint32_t count = std::min<uint32_t>(peek<uint16_t>(object + 8u), 0xF7u);
            if (entry == 0u || (entry & 0xFu) != 0u)
                return;
            float m[16];
            uint32_t matrix = peek32(peek32(addr::View) + 0x448u);
            const uint32_t sp = getRegU32(ctx, 29) - 0x90u;
            if (peek<uint8_t>(object + 0x1Du) != 0u)
            {
                setRegU32(ctx, 29, sp);
                callGame(addr::MatrixMul, rdram, ctx, runtime, {sp, matrix, peek32(object + 0x10u)});
                setRegU32(ctx, 29, sp + 0x90u);
                matrix = sp;
            }
            for (int i = 0; i < 16; ++i)
                m[i] = peekFloat(matrix + static_cast<uint32_t>(i) * 4u);
            const bool firstAdds = peek<uint64_t>(object) == 0x42u;
            auto up = std::make_shared<std::vector<bozo::render::Vertex>>(), down = std::make_shared<std::vector<bozo::render::Vertex>>();
            bozo::render::Vertex history[2];
            V4 p17, p18;
            for (uint32_t i = 0; i < count; ++i, entry += 0x40u)
            {
                const float x = peekFloat(entry + 0x10u), y = peekFloat(entry + 0x14u), z = peekFloat(entry + 0x18u);
                V4 v;
                v.x = m[12] + m[0] * x + m[4] * y + m[8] * z;
                v.y = m[13] + m[1] * x + m[5] * y + m[9] * z;
                v.z = m[14] + m[2] * x + m[6] * y + m[10] * z;
                v.w = m[15] + m[3] * x + m[7] * y + m[11] * z;
                if (v.w < 0.08f)
                {
                    poke<float>(object + 0x2Cu, -1.0f);
                    ++g_volumesDropped;
                    return;
                }
                const float q = 1.0f / v.w;
                v.x *= q;
                v.y *= q;
                v.z *= q;
                const int32_t ix = fp::ps2FpuCvtWS(v.x * 16.0f), iy = fp::ps2FpuCvtWS(v.y * 16.0f), iz = fp::ps2FpuCvtWS(v.z * 16.0f);
                if (((static_cast<uint32_t>(ix) >> 16) | (static_cast<uint32_t>(iy) >> 16)) != 0u)
                {
                    poke<float>(object + 0x2Cu, -1.0f);
                    ++g_volumesDropped;
                    return;
                }
                bozo::render::Vertex g;
                g.x = static_cast<float>(ix) / 16.0f;
                g.y = static_cast<float>(iy) / 16.0f;
                g.z = static_cast<float>((static_cast<uint32_t>(iz) >> 4) & 0xFFFFFFu);
                g.rgba = 0x80808080u;
                if (peek32(entry + 0xCu) != 0u)
                {
                    p18 = p17;
                    p17 = v;
                }
                else
                {
                    const float e1x = (i & 1u) ? p18.x - v.x : v.x - p18.x, e1y = (i & 1u) ? p18.y - v.y : v.y - p18.y;
                    const float e2x = (i & 1u) ? p17.x - v.x : p17.x - p18.x, e2y = (i & 1u) ? p17.y - v.y : p17.y - p18.y;
                    p18 = p17;
                    p17 = v;
                    const bool first = std::signbit(e1x * e2y - e2x * e1y);
                    if (i >= 2u)
                    {
                        std::vector<bozo::render::Vertex> &into = first == firstAdds ? *up : *down;
                        into.insert(into.end(), {history[0], history[1], g});
                    }
                }
                history[0] = history[1];
                history[1] = g;
            }
            poke<float>(object + 0x2Cu, 1.0f);
            ++g_volumes;
            g_triangles += (up->size() + down->size()) / 3u;
            ot::Draw draw = [up, down](bozo::render::Renderer &renderer)
            {
                bozo::render::Material m = volumeMaterial();
                m.stencilOp = bozo::render::Material::StencilOp::IncrementWrap;
                if (!up->empty())
                    renderer.draw(m, draw::kIdentity, up->data(), static_cast<uint32_t>(up->size()));
                m.stencilOp = bozo::render::Material::StencilOp::DecrementWrap;
                if (!down->empty())
                    renderer.draw(m, draw::kIdentity, down->data(), static_cast<uint32_t>(down->size()));
            };
            if (peek<uint8_t>(object + 0xAu) == 0u)
                ot::appendGif(rdram, std::move(draw));
            else
            {
                const float z = fp::ps2_fmul(0.1f, 0.12f);
                ot::linkLayerBucket(rdram, fp::ps2FpuCvtWS(fp::ps2_fmul(z, peekFloat(addr::Renderer + 0x34u))), std::move(draw));
            }
        }

        // 0x1F7530: the count target read as Z16S: nothing to draw with a stencil.
        void shadowResolve(uint8_t *, R5900Context *ctx, Runtime *)
        {
            returnFrom(ctx);
            if (peek<uint8_t>(addr::ShadowFlags) == 0u)
                taskDone();
        }

        // 0x1F6C48: the shadow colour (two of the environment's colour slots, mixed by which of two lights is on, or by their
        // weights), the frame blended toward it where a volume counted.
        void shadowDarken(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            returnFrom(ctx);
            if (peek<uint8_t>(addr::Game + 0xACBu) != 0u || peek32(peek32(addr::EnvState) + 0x158u) == 0u)
                return;
            const uint8_t flags = peek<uint8_t>(addr::ShadowFlags);
            if (flags == 0u)
            {
                taskDone();
                return;
            }
            if (flags & 4u)
                return;
            const uint32_t slots = peek32(addr::EnvSlots);
            const auto slot = [&](uint32_t which) { return slots + callGame(addr::EnvSlot, rdram, ctx, runtime, {which}) * 16u + 0x1510u; };
            const auto copy16 = [&](uint32_t from, uint32_t to)
            {
                poke<uint64_t>(to, peek<uint64_t>(from));
                poke<uint64_t>(to + 8u, peek<uint64_t>(from + 8u));
            };
            if ((flags & 3u) == 2u)
            {
                const uint32_t from = slot(0x80000002u);
                copy16(from, slot(0x80000004u));
            }
            else if ((flags & 3u) == 3u)
            {
                const uint32_t from = slot(0x80000004u);
                copy16(from, slot(0x80000002u));
            }
            uint32_t a = slot(0x80000002u), b = slot(0x80000004u);
            uint32_t lights = peekFloat(addr::Fighter1Light) < -1.0f ? 1u : 0u;
            if (peekFloat(addr::Fighter2Light) < -1.0f)
                lights |= 2u;
            if (lights == 1u)
                a = b;
            else if (lights == 2u)
                b = a;
            const uint32_t sp = getRegU32(ctx, 29) - 0x60u;
            const uint32_t mixed = sp + 0x10u;
            setRegU32(ctx, 29, sp);
            const float wa = peekFloat(a + 0xCu), wb = peekFloat(b + 0xCu);
            const auto lerp = [&](float t) { callGame(addr::ColourLerp, rdram, ctx, runtime, {mixed, a, b}, t); };
            if (peek<uint8_t>(addr::Game + 0xAD0u) < 2u)
                lerp(wb < wa ? 0.75f : 0.25f);
            else if (wa < 1.0f / 128.0f)
                copy16(b, mixed);
            else if (wb < 1.0f / 128.0f)
                copy16(a, mixed);
            else
                lerp(wa < wb ? 0.75f : 0.25f);
            const uint32_t colour = callGame(addr::ColourBytes, rdram, ctx, runtime, {mixed}, 255.0f);
            setRegU32(ctx, 29, sp + 0x60u);
            ++g_darkens;
            if (ot::hidden(addr::ShadowDarken))
                return;
            ot::appendGif(rdram, [colour](bozo::render::Renderer &renderer)
                          {
                              bozo::render::Material m;
                              m.textured = false;
                              m.blend = bozo::render::Material::Blend::Alpha;
                              m.gsBlend = true;
                              m.depthTest = m.depthWrite = false;
                              m.stencilNotZero = true;
                              m.colourMask = 7u;
                              wholeTarget(renderer, m, colour, 0.0f, 0.0f);
                          });
        }

        template <void (*Hook)(uint8_t *, R5900Context *, Runtime *)>
        void hooked(uint8_t *rdram, R5900Context *ctx, Runtime *runtime)
        {
            g_rdram = rdram;
            g_spr = bozo::port::scratchpad(runtime);
            Hook(rdram, ctx, runtime);
        }
    }

    void displayCopy(uint8_t *rdram, bozo::render::Renderer &renderer)
    {
        if (ot::hidden(addr::DisplayCopy))
            return;
        const uint32_t display = load32(rdram, addr::Display);
        if (display == 0u)
            return;
        bozo::render::Material copy = targetCopy(0u, 0u);
        copy.nearest = true;
        copy.textureFunction = bozo::render::Material::TextureFunction::Highlight2;
        float fade = 0.0f;
        std::memcpy(&fade, rdram + display + 0xE0u, 4u);
        copy.fog = fade > kFadeOn;
        copy.fogColour = load32(rdram, display + 0x60u);
        // SC3_2D_DUMP: the copy's fade and colours each time they change (a screen left black: the gallery).
        const bool trace = twoD::dump2d();
        // With the screen's brightness (display + 0x54, 0x160) and the scene changer's fade (0x4F3808 + 0x54, its state
        // 0x6C/0x70, its step 0x4F44C0/0x4F44C4, the loading screen's 0x5FACCC/0x5FACD4).
        static uint32_t seen[16] = {};
        uint32_t now[16] = {display, load32(rdram, display + 0xE0u), load32(rdram, display + 0x60u), load32(rdram, display + 0x64u),
                            load32(rdram, display + 0x68u), load32(rdram, display + 0x54u), load32(rdram, display + 0x160u),
                            load32(rdram, 0x4F3808u + 0x54u), load32(rdram, 0x4F3808u + 0x6Cu), load32(rdram, 0x4F3808u + 0x70u),
                            load32(rdram, 0x4F44C0u), load32(rdram, 0x5FACCCu), load32(rdram, 0x5FACD4u), load32(rdram, 0x46EA30u),
                            load32(rdram, 0x4F2EC0u), load32(rdram, 0x4F2EDCu)};
        if (trace && std::memcmp(now, seen, sizeof(now)) != 0)
        {
            std::memcpy(seen, now, sizeof(now));
            float bright = 0.0f, scale = 0.0f, sceneFade = 0.0f;
            std::memcpy(&bright, &now[5], 4u), std::memcpy(&scale, &now[6], 4u), std::memcpy(&sceneFade, &now[7], 4u);
            sc3::log::printf(
                         "[sc3:display] copy: display %x fade %g colour %08x rgba %08x fog %08x bright %g x %g scene fade %g state %d %d "
                         "stepping %d loading %d %d other %x input %08x %08x\n",
                         display, fade, now[2], now[3], now[4], bright, scale, sceneFade, static_cast<int32_t>(now[8]),
                         static_cast<int32_t>(now[9]), static_cast<int32_t>(now[10]), static_cast<int32_t>(now[11]),
                         static_cast<int32_t>(now[12]), now[13], now[14], now[15]);
        }
        // SC3_2D_DUMP, in the gallery (scene 0x1F) once a second: its menu objects (class 0x580410 at +0x4C), their state
        // (+0x130), next state (+0x132) and frames in it (+0x134), which bring the screen's brightness back at 30.
        static uint32_t galleryFrames = 0;
        if (trace && load32(rdram, addr::Scene) == 0x1Fu && (++galleryFrames < 90u || galleryFrames % 60u == 1u))
        {
            int found = 0;
            for (uint32_t a = 0x100000u; a + 0x140u < 0x2000000u && found < 4; a += 4u)
                if (load32(rdram, a) == 0x00580410u && a >= 0x4Cu)
                {
                    const uint32_t object = a - 0x4Cu;
                    sc3::log::printf("[sc3:display] gallery object %x: state %d next %d frames %d\n", object,
                                 static_cast<int16_t>(load32(rdram, object + 0x130u)), static_cast<int16_t>(load32(rdram, object + 0x130u) >> 16),
                                 static_cast<int32_t>(load32(rdram, object + 0x134u)));
                    ++found;
                }
            if (found == 0)
                sc3::log::printf("[sc3:display] gallery: no object of class 0x580410\n");
            // The screen fade 0x1A2A20 starts and 0x1A2BA8 steps each frame (0x4F3808: +0x30 kind, 2 = in, which brings the
            // brightness back; +0x38 rounds, +0x40 step, +0x44 level, copied to display + 0xE0), and the gallery's loads
            // (*0x4F3C3C: +0x0C, +0x20, set when done).
            float step = 0.0f, level = 0.0f;
            const uint32_t stepBits = load32(rdram, 0x4F3808u + 0x40u), levelBits = load32(rdram, 0x4F3808u + 0x44u);
            std::memcpy(&step, &stepBits, 4u), std::memcpy(&level, &levelBits, 4u);
            const uint32_t data = load32(rdram, 0x4F3C3Cu);
            sc3::log::printf("[sc3:display] gallery fade: kind %d rounds %d step %g level %g; loads %x: %x %x\n",
                         static_cast<int32_t>(load32(rdram, 0x4F3808u + 0x30u)), static_cast<int32_t>(load32(rdram, 0x4F3808u + 0x38u)),
                         step, level, data, data != 0u && data < 0x2000000u ? load32(rdram, data + 0x0Cu) : 0u,
                         data != 0u && data < 0x2000000u ? load32(rdram, data + 0x20u) : 0u);
        }
        bozo::render::Vertex v[6];
        const float corners[6][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 0}, {1, 1}, {0, 1}};
        for (int i = 0; i < 6; ++i)
        {
            v[i].x = kOffsetX + corners[i][0] * 640.0f;
            v[i].y = kOffsetY + corners[i][1] * 448.0f;
            v[i].u = corners[i][0];
            v[i].v = corners[i][1];
            v[i].rgba = load32(rdram, display + 0x64u);
            v[i].fog = static_cast<float>(load32(rdram, display + 0x68u) & 0xFFu) / 255.0f;
        }
        renderer.draw(copy, draw::kIdentity, v, 6u);
        if (!options::deflicker())
            return;
        // 1, 2, 1 over three lines: the copy samples half a line up (v 0 on bilinear), PMODE 0x8063 averages DISPFB1 (DBY 1) and DISPFB2.
        bozo::render::Material line = targetCopy(0u, 0u);
        line.nearest = true;
        line.gsBlend = true;
        line.blendA = 0u, line.blendB = 1u, line.blendC = 2u, line.blendD = 1u, line.blendFix = 0x40u;
        wholeTarget(renderer, line, 0x80808080u, 0.0f, 1.0f / 448.0f);
        wholeTarget(renderer, line, 0x80808080u, 0.0f, -1.0f / 448.0f);
    }

    void frameDone()
    {
        if (++g_frames % 250u != 0u)
            return;
        statsLine("[sc3:offscreen] 250 frames: glows %llu; shadows: set up %llu, volumes %llu (%llu triangles, %llu dropped), darkened %llu\n", static_cast<unsigned long long>(g_glows),
                  static_cast<unsigned long long>(g_setups), static_cast<unsigned long long>(g_volumes), static_cast<unsigned long long>(g_triangles), static_cast<unsigned long long>(g_volumesDropped),
                  static_cast<unsigned long long>(g_darkens));
        g_glows = g_setups = g_volumes = g_triangles = g_volumesDropped = g_darkens = 0;
    }

    void state(bozo::state::Archive &a) { bozo::state::fields(a, g_glowBuffers, g_frames); }

    void install(Registry &runtime)
    {
        runtime.registerFunction(addr::ShadowSetup, &hooked<shadowSetup>);
        runtime.registerFunction(addr::ShadowVolumes, &hooked<shadowVolumes>);
        runtime.registerFunction(addr::ShadowResolve, &hooked<shadowResolve>);
        runtime.registerFunction(addr::ShadowDarken, &hooked<shadowDarken>);
        runtime.registerFunction(addr::StoreImage, &storeImage);
        runtime.registerFunction(addr::GlowLayerEnd, &hooked<glowLayerEnd>);
        runtime.registerFunction(addr::GlowBufferBuild, &hooked<glowBufferBuild>);
        runtime.registerFunction(addr::GlowBufferDraw, &hooked<glowBufferDraw>);
        runtime.registerFunction(addr::SunFlare, &hooked<sunFlare>);
    }
}
