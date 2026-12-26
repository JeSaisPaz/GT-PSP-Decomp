/* GT PSP EBOOT 0x0012d724 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_0012d724_get_undefined1_0x4(R2LeafOpObjA *self)
{
    return (u8) (GT_LOAD_P(R2LeafOpObjA, self->ptr_4)->u8_95);
}
