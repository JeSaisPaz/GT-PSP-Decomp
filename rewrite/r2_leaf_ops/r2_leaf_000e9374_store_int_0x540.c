/* GT PSP EBOOT 0x000e9374 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000e9374_store_int_0x540(R2LeafOpObjQ *self, u32 value_word)
{
    u8 value = (u8) value_word;
    s32 value_b;
    s32 value_c;
    s32 value_d;
    value_d = self->s32_540;
    value_c = (value_d + 1) % 0x20;
    if (value == '\0') {
        if (value_c == self->s32_53c) {
            return 0;
        }
        value_b = self->s32_544;
    } else {
        value_b = value_c - self->s32_53c;
        if (value_b < 0) {
            value_b = value_b + 0x20;
        }
        if (0x10 < value_b) {
            return 0;
        }
        if (value_c == self->s32_53c) {
            return 0;
        }
        value_b = self->s32_544;
    }
    self->s32_540 = value_c;
    return value_b + (value_d * 0x20);
}
