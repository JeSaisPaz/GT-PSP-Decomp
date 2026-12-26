/* GT PSP EBOOT 0x000e350c - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000e350c_op(R2TailObjD *self)
{
    u32 value;
    value = 0;
    if ((s32)self->u32_8 != 0) {
        value = r2_ext_000d90e4((s32)self->u32_8, self->u32_4);
    }
    return value;
}
