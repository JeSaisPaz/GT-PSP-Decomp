/* GT PSP EBOOT 0x000cc8e0 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000cc8e0_store_undefined1_0x25(R2LeafOpObjJ *self, u32 value, u32 value_b_word)
{
    u8 value_b = (u8) value_b_word;
    self->u8_25 = 1;
    self->u32_74 = value;
    if (value_b == '\x01') {
        self->u8_27 = 1;
        self->u32_194 = value;
        if (value < self->u32_7c) {
            self->u32_7c = value;
        }
    }
    return;
}
