/* GT PSP EBOOT 0x000e462c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e462c_store_int_0x2e4(R2LeafOpObjO *self, u32 value_word)
{
    u8 value = (u8) value_word;
    if ((GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0) && ((s32)self->u32_1c == 0)) {
        GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u8_36 = value;
    }
    return;
}
