/* GT PSP EBOOT 0x000c10c4 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000c10c4_get_int_0x4(R2LeafOpObjD *self, s32 value)
{
    return (s32)self->u32_4 + (value * 0x40);
}
