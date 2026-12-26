/* GT PSP EBOOT 0x000d6aa4 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d6aa4_op(R2TailObjM *self)
{
    u32 value;
    if ((s32)self->u32_14c == 0) {
        return 0;
    }
    value = r2_ext_000f4b18((s32)self->u32_14c);
    return value;
}
