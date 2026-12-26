/* GT PSP EBOOT 0x000cc8b8 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000cc8b8_store_undefined1_0x25(R2LeafOpObjJ *self, u32 value_word)
{
    u8 value = (u8) value_word;
    self->u8_25 = 1;
    if (value == '\x01') {
        self->u8_27 = 1;
        self->u32_74 = self->u32_78;
    }
    return;
}
