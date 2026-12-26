/* GT PSP EBOOT 0x000e445c - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000e445c_get_undefined4_0x2e0(R2LeafOpObjO *self)
{
    u32 value;
    value = self->u32_2e0;
    if (GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0) {
        value = GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u32_30;
    }
    return value;
}
