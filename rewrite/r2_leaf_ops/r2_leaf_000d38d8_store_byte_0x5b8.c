/* GT PSP EBOOT 0x000d38d8 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000d38d8_store_byte_0x5b8(R2LeafOpObjL *self, u32 value_word)
{
    u8 value = (u8) value_word;
    self->u8_5b8 = value;
    self->u8_25 = value ^ 1;
    return;
}
