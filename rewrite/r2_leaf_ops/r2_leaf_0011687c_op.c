/* GT PSP EBOOT 0x0011687c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_0011687c_op(float value_float, R2LeafOpObjY *self)
{
    u32 value = gt_fpu_bits(value_float);
    self->u32_1c = value;
    return;
}
