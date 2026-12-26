/* GT PSP EBOOT 0x000e398c - sample a course angle and forward the record to a helper */
#include "r2_tail_ops.h"
void r2_tail_000e398c_op(float value, float angle, R2TailContextHolder *holder, void *arg)
{
    R2TailCallContext *ctx = GT_LOAD_P(R2TailCallContext, holder->context);
    float out_a[3];
    float out_b[3];
    r2_ext_000cf90c(value, 0.0f, ctx->state_61c, out_a, out_b, 6);
    r2_ext_000e3894(angle, holder, arg, out_a, out_b);
}
