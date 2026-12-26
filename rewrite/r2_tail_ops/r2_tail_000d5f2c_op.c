/* GT PSP EBOOT 0x000d5f2c - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d5f2c_op(R2TailObjM *self, u32 value2)
{
    u32 value;
    value = 0;
    if ((s32)self->u32_640 != 0) {
        value = r2_ext_000e3004((s32)self->u32_640, value2);
    }
    return value;
}
