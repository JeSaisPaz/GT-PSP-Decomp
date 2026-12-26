/* GT PSP EBOOT 0x00105a28 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_00105a28_get_int_0x10(R2LeafOpObjF *self)
{
    s32 value;
    value = (s32)self->u32_10 + 2;
    if ((s32)self->u32_10 == 0) {
        value = 0;
    }
    return value;
}
