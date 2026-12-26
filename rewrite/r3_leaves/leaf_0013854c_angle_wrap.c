/* GT PSP EBOOT 0x0013854C - wrap one angle into [-pi, pi], calling 0x1384F0 beyond three half turns. */
#include "r3_leaves.h"

float leaf_0013854c_angle_wrap(const float *angle_ptr)
{
    const float pi = r3_bits_f32(0x40490FDBu);
    const float neg_pi = r3_bits_f32(0xC0490FDBu);
    const float two_pi = r3_bits_f32(0x40C90FDBu);
    const float three_pi = r3_bits_f32(0x4116CBE4u);
    const float neg_three_pi = r3_bits_f32(0xC116CBE4u);
    float angle = *angle_ptr;
    float value = angle;
    int far = 0;

    if (angle < neg_pi) {
        if (angle < neg_three_pi)
            far = 1;
        else
            value = gt_fpu_add(angle, two_pi);
    } else if (pi <= angle) {
        if (three_pi < angle)
            far = 1;
        else
            value = gt_fpu_sub(angle, two_pi);
    }
    if (far)
        return r3_fn_001384f0(&value);
    return value;
}
