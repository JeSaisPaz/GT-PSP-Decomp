/* GT PSP EBOOT 0x000a537c - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a537c_op(R2TailObjA *self)
{
    u32 value;
    value = 0;
    if ((s32)self->u32_c != 0) {
        value = r2_ext_00151208((s32)self->u32_c);
    }
    return value;
}
