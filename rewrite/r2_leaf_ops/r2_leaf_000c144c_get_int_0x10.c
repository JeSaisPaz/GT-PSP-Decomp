/* GT PSP EBOOT 0x000c144c - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000c144c_get_int_0x10(R2LeafOpObjD *self, s32 value)
{
    u32 value_b;
    value_b = 0;
    if (((GT_LOAD_P(u32, self->ptr_10) != 0) && (-1 < value)) && (value < (s32)self->u32_c)) {
        value_b = GT_LOAD_P(u32, self->ptr_10)[value];
    }
    return value_b;
}
