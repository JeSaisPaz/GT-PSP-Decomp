/* GT PSP EBOOT 0x000f7560 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000f7560_store_int_0x8(R2LeafOpObjO *self, s32 value)
{
    if ((s32)self->u32_8 != 0) {
        self->u32_8 = value + (s32)self->u32_8;
    }
    return;
}
