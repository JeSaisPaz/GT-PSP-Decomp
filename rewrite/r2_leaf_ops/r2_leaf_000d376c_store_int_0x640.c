/* GT PSP EBOOT 0x000d376c - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000d376c_store_int_0x640(R2LeafOpObjL *self, u32 value_word)
{
    u8 value = (u8) value_word;
    u32 value_b;
    value_b = 0;
    if ((self->s32_640 == 0) || (value == '\0')) {
        self->s8_5b7 = value;
        value_b = 1;
    }
    return value_b;
}
