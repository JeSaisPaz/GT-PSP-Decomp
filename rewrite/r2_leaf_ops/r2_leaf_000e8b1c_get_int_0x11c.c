/* GT PSP EBOOT 0x000e8b1c - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000e8b1c_get_int_0x11c(R2LeafOpObjR *self, s32 value)
{
    s32 value_b;
    value_b = 1;
    if (GT_LOAD_P(s16, self->ptr_11c) != 0) {
        value_b = GT_LOAD_P(s16, self->ptr_11c)[value] != -1;
    }
    return value_b;
}
