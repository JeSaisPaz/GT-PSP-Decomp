/* GT PSP EBOOT 0x000d756c - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d756c_op(R2TailObjM *self, u32 value, u32 value_b)
{
    s32 value_c;
    u32 value_d;
    value_c = r2_ext_000fa518(self->u32_14);
    value_d = 0;
    if (value_c != 0) {
        value_d = r2_ext_000f6b84(value_c, value, value_b);
    }
    return value_d;
}
