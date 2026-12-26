/* GT PSP EBOOT 0x000d7348 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d7348_op(R2B03ObjI *self, s32 value, u32 value_b_word)
{
    u8 value_b = (u8) value_b_word;
    s32 value_c;
    if (-1 < value) {
        value_c = r2_ext_000d5f80(self);
        if (value < value_c) {
            r2_ext_000e3f48(self->s32_c0 + (value * 0x2f8), value_b);
            return;
        }
    }
    return;
}
