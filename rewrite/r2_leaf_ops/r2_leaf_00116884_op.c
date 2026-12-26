/* GT PSP EBOOT 0x00116884 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00116884_op(float value_float, float value_b_float, float value_c_float, R2LeafOpObjY *self)
{
    u32 value = gt_fpu_bits(value_float);
    u32 value_b = gt_fpu_bits(value_b_float);
    u32 value_c = gt_fpu_bits(value_c_float);
    self->u32_e4 = value;
    self->u32_ec = value_c;
    self->u32_e8 = value_b;
    return;
}
