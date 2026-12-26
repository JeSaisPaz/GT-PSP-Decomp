/* GT PSP EBOOT 0x000e0b48 - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000e0b48_op(R2TailObjD *self, u32 value2)
{
    return r2_ext_000e8b1c(self->u32_0, value2);
}
