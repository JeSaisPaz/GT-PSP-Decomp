/* GT PSP EBOOT 0x00152540 - compute the transformed chassis vectors and normalized steer blend. */
#include "r3_leaves.h"

void leaf_00152540_write_chassis_vectors(R3CarHolder *self)
{
    R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
    const float factor = spec->value_70;
    R3ChassisValues *values = r3_fn_001511b0(self);
    float blend;
    values->value_00 = gt_fpu_sub(car->value_10, r3_mul(factor, car->value_1C));
    values->value_04 = gt_fpu_sub(car->value_18, r3_mul(factor, car->value_24));
    values->value_08 = gt_fpu_neg(gt_fpu_sub(car->value_14, r3_mul(factor, car->value_20)));
    values->value_0C = gt_fpu_sub(car->value_40, r3_mul(factor, car->value_4C));
    values->value_10 = gt_fpu_sub(car->value_48, r3_mul(factor, car->value_54));
    values->value_14 = gt_fpu_neg(gt_fpu_sub(car->value_44, r3_mul(factor, car->value_50)));
    blend = gt_fpu_add(r3_mul(gt_fpu_div(car->value_520, spec->value_78), -0.5f), 0.5f);
    if (blend < 0.0f)
        blend = 0.0f;
    else if (1.0f < blend)
        blend = 1.0f;
    values->value_18 = blend;
}
