/* GT PSP EBOOT 0x000e3ebc - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e3ebc_store_undefined4_0x2b8(R2LeafOpObjA *self, u32 value)
{
    self->u32_2b8 = value;
    if ((GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0) && ((s32)self->u32_1c == 0)) {
        GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->s8_3c = (s8)value;
    }
    return;
}
