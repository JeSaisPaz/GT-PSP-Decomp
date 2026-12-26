/* GT PSP EBOOT 0x000c734c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000c734c_store_undefined4_0x30(R2LeafOpObjA *self, u32 value)
{
    self->u32_30 = 0xffffffff;
    self->u32_63c = value;
    self->u32_2c = 0xffffffff;
    return;
}
