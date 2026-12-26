/* GT PSP EBOOT 0x000cefc8 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
R2LeafPObjG * r2_leafp_000cefc8_store_undefined1_0x8(R2LeafPObjG *self, R2LeafPObjG *other)
{
    u32 value;
    u32 value_b;
    self->u32_0 = other->u32_0;
    self->u32_4 = other->u32_4;
    self->u32_8 = other->u32_8;
    self->u32_c = other->u32_c;
    self->u32_10 = other->u32_10;
    self->u32_14 = other->u32_14;
    value_b = other->u32_18;
    value = other->u32_1c;
    self->u8_20 = other->u8_20;
    self->u32_18 = value_b;
    self->u32_1c = value;
    return (self);
}
