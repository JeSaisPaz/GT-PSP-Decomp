/* GT PSP EBOOT 0x000d5c50 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d5c50_op(R2TailObjM *self)
{
    u32 value;
    if ((s32)self->u32_640 == 0) {
        return 0;
    }
    value = r2_ext_000e1dc4((s32)self->u32_640);
    return value;
}
