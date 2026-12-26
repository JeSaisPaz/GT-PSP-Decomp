/* GT PSP EBOOT 0x0012d6d0 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_0012d6d0_get_undefined2_0x4(R2LeafOpObjA *self)
{
    return (u16) (GT_LOAD_P(R2LeafOpObjA, self->ptr_4)->u16_58);
}
