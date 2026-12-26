/* GT PSP EBOOT 0x001166a0 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_001166a0_op(float value_float, float value_b_float, R2LeafOpObjY *self)
{
    u32 value = gt_fpu_bits(value_float);
    u32 value_b = gt_fpu_bits(value_b_float);
    u32 value_c;
    u32 value_d;
    value_c = self->u32_c;
    value_d = self->u32_10;
    self->u32_c = value;
    self->u32_10 = value_b;
    self->u32_20 = value_d;
    self->u32_24 = value_c;
    return;
}
