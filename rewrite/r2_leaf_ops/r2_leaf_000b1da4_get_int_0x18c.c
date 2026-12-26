/* GT PSP EBOOT 0x000b1da4 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000b1da4_get_int_0x18c(R2LeafOpObjA *self)
{
    u32 value;
    value = 1;
    if ((self->s32_18c != 2) && (value = 0xffffffff, self->s32_18c != 3)) {
        value = 0;
    }
    return value;
}
