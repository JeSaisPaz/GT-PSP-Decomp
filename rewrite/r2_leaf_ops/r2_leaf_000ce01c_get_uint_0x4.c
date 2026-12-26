/* GT PSP EBOOT 0x000ce01c - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000ce01c_get_uint_0x4(R2LeafOpObjD *self)
{
    u32 value;
    value = self->u32_4 / 0x32;
    return ((value / 0x3c) * 1000) + (((value % 0x3c) * 1000) / 0x3c);
}
