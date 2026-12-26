/* GT PSP EBOOT 0x000d6a40 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d6a40_op(R2TailObjM *self, s32 value, u32 value_b)
{
    r2_ext_000e4a24(self->s32_c0 + (value * 0x2f8), value_b);
    return;
}
