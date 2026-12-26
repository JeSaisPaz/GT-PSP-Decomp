/* GT PSP EBOOT 0x000b0080 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000b0080_op(R2TailObjD *self, u32 value_word)
{
    u8 value = (u8) value_word;
    u32 value_b[4];
    if ((value != '\0') || ((s8)self->u8_13 != '\0')) {
        value_b[0] = 0xffffffff;
        r2_ext_003ad6ec((s32)self->u32_0, (s32)self->u32_0 + (s32)self->u32_4, value_b);
        r2_ext_00332018(gt_ptr_from_u32((s32)self->u32_8), 0, ((self->s32_c + 0x1fU) >> 5) << 2);
        self->u8_13 = 0;
        self->u16_10 = 0;
        self->u8_12 = 0;
    }
    return;
}
