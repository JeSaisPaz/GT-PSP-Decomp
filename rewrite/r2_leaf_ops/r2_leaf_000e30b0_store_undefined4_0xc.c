/* GT PSP EBOOT 0x000e30b0 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e30b0_store_undefined4_0xc(R2LeafOpObjD *self, u32 value, u32 value_b, u32 value_c)
{
    self->u32_c = value_c;
    self->u32_4 = value;
    self->u32_8 = value_b;
    return;
}
