/* GT PSP EBOOT 0x0012e4b4 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_0012e4b4_get_int_0x8(R2LeafOpObjA *self)
{
    u32 value;
    value = 0;
    if (((s32)self->u32_8 != -1) || ((s32)self->u32_c != -1)) {
        value = 1;
    }
    return value;
}
