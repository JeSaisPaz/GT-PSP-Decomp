/* GT PSP EBOOT 0x000a529c - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a529c_op(R2TailObjA *self)
{
    u32 value;
    value = 1;
    if ((s32)self->u32_c != 0) {
        value = r2_ext_00151760((s32)self->u32_c);
    }
    return value;
}
