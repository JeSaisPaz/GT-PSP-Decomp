/* GT PSP EBOOT 0x000edb60 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000edb60_store_int_0x9c8(R2LeafOpObjU *self, s32 value)
{
    s32 value_b;
    value_b = self->s32_9c8;
    self->s32_9c8 = value;
    (*(u8 *) (void *) &self->s32_9cc) = value_b != value;
    return;
}
