/* GT PSP EBOOT 0x000e3f94 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e3f94_store_undefined4_0x2c(R2LeafOpObjF *self, u32 value, u32 value_b, u32 value_c)
{
    self->u32_2c = value_c;
    self->u32_1c = value;
    self->u32_2e4 = value_b;
    return;
}
