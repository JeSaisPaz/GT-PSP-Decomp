/* GT PSP EBOOT 0x000cc580 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000cc580_op(float value_float, R2LeafOpObjJ *self, s32 value_b)
{
    u32 value = gt_fpu_bits(value_float);
    self->arr_u32_0[value_b] = value;
    return;
}
