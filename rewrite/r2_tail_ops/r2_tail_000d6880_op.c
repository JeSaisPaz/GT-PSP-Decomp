/* GT PSP EBOOT 0x000d6880 - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000d6880_op(R2TailObjM *self)
{
    s32 value;
    u32 value_b;
    if (((s32)self->u32_14 == 0) || (value = r2_ext_000fa518((s32)self->u32_14), value == 0)) {
        value = 0;
    } else {
        value_b = r2_ext_000fa518(self->u32_14);
        value = r2_ext_000f6e2c(value_b, 0);
        value = value + 1;
    }
    return value;
}
