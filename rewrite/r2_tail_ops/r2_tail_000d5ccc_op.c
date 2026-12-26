/* GT PSP EBOOT 0x000d5ccc - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d5ccc_op(R2TailObjM *self)
{
    s32 value;
    s32 value_b;
    value_b = 0;
    if (self->s32_630 != 0) {
        value_b = r2_ext_000e37b4(self->s32_630);
    }
    if ((((self->s8_5b6 == '\0') && (self->s8_5b7 == '\0')) && (value = r2_ext_000d5cc4(self), value == 0)) && (value_b == 0)) {
        return 0;
    }
    return 1;
}
