/* GT PSP EBOOT 0x000ef254 - adapted tail operation */
#include "r2_tail_ops.h"
extern u8 gen_data_004862a0[];
void r2_tail_000ef254_op(u32 value, R2TailObjO *self, u32 value_b, s32 value_c)
{
    u32 value_d;
    u32 value_e;
    u32 value_f;
    value_f = self->u32_18;
    value_e = self->u32_1c;
    value_d = self->u32_2c;
    self->u32_2c = self->u32_20;
    self->u32_18 = self->u32_24;
    self->u32_1c = self->u32_28;
    self->u32_20 = value_d;
    self->u32_24 = value_f;
    self->u32_28 = value_e;
    r2_ext_000eef90(value, self, (value_c * 0x20) + gt_u32_from_ptr(gen_data_004862a0), value_b, value_b, 4);
    return;
}
