/* GT PSP EBOOT 0x001276b0 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_001276b0_store_ushort_0x2(R2LeafPObjR *self, R2LeafPObjS *other)
{
    self->u8_0 = (u8)other->u16_0 & 1;
    self->u8_1 = other->u8_1;
    self->u16_2 = other->u16_2;
    self->u16_4 = other->u16_4;
    self->u8_6 = (u8)other->u16_6;
    self->u8_7 = other->u8_7;
    self->u8_8 = (u8)other->u16_8;
    self->u8_9 = other->u8_9;
    self->u8_a = (u8)other->u16_a;
    self->u8_b = other->u8_b;
    self->u8_c = (u8)((other->u16_0 & 0x3f) >> 1);
    return;
}
