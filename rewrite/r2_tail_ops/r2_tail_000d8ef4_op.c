/* GT PSP EBOOT 0x000d8ef4 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d8ef4_op(R2TailObjM *self, s32 value)
{
    u32 value_b;
    s32 value_c;
    u32 value_d;
    value_c = self->s32_c0;
    value_d = self->u32_618;
    value_b = r2_ext_000fa518(self->u32_14);
    r2_ext_000e5054(0.0f, value_c + (value * 0x2f8), value_d, value_b, 0);
    return;
}
