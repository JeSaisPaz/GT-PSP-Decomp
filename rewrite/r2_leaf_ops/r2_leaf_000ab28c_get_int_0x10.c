/* GT PSP EBOOT 0x000ab28c - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000ab28c_get_int_0x10(R2LeafOpObjA *self, s32 value)
{
    return (s32)self->u32_10 + (value * 0x440);
}
