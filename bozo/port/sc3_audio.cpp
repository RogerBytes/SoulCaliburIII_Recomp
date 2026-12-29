#include "sc3_group_fade_state.h"
#include "sc3_port.h"

namespace sc3::audio
{
    namespace
    {
        void groupFade(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t group = getRegU32(ctx, 4) & 0xFFu;
            const auto fade = memory::groupFades(rdram).bind(rdram, group, getRegU32(ctx, 6), ctx->f[13]);
            if (!fade)
            {
                fn::GroupFade(rdram, ctx, runtime);
                return;
            }
            const float from = ctx->f[12];
            ctx->f[13] = fade->target;
            fn::GroupFade(rdram, ctx, runtime);
            fade->restoreStart(from);
        }
    }

    void install(Registry &runtime)
    {
        runtime.registerFunction(addr::GroupFade, &groupFade);
    }
}
