/* GT PSP EBOOT 0x000a5504 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000a5504_op(R2B08ObjA *self)
{
    u32 value;
    if ((s32)self->u32_c == 0) {
        return 1;
    }
    value = r2_ext_00136808((s32)self->u32_c);
    return value;
}
