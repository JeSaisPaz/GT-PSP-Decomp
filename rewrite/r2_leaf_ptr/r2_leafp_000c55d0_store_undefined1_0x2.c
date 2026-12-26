/* GT PSP EBOOT 0x000c55d0 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000c55d0_store_undefined1_0x2(R2LeafPObjD *self, u32 value, u32 value_b)
{
    self->u8_8 = 1;
    self->u32_10 = value;
    self->u32_c = value_b;
    self->u32_0 = 0xffffffff;
    self->u32_30 = 0xffffffff;
    self->u32_34 = 0xffffffff;
    self->u32_28 = 0;
    return;
}
