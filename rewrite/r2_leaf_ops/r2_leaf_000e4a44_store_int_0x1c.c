/* GT PSP EBOOT 0x000e4a44 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e4a44_store_int_0x1c(R2LeafOpObjO *self, s32 value)
{
    if ((((s32)self->u32_1c == 0) && (GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0)) && (self->s32_4 == 1)) {
        GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u32_38 = value;
    }
    self->u32_8 = value;
    if ((value - 4U) < 2) {
        self->u8_2a2 = 1;
    }
    return;
}
