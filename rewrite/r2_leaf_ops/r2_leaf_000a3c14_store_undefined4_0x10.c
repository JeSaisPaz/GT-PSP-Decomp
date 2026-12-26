/* GT PSP EBOOT 0x000a3c14 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000a3c14_store_undefined4_0x10(R2LeafOpObjA *self, u32 value, u32 value_b)
{
    self->u32_10 = value_b;
    self->u32_8 = value;
    return;
}
