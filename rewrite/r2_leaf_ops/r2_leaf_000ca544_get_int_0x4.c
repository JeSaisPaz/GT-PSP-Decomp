/* GT PSP EBOOT 0x000ca544 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ca544_get_int_0x4(R2LeafOpObjA *self)
{
    u32 value;
    value = 0;
    if (GT_LOAD_P(R2LeafOpObjA, self->ptr_4) != 0) {
        value = GT_LOAD_P(R2LeafOpObjA, self->ptr_4)->u32_38;
    }
    return value;
}
