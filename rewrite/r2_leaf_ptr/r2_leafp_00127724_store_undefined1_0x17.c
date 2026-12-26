/* GT PSP EBOOT 0x00127724 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00127724_store_undefined1_0x17(R2LeafPObjT *self, u32 value, u32 value_b)
{
    self->u32_c = value_b;
    self->u32_10 = value;
    self->u8_17 = 0;
    self->u8_4 = 0;
    self->u32_8 = value;
    self->u32_0 = 0;
    self->u8_14 = 0;
    self->u8_15 = 0;
    self->u8_16 = 0;
    return;
}
