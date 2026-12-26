/* GT PSP EBOOT 0x000a51a0 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a51a0_op(R2TailObjA *self)
{
    u32 value;
    value = 0x31;
    if ((s32)self->u32_c != 0) {
        value = r2_ext_001514c8((s32)self->u32_c);
    }
    return value;
}
