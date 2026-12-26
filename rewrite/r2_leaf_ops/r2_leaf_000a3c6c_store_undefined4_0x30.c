/* GT PSP EBOOT 0x000a3c6c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000a3c6c_store_undefined4_0x30(R2LeafOpObjA *self, u32 value, u32 value_b)
{
    self->u32_30 = value_b;
    self->u32_2c = value;
    return;
}
