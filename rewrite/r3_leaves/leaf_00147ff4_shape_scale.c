/* GT PSP EBOOT 0x00147FF4 - clamp the product through the shape ramp when the parameter byte is set. */
#include "r3_leaves.h"

float leaf_00147ff4_shape_scale(float first, float second, R3ShapeParams *params)
{
    float product = r3_mul(first, second);

    if (params->byte_DB != 0u) {
        float peak = params->value_E0;
        float ceiling = params->value_DC;
        float ramp = r3_mul(ceiling, gt_fpu_add(r3_mul(peak, -0.5f), 1.0f));

        if (r3_mul(ceiling, gt_fpu_sub(1.0f, peak)) < product) {
            if (product < ceiling) {
                float difference = gt_fpu_sub(ceiling, product);
                ramp = gt_fpu_add(
                    ramp,
                    gt_fpu_div(r3_mul(difference, difference),
                               r3_mul(ceiling, r3_mul(peak, -2.0f))));
            }
            if (gt_fpu_div(ramp, second) < first)
                first = gt_fpu_div(ramp, second);
        }
    }
    return first;
}
