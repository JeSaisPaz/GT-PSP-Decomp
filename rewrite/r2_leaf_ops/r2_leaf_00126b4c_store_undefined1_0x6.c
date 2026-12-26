/* GT PSP EBOOT 0x00126b4c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00126b4c_store_undefined1_0x6(R2LeafOpObjAE *self, u32 value_word)
{
    u8 value = (u8) value_word;
    self->u8_6 = value;
    self->u8_14 = self->u8_14 | 2;
    return;
}
