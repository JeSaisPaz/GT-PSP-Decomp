/* GT PSP EBOOT 0x000ab0b0 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000ab0b0_op(u32 value, R2B08ObjA *self)
{
    (void)value;
    self->u32_10 = 0x3f800000;
    self->u32_30 = 0xffffffff;
    self->u32_34 = 0xffffffff;
    self->u8_2c = 0;
    self->u32_c = 0;
    self->u32_18 = 0;
    self->u32_1c = 0x3f800000;
    self->u32_20 = 0;
    self->u32_24 = 0;
    self->u32_14 = 0;
    self->u8_2d = 0;
    self->u8_2f = 0;
    return 1;
}
