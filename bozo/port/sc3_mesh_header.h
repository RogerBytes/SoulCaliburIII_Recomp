#pragma once

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace sc3::meshes
{
    constexpr uint32_t kFlagProgramA = 0x40000u, kFlagRaw = 0x20000u, kFlagShineA = 0x1000000u, kFlagShineB = 0x2000000u;
    constexpr uint32_t kFlagLights = 0x800000u, kFlagNoLights = 0x8000000u, kFlagLightRows = 0x20000000u, kFlagColourScale = 0x400000u;

    // What 0x10AD18 sends to VU TOP + 0x1AD for a part: 19 quadwords, the VU1 setups load them into vf14-vf31 and
    // vi1 / vi3 / vi12 / vi15, which later parts without one keep using.
    struct Header
    {
        uint32_t q[19][4] = {};
        bool valid = false;
        bool shine = false; // 0x10AFE8's layout, loaded by A:0x1C80
        // As the VU reads a float: no infinity or NaN (exponent 255 is the largest magnitude), no denormals.
        float f(int qword, int lane) const
        {
            uint32_t bits = q[qword][lane];
            const uint32_t exponent = (bits >> 23) & 0xFFu;
            if (exponent == 0xFFu)
                bits = (bits & 0x80000000u) | 0x7F7FFFFFu;
            else if (exponent == 0u)
                bits &= 0x80000000u;
            float v;
            std::memcpy(&v, &bits, 4);
            return v;
        }
        struct Floats
        {
            float v[19][4];
            float f(int qword, int lane) const { return v[qword][lane]; }
        };
        Floats floats() const
        {
            Floats out;
            for (int qword = 0; qword < 19; ++qword)
                for (int lane = 0; lane < 4; ++lane)
                    out.v[qword][lane] = f(qword, lane);
            return out;
        }
    };

    inline void setFloat(Header &h, int qword, int lane, float v) { std::memcpy(&h.q[qword][lane], &v, 4); }

    struct MeshSetup
    {
        using Row = uint32_t[4];
        Row matrices[2][4];
        Row offset, scale, depth, fogLimits, lightLimits;
        float fogColour[4];
        Row lightDirections[4], lightColours[4];
        Row ambient, reflectionColour, highlight, lightW;
        Row textureScale;
        float scroll[4];
        Row reflection[3], eye;
        float reflectionOffset[4];
    };

    struct MeshTransfer
    {
        uint32_t matrices, indices, boneCount;
        uint32_t reserved[3];
        uint32_t header, material, materialQwords;
        uint32_t start, cursor;
        uint32_t reserved2[2];
        uint32_t pending;

        void consume()
        {
            pending = header = matrices = material = 0;
        }

        bool needsFlush(uint32_t capacity, uint32_t qwords) const
        {
            return start + capacity - 16u < cursor + qwords * 16u;
        }
    };

    static_assert(offsetof(MeshSetup, fogColour) == 0xd0);
    static_assert(offsetof(MeshSetup, textureScale) == 0x1a0);
    static_assert(offsetof(MeshSetup, reflectionOffset) == 0x200);
    static_assert(offsetof(MeshTransfer, header) == 0x18);
    static_assert(offsetof(MeshTransfer, cursor) == 0x28);
    static_assert(offsetof(MeshTransfer, pending) == 0x34);

    inline constexpr uint32_t setupOffset = 0x100;

    inline const MeshSetup &setup(const uint8_t *scratchpad)
    {
        return *reinterpret_cast<const MeshSetup *>(scratchpad + setupOffset);
    }

    inline MeshTransfer &transfer(uint8_t *scratchpad)
    {
        return *reinterpret_cast<MeshTransfer *>(scratchpad + 0x350);
    }

    inline uint32_t partFlags(const uint8_t *scratchpad)
    {
        uint32_t flags;
        std::memcpy(&flags, scratchpad + 0x1bfc, sizeof(flags));
        return flags;
    }

    inline bool buildHeader(const MeshSetup &state, bool material, uint32_t flags, uint32_t jump, Header &h)
    {
        const bool shine = flags & kFlagShineA;
        if (!shine && (flags & kFlagShineB))
            return false;
        const auto &matrix = state.matrices[(flags & kFlagProgramA) ? 0 : 1];
        std::memcpy(h.q, matrix, sizeof(matrix));
        const auto row = [&](int at, const MeshSetup::Row &values) { std::memcpy(h.q[at], values, sizeof(values)); };
        const auto &st = state.textureScale;
        const float u = std::bit_cast<float>(st[0]), v = std::bit_cast<float>(st[1]);
        auto &control = h.q[shine ? 14 : 17];
        control[0] = 0x8000u;
        control[1] = material ? 0x19fu : 0u;
        control[2] = jump;
        control[3] = state.depth[3];
        h.valid = true;
        h.shine = shine;
        if (shine)
        {
            std::memcpy(h.q + 4, state.reflection, sizeof(state.reflection));
            row(7, state.offset);
            row(8, state.scale);
            row(9, state.depth);
            row(10, state.reflectionColour);
            row(11, state.eye);
            setFloat(h, 12, 0, u * -0.5f);
            setFloat(h, 12, 1, v * -0.5f);
            h.q[12][2] = 0;
            setFloat(h, 13, 0, -(state.reflectionOffset[0] + 0.5f) * u);
            setFloat(h, 13, 1, -(state.reflectionOffset[1] + 0.5f) * v);
            setFloat(h, 13, 2, 1.0f);
            return true;
        }
        row(12, state.ambient);
        row(13, state.offset);
        row(14, state.scale);
        row(15, state.fogLimits);
        row(16, state.lightLimits);
        row(18, st);
        if (flags & kFlagColourScale)
        {
            constexpr float scale = std::bit_cast<float>(0x3b808080u);
            setFloat(h, 14, 3, h.f(14, 3) * scale);
            setFloat(h, 15, 0, h.f(15, 0) * scale);
        }
        if (!(flags & kFlagLights))
        {
            setFloat(h, 4, 0, state.scroll[0] * u);
            setFloat(h, 4, 1, state.scroll[1] * v);
        }
        else if (flags & kFlagNoLights)
        {
            h.q[4][0] = h.q[4][1] = 0;
        }
        else
        {
            std::memcpy(h.q + 4, state.lightDirections, sizeof(state.lightDirections));
            std::memcpy(h.q + 8, state.lightColours, sizeof(state.lightColours));
            if (flags & kFlagLightRows)
            {
                for (int i = 0; i < 4; ++i)
                    h.q[4 + i][3] = state.lightW[i];
                row(11, state.highlight);
            }
        }
        return true;
    }
}
