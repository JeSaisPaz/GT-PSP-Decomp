/* GT PSP EBOOT 0x000a5344 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a5344_op(R2TailObjA *self)
{
    s32 value;
    if (((s32)self->u32_c == 0) || (value = r2_ext_00151894((s32)self->u32_c), value == 0)) {
        return 0;
    }
    return 1;
}
