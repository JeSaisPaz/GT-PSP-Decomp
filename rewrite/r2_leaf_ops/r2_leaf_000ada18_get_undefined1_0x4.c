/* GT PSP EBOOT 0x000ada18 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ada18_get_undefined1_0x4(R2LeafOpObjC *self)
{
    return (u8) (GT_LOAD_P(R2LeafOpObjC, self->ptr_4)->u8_32a);
}
