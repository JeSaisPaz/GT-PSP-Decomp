/* GT PSP EBOOT 0x000fcde8 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000fcde8_get_int_0x44(R2LeafOpObjN *self, s32 value)
{
    u32 value_b;
    value_b = 0;
    if (value < self->s32_44) {
        value_b = GT_LOAD_P(R2LeafOpObjZ, self->ptr_48)[value].u32_0;
    }
    return value_b;
}
