/* GT PSP EBOOT 0x000f48fc - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000f48fc_store_char_0xa(R2LeafOpObjW *self, u32 value_word)
{
    u8 value = (u8) value_word;
    if ((s8)self->u8_a == '\0') {
        self->u8_8 = value;
    }
    return;
}
