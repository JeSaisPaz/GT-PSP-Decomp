/* GT PSP EBOOT 0x000ad9e8 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000ad9e8_get_int_0x4(R2LeafOpObjD *self)
{
    return (s32)self->u32_4 + 0x10;
}
