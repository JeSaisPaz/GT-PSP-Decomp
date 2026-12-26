/* GT PSP EBOOT 0x000c744c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000c744c_store_undefined4_0xc(R2LeafOpObjA *self, u32 value)
{
    self->u32_c = value;
    return;
}
