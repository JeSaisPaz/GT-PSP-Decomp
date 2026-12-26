/* GT PSP EBOOT 0x000d8f58 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d8f58_op(u32 value, R2TailObjM *self)
{
    s32 value_b;
    u32 value_c;
    u8 flag[4];
    u8 flag_b[4];
    u32 value_d[2];
    u8 flag_c[64];
    value_b = r2_ext_000d8858(self, value);
    if (value_b != 0) {
        value_c = self->u32_618;
        r2_ext_000e0dfc(self->u32_640, flag, value_d, flag_b, flag_c);
        r2_ext_000ce594(value_c, value_d[0], flag_c);
    }
    self->u8_28 = 1;
    return;
}
