/* GT PSP EBOOT 0x000e3ea0 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000e3ea0_get_int_0x24(R2LeafOpObjA *self)
{
    s32 value;
    value = 0;
    if ((s32)self->u32_24 != 0) {
        value = (s32)self->u32_24 + (s32)self->u32_28;
    }
    return value;
}
