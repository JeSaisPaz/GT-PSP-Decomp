/* GT PSP EBOOT 0x000e3544 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000e3544_op(R2B08ObjA *self)
{
    u32 value;
    if ((s32)self->u32_8 == 0) {
        return 0xffffffff;
    }
    value = r2_ext_000d8858((s32)self->u32_8, self->u32_4);
    return value;
}
