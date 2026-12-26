/* GT PSP EBOOT 0x000ccab4 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ccab4_store_int_0x4c(R2LeafOpObjJ *self)
{
    s32 value;
    u32 value_b;
    value_b = 1;
    value = self->s32_4c + -1;
    if ((self->s32_4c < 1) || (self->s32_4c = value, value != 0)) {
        value_b = 0;
    }
    return value_b;
}
