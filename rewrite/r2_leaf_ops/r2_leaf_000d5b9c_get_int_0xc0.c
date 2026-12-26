/* GT PSP EBOOT 0x000d5b9c - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000d5b9c_get_int_0xc0(R2LeafOpObjI *self, s32 value)
{
    return (s32)self->u32_c0 + (value * 0x2f8);
}
