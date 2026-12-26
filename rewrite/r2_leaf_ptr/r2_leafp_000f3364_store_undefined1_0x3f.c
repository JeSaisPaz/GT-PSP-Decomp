/* GT PSP EBOOT 0x000f3364 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000f3364_store_undefined1_0x3f(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third, R2LeafPObjB *fourth)
{
    u32 value;
    u32 value_b;
    u32 value_c;
    u32 value_d;
    self->u32_0 = other->u32_0;
    self->u32_4 = other->u32_4;
    self->u32_8 = other->u32_8;
    self->u32_c = other->u32_c;
    value_b = fourth->u32_4;
    value = fourth->u32_c;
    value_c = fourth->u32_8;
    value_d = fourth->u32_0;
    self->u32_2c = fourth->u32_10;
    self->u32_24 = value_c;
    self->u32_20 = value_b;
    self->u32_28 = value;
    self->u32_1c = value_d;
    self->u32_10 = third->u32_0;
    self->u32_14 = third->u32_4;
    self->u32_18 = third->u32_8;
    self->u32_30 = 0;
    self->u32_100 = (self->u32_100 & 0xfffffdff) | 0x100;
    self->u8_fc = 0;
    self->u8_fd = 0;
    return;
}
