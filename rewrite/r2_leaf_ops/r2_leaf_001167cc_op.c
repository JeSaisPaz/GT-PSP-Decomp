/* GT PSP EBOOT 0x001167cc - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_001167cc_op(float value_float, float value_b_float, R2LeafOpObjY *self)
{
    u32 value = gt_fpu_bits(value_float);
    u32 value_b = gt_fpu_bits(value_b_float);
    self->u32_18 = value_b;
    self->u32_14 = value;
    return;
}
