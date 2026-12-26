/* GT PSP EBOOT 0x0012d748 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_0012d748_get_undefined1_0x4(R2LeafOpObjA *self)
{
    return (u8) ((u8)GT_LOAD_P(R2LeafOpObjA, self->ptr_4)->u32_98);
}
