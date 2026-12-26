/* GT PSP EBOOT 0x00127778 - advance wrapped value */
#include "r2_leaf_ops.h"
s32 r2_leaf_00127778_store_char_0x4(R2LeafOpObjAF *self, s32 value)
{
    s32 value_b;
    s32 value_c;
    s32 value_d;
    s32 value_e;
    s32 value_f;
    value_b = 0;
    if ((s8)self->u8_4 != '\0') {
        value_c = self->s32_c;
        value_e = self->s32_8;
        value_f = self->s32_10;
        value_d = (s32)((u32)r2_allegrex_srem(value, value_c - value_e) + (u32)value_f);
        if ((value_e <= value_d) && (value_e = value_d, value_c <= value_d)) {
            value_e = value_c + -1;
        }
        self->s32_10 = value_e;
        value_b = value_e != value_f;
    }
    return value_b;
}
