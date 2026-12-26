/* GT PSP EBOOT 0x000f7578 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000f7578_store_int_0x4(R2LeafOpObjO *self, s32 value)
{
    if (self->s32_4 != 0) {
        self->s32_4 = value + self->s32_4;
    }
    return;
}
