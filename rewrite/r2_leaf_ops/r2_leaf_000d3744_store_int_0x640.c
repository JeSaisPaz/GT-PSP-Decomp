/* GT PSP EBOOT 0x000d3744 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000d3744_store_int_0x640(R2LeafOpObjL *self, u32 value_word)
{
    u8 value = (u8) value_word;
    u32 value_b;
    value_b = 0;
    if ((self->s32_640 == 0) || (value == '\0')) {
        value_b = 1;
        self->s8_5b6 = value;
    }
    return value_b;
}
