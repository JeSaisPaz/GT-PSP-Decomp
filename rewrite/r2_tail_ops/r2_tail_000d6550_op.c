/* GT PSP EBOOT 0x000d6550 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d6550_op(R2TailObjM *self, s32 value, s32 value_b, u32 value_c)
{
    if (value_b == -1) {
        value_b = value;
    }
    r2_ext_000e3edc(self->s32_c0 + (value * 0x2f8), value_c, value_b);
    return;
}
