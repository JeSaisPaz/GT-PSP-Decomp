/* GT PSP EBOOT 0x00136d80 - suspension travel outputs and the D4 travel over the D1 or D2 softening. */
#include "r3_leaves.h"

float leaf_00136d80_suspension_ratio(R3CarHolder *self, float *out_x, float *out_abs, float *out_pos, float *out_neg, float *out_scaled)
{
    R3CarPhysics *state = GT_LOAD_P(R3CarPhysics, self->car);
    const float x = state->value_5AC;
    const float floor_value = r3_bits_f32(0x411CCCCDu);
    float divisor;
    if (out_x != 0)
        *out_x = x;
    if (out_abs != 0)
        *out_abs = state->value_5A8;
    if (out_pos != 0)
        *out_pos = state->value_57C;
    if (out_neg != 0)
        *out_neg = gt_fpu_neg(state->value_580);
    if (out_scaled != 0)
        *out_scaled = r3_mul(state->value_594, r3_bits_f32(0x3915656Cu));
    divisor = 0.0f <= x ? state->value_57C : state->value_580;
    if (divisor <= floor_value)
        divisor = floor_value;
    return gt_fpu_div(x, divisor);
}
