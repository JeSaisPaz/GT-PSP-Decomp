/* GT PSP EBOOT 0x000d2b38 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d2b38_op(R2TailObjM *self)
{
    u32 value;
    value = 1;
    if ((s32)self->u32_640 != 0) {
        value = r2_ext_000e09d8((s32)self->u32_640);
    }
    return value;
}
