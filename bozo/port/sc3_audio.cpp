#include "sc3_group_fade_state.h"
#include "sc3_port.h"

namespace sc3::audio
{
    namespace
    {
        void groupFade(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t group = getRegU32(ctx, 4) & 0xFFu;
            const uint32_t level = getRegU32(ctx, 6);
            const auto &fades = memory::groupFades(rdram);
            if (group >= fades.tasks.size() || level == 0u)
            {
                fn::GroupFade(rdram, ctx, runtime);
                return;
            }
            const float from = ctx->f[12];
            ctx->f[13] = fades.target(rdram, group, level, ctx->f[13]);
            fn::GroupFade(rdram, ctx, runtime);
            fades.restoreStart(rdram, group, level, from);
        }
    }

    void install(Registry &runtime)
    {
        runtime.registerFunction(addr::GroupFade, &groupFade);
    }
}
