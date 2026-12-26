/* GT PSP EBOOT 0x000a4f34 - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000a4f34_op(R2TailObjA *self)
{
    s32 value;
    u32 value_b;
    value_b = 0;
    if ((s32)self->u32_c != 0) {
        value = r2_ext_00151990((s32)self->u32_c);
        value_b = 0x3f800000;
        if (value == 0) {
            value_b = 0;
        }
    }
    return gt_fpu_from_bits(value_b);
}
