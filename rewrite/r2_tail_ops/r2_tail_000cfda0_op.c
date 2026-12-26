/* GT PSP EBOOT 0x000cfda0 - build an angle result from a mode-specific course record */
#include "r2_tail_ops.h"
R2TailAngleResult *r2_tail_000cfda0_op(R2TailAngleResult *out, R2TailContextHolder *holder, u32 index, s32 mode)
{
    R2TailCallContext *ctx = GT_LOAD_P(R2TailCallContext, holder->context);
    float angle;
    float converted;
    u32 count;
    r2_ext_000cef9c(out);
    if (mode == 10 || mode == 13 || mode == 14 ||
        r2_ext_000d0e08(&ctx->field_4) != 0) {
        angle = r2_ext_000d21e0(&ctx->field_4, index);
        out->angle_18 = angle;
        converted = r2_ext_000cebc8(angle, ctx->state_61c);
        if (mode == 13)
            count = 2;
        else if (mode == 14)
            count = 1;
        else
            count = 6;
        r2_ext_000cf90c(converted, 0.0f, ctx->state_61c, out->out_a, out->out_b, count);
        out->value_1c = r2_ext_000d0e34(&ctx->field_4, index);
        out->flag_20 = 1;
    }
    return out;
}
