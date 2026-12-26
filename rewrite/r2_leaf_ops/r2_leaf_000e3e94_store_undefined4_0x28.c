/* GT PSP EBOOT 0x000e3e94 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e3e94_store_undefined4_0x28(R2LeafOpObjA *self, u32 value, u32 value_b)
{
    self->u32_28 = value_b;
    self->u32_24 = value;
    return;
}
