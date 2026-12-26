/* GT PSP EBOOT 0x000d5ffc - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000d5ffc_op(R2TailObjM *self, s32 value)
{
    s32 value_b;
    r2_ext_000ce320(self->u32_618, gt_ptr_from_u32(value));
    value_b = r2_ext_000d5fd8();
    return value + value_b;
}
