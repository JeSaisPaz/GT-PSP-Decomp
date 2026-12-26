/* GT PSP EBOOT 0x000affc4 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000affc4_op(R2TailObjD *self, s32 value)
{
    s32 value_b;
    self->u32_0 = 0;
    self->u32_4 = 0;
    self->s32_c = 0;
    self->u32_8 = 0;
    self->u16_10 = 0;
    self->u8_12 = 0;
    self->u8_13 = 0;
    if ((s32)self->u32_0 != 0) {
        r2_ext_00360654((s32)self->u32_0);
    }
    self->u32_4 = 0;
    self->u32_0 = 0;
    if (value != 0) {
        self->u32_4 = value;
        value_b = r2_ext_0036061c(value);
        self->u32_0 = value_b;
    }
    if ((s32)self->u32_8 != 0) {
        r2_ext_00360654((s32)self->u32_8);
    }
    self->s32_c = 0;
    self->u32_8 = 0;
    if (value != 0) {
        self->s32_c = value;
        value_b = r2_ext_0036061c(((value + 0x1fU) >> 5) << 2);
        self->u32_8 = value_b;
    }
    return;
}
