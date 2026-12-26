/* GT PSP EBOOT 0x000e3edc - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e3edc_store_undefined1_0x2a1(R2LeafOpObjA *self, u32 value_word, u32 value_b_word)
{
    s8 value = (s8) value_word;
    s8 value_b = (s8) value_b_word;
    self->u8_2a1 = value;
    self->u8_2a0 = value_b;
    if ((GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0) && ((s32)self->u32_1c == 0)) {
        GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u8_3d = value_b;
        GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u8_3e = value;
    }
    return;
}
