/* GT PSP EBOOT 0x000e34a0 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000e34a0_op(R2TailObjD *self)
{
    u32 value;
    value = 0;
    if ((s32)self->u32_8 != 0) {
        value = r2_ext_000d767c((s32)self->u32_8, self->u32_4);
    }
    return value;
}
