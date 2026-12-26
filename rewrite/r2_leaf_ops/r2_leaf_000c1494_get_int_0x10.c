/* GT PSP EBOOT 0x000c1494 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000c1494_get_int_0x10(R2LeafOpObjD *self, s32 value)
{
    return (s32)GT_LOAD_P(u32, self->ptr_10)[value] + 0x40;
}
