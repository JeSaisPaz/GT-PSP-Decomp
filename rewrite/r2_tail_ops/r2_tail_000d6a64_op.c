/* GT PSP EBOOT 0x000d6a64 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d6a64_op(R2TailObjM *self, s32 value)
{
    return r2_ext_000e445c(self->s32_c0 + (value * 0x2f8));
}
