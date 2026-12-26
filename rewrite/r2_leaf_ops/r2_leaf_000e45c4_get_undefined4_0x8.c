/* GT PSP EBOOT 0x000e45c4 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000e45c4_get_undefined4_0x8(R2LeafOpObjO *self)
{
    u32 value;
    value = self->u32_8;
    if ((GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0) && ((s32)self->u32_1c == 1)) {
        value = GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u32_38;
    }
    return value;
}
