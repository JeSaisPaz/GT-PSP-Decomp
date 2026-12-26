/* GT PSP EBOOT 0x000eb924 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000eb924_get_int_0xc4(R2LeafOpObjT *self)
{
    return (self->s32_c4 - 2U) < 2;
}
