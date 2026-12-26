/* GT PSP EBOOT 0x000cfd10 - reset an angle result and fill it from a course object */
#include "r2_tail_ops.h"
R2TailAngleResult *r2_tail_000cfd10_op(R2TailAngleResult *out, R2TailContextHolder *holder)
{
    R2TailCallContext *ctx = GT_LOAD_P(R2TailCallContext, holder->context);
    s32 object;
    float angle;
    r2_ext_000cef9c(out);
    object = r2_ext_000d64b0(ctx);
    if (object != 0) {
        angle = r2_ext_000f9d68((u32)object);
        out->angle_18 = angle;
        r2_ext_000cf90c(angle, 0.0f, ctx->state_61c, out->out_a, out->out_b, 6);
        out->value_1c = r2_ext_000f99d0((u32)object);
        out->flag_20 = 1;
    }
    return out;
}
