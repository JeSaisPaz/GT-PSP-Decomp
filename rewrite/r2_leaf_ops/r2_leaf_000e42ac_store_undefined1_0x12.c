/* GT PSP EBOOT 0x000e42ac - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e42ac_store_undefined1_0x12(R2LeafOpObjO *self)
{
    self->u8_12 = 0;
    self->u8_2b7 = 0;
    self->u32_8 = 9;
    if (((s32)self->u32_1c == 0) && (GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0)) {
        GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u8_3 = 0;
        GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u32_38 = 9;
    }
    return;
}
