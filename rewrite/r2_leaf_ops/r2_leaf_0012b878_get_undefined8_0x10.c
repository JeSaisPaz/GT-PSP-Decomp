/* GT PSP EBOOT 0x0012b878 - leaf operation */
#include "r2_leaf_ops.h"
u64 r2_leaf_0012b878_get_undefined8_0x10(R2LeafOpObjAK *self, s32 value)
{
    return GT_LOAD_P(R2LeafOpObjAL, self->ptr_10)[value].u64_8;
}
