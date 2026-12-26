/* GT PSP EBOOT 0x000cc9e8 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000cc9e8_get_int_0x78(R2LeafOpObjJ *self)
{
    u32 value;
    value = 1;
    if (((s32)self->u32_78 != (s32)self->u32_7c) || ((s32)self->u32_78 == 0x481907ff)) {
        value = 0;
    }
    return value;
}
