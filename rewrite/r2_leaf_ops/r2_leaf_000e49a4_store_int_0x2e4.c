/* GT PSP EBOOT 0x000e49a4 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e49a4_store_int_0x2e4(R2LeafOpObjO *self)
{
    if ((GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0) && ((s32)self->u32_1c == 1)) {
        self->s32_2b8 = (s32)GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->s8_3c;
    }
    return;
}
