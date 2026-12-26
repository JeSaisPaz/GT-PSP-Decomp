/* GT PSP EBOOT 0x000e4a24 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e4a24_store_undefined4_0x2e0(R2LeafOpObjO *self, u32 value)
{
    self->u32_2e0 = value;
    if ((GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0) && ((s32)self->u32_1c == 0)) {
        GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u32_30 = value;
    }
    return;
}
