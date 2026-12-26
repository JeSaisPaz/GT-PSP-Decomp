/* GT PSP EBOOT 0x0012d8c4 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_0012d8c4_get_byte_0x4(R2LeafOpObjA *self)
{
    return (u32)GT_LOAD_P(R2LeafOpObjA, self->ptr_4)->u8_89 * 10;
}
