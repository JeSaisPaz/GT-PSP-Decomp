/* GT PSP EBOOT 0x000e8a38 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000e8a38_get_int_0x11c(R2LeafOpObjQ *self)
{
    s32 value;
    value = 1;
    if (GT_LOAD_P(R2LeafOpObjQ, self->ptr_11c) != 0) {
        value = GT_LOAD_P(R2LeafOpObjQ, self->ptr_11c)->s8_1a != '\0';
    }
    return value;
}
