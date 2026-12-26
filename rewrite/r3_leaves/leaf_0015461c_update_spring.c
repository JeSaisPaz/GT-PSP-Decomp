/* GT PSP EBOOT 0x0015461C - apply per-wheel spring loads and update the car +0x18 value. */
#include "r3_leaves.h"

void leaf_0015461c_update_spring(R3CarHolder *self)
{
    R3CarSpec *setup = GT_LOAD_P(R3CarSpec, self->spec);
    R3CarPhysics *car;
    float sum = 0.0f;
    u32 i;

    if (setup->byte_140E == 0u)
        return;
    for (i = 0u; i < 4u; ++i) {
        float load = r3_fn_00154410(self, i);
        R3WheelState *wheel = r3_fn_00151300(self, i);
        float factor;

        wheel->value_CC = gt_fpu_sub(wheel->value_CC, load);
        factor = setup->values_20[(s32) (1u - (i >> 1))];
        sum = gt_fpu_sub(sum, r3_mul(load, factor));
    }
    car = GT_LOAD_P(R3CarPhysics, self->car);
    car->value_18 = gt_fpu_add(car->value_18, r3_mul(sum, 0.5f));
    r3_fn_00150870(self);
}
