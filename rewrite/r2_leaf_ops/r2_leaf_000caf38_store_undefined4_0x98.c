/* GT PSP EBOOT 0x000caf38 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000caf38_store_undefined4_0x98(R2LeafOpObjA *self, u32 value)
{
    self->u32_98 = 1;
    self->u32_10 = value;
    return;
}
