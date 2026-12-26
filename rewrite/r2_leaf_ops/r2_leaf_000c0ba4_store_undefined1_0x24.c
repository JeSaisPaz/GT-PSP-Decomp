/* GT PSP EBOOT 0x000c0ba4 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000c0ba4_store_undefined1_0x24(R2LeafOpObjF *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(R2LeafOpObjF, self->ptr_24)->u8_a4 = value;
    return;
}
