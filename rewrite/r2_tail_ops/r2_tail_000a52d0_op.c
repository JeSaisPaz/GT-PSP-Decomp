/* GT PSP EBOOT 0x000a52d0 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a52d0_op(R2TailObjA *self)
{
    s32 value;
    if (((s32)self->u32_c == 0) || (value = r2_ext_0015187c((s32)self->u32_c), value != 2)) {
        return 0;
    }
    return 1;
}
