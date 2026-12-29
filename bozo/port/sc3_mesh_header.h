#pragma once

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
}
