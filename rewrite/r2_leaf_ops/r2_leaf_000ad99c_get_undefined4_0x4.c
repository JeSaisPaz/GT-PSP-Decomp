/* GT PSP EBOOT 0x000ad99c - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ad99c_get_undefined4_0x4(R2LeafOpObjC *self)
{
    return GT_LOAD_P(R2LeafOpObjC, self->ptr_4)->u32_324;
}
