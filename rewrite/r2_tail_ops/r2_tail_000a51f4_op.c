/* GT PSP EBOOT 0x000a51f4 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a51f4_op(R2TailObjA *self)
{
    s32 value;
    if (((s32)self->u32_c == 0) || (value = r2_ext_0015141c((s32)self->u32_c), value == 0)) {
        return 0;
    }
    return 1;
}
