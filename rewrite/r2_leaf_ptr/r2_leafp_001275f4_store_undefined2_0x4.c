/* GT PSP EBOOT 0x001275f4 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_001275f4_store_undefined2_0x4(R2LeafPObjQ *self, R2LeafPObjQ *other)
{
    u32 value;
    other->u8_0 = self->u8_0;
    other->u8_1 = self->u8_1;
    other->u8_2 = self->u8_2;
    other->u8_3 = self->u8_3;
    other->u16_4 = self->u16_4;
    other->u8_6 = self->u8_6;
    other->u8_7 = self->u8_7;
    other->u16_8 = self->u16_8;
    other->u16_a = self->u16_a;
    other->u16_c = self->u16_c;
    other->u16_e = self->u16_e;
    other->u16_10 = self->u16_10;
    other->u8_12 = self->u8_12;
    other->u8_13 = self->u8_13;
    other->u8_14 = self->u8_14;
    other->u8_15 = self->u8_15;
    value = self->u32_1a;
    other->u32_16 = self->u32_16;
    other->u32_1a = value;
    other->u8_1e = self->u8_1e;
    other->u8_1f = self->u8_1f;
    return;
}
