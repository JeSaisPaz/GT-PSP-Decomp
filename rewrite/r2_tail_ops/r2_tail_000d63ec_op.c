/* GT PSP EBOOT 0x000d63ec - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d63ec_op(R2TailObjM *self)
{
    u32 value;
    value = 1;
    if ((s32)self->u32_640 != 0) {
        value = r2_ext_000e272c((s32)self->u32_640, 0);
    }
    return value;
}
