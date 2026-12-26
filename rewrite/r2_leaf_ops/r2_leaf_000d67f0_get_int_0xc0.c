/* GT PSP EBOOT 0x000d67f0 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000d67f0_get_int_0xc0(R2LeafOpObjN *self, s32 value)
{
    return (self->s32_c0 + (value * 0x2f8)) + 0x200;
}
