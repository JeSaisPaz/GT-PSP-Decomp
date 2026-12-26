/* GT PSP EBOOT 0x000f4a84 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000f4a84_store_undefined1_0x24(R2LeafOpObjX *self, u32 offset, u32 value_word)
{
    u8 value = (u8) value_word;
    self->arr_u8_24[offset] = value;
    return;
}
