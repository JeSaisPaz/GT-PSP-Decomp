/* GT PSP EBOOT 0x000eae98 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000eae98_get_int_0x4(R2LeafOpObjO *self, s32 value)
{
    return self->s32_4 + (value * 0x90);
}
