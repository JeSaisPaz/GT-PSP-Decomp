/* GT PSP EBOOT 0x000fcf7c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000fcf7c_store_int_0x4(R2LeafOpObjN *self, s32 value)
{
    if (self->s32_4 != 0) {
        self->s32_4 = value + self->s32_4;
    }
    return;
}
