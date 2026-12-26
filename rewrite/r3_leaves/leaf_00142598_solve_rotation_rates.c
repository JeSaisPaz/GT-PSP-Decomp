/* GT PSP EBOOT 0x00142598 - solve the two rotation rates and twist from the car's sine/cosine pair. */
#include "r3_leaves.h"

void leaf_00142598_solve_rotation_rates(R3CarHolder *self)
{
    R3CarPhysics *state = GT_LOAD_P(R3CarPhysics, self->car);
    const float tiny = r3_bits_f32(0x3A83126Fu);
    const float negative_tiny = r3_bits_f32(0xBA83126Fu);
    float a0, a1, b0, b1;
    float inverse, a, b, offset, c1, s1, twist;

    r3_fn_003458ac(state->value_6FC, &a0, &a1);
    if (a1 < tiny && negative_tiny < a1)
        return;
    r3_fn_003458ac(state->value_700, &b0, &b1);
    inverse = gt_fpu_div(1.0f, a1);
    a = state->value_6F0;
    b = state->value_6F8;
    offset = state->value_6F4;
    c1 = b1;
    s1 = b0;
    state->value_6EC = r3_mul(inverse, gt_fpu_sub(r3_mul(b, c1), r3_mul(a, s1)));
    state->value_6E4 = gt_fpu_add(r3_mul(a, c1), r3_mul(b, s1));
    twist = r3_mul(gt_fpu_sub(r3_mul(b, c1), r3_mul(a, s1)), a0);
    state->value_6E8 = gt_fpu_add(offset, r3_mul(inverse, twist));
}
