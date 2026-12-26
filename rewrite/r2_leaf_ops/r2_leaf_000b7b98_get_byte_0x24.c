/* GT PSP EBOOT 0x000b7b98 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000b7b98_get_byte_0x24(R2LeafOpObjF *self)
{
    return 0x3b < GT_LOAD_P(R2LeafOpObjF, self->ptr_24)->u8_6e;
}
