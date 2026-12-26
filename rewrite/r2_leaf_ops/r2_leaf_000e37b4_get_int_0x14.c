/* GT PSP EBOOT 0x000e37b4 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000e37b4_get_int_0x14(R2LeafOpObjA *self)
{
    return 0 < self->s32_14;
}
