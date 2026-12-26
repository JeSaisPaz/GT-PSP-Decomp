/* GT PSP EBOOT 0x000ad6d4 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ad6d4_get_undefined4_0x4(R2LeafOpObjC *self)
{
    return GT_LOAD_P(R2LeafOpObjC, self->ptr_4)->u32_2e0;
}
