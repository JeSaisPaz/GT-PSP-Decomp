/* GT PSP EBOOT 0x000cba54 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000cba54_op(R2B03ObjE *self)
{
    u32 value;
    if (((self->s32_9c == 0) || (self->s32_12c == 3)) || (self->s32_12c == 2)) {
        return self->u32_b0;
    }
    value = r2_ext_000cba28(self);
    return value;
}
