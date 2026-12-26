/* GT PSP EBOOT 0x000d29d0 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d29d0_op(R2TailObjM *self, u32 value, u32 value_b, u32 value_c)
{
    u32 value_d;
    s32 value_e;
    value_e = (s32)self->u32_640;
    if (value_e == 0) {
        r2_ext_000d9714(self, value, value_b);
        return;
    }
    value_d = r2_ext_000f4a14(self->u32_14c, value);
    r2_ext_000e0878(value_e, value, value_b, value_d, value_c);
    return;
}
