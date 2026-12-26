/* GT PSP EBOOT 0x00128e74 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00128e74_store_undefined1_0x129(R2LeafPObjJ *self, R2LeafPObjJ *other, R2LeafPObjV *third)
{
    other->s16_20 = (s16)((s32)((s32)other->s16_20 * (u32)third->u16_0) / 1000);
    other->u8_24 = (s8)((u64)((s64)(s32)((u32)other->u8_24 * (u32)third->u8_17) * 0x51eb851f) >> 0x25);
    other->s8_42 = (s8)third->u16_c;
    other->u16_1c = third->u16_2;
    other->u16_1e = third->u16_4;
    other->u8_43 = self->u8_129;
    other->u8_44 = self->u8_12a;
    other->u8_96 = third->u8_13;
    other->s8_97 = (s8)third->u16_14;
    other->u8_98 = third->u8_15;
    other->s8_99 = (s8)third->u16_16;
    other->s8_4c = (s8)third->u16_18;
    other->u8_4d = third->u8_19;
    other->s8_4e = (s8)third->u16_1a;
    other->u8_4f = third->u8_1b;
    other->s8_50 = (s8)third->u16_1c;
    return;
}
