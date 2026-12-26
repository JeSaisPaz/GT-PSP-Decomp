/* GT PSP EBOOT 0x000cc924 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000cc924_store_undefined4_0x40(R2LeafOpObjJ *self, u32 value)
{
    u32 value_b;
    value_b = self->u32_40;
    self->u32_40 = value;
    self->u32_44 = value_b;
    return;
}
