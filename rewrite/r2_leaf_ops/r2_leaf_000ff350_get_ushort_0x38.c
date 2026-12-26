/* GT PSP EBOOT 0x000ff350 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ff350_get_ushort_0x38(R2LeafOpObjAA *self, s32 value)
{
    u32 value_b;
    value_b = 0;
    if (value < (s32)(u32)self->u16_38) {
        value_b = GT_LOAD_P(R2LeafOpObjZ, self->ptr_58)[value].u32_0;
    }
    return value_b;
}
