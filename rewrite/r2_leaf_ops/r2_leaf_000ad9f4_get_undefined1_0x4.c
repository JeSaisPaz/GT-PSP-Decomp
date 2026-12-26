/* GT PSP EBOOT 0x000ad9f4 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ad9f4_get_undefined1_0x4(R2LeafOpObjC *self)
{
    return (u8) (GT_LOAD_P(R2LeafOpObjC, self->ptr_4)->u8_328);
}
