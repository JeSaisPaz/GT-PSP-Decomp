/* GT PSP EBOOT 0x000d6788 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000d6788_get_int_0xc0(R2LeafOpObjN *self, s32 value)
{
    return (self->s32_c0 + (value * 0x2f8)) + 0x30;
}
