/* GT PSP EBOOT 0x000e3f6c - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000e3f6c_get_int_0x4(R2LeafOpObjO *self)
{
    u32 value;
    value = 0;
    if ((self->s32_4 != 3) || ((s32)self->u32_2c4 != 3)) {
        value = 1;
    }
    return value;
}
