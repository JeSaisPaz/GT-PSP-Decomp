/* GT PSP EBOOT 0x000d5ef8 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d5ef8_op(R2TailObjM *self)
{
    u32 value;
    value = 0;
    if ((s32)self->u32_640 != 0) {
        value = r2_ext_000e111c(gt_ptr_from_u32((s32)self->u32_640));
    }
    return value;
}
