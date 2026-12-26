/* GT PSP EBOOT 0x0012932c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_0012932c_store_undefined1_0x12b(R2LeafOpObjAE *self, R2LeafOpObjAE *other, R2LeafOpObjAI *third)
{
    other->u16_10a = (s16)((s32)((u32)other->u16_10a * (u32)third->u16_4) / 100);
    other->u16_10c = (s16)((s32)((u32)other->u16_10c * (u32)third->u16_6) / 100);
    other->u8_113 = third->u8_9;
    other->u8_bd = (s8)other->u8_bd + third->s8_10;
    other->u8_be = (s8)other->u8_be + third->s8_11;
    other->u8_118 = self->u8_12b;
    other->u8_116 = self->u8_12c;
    other->u8_11a = self->u8_12d;
    other->u8_119 = self->u8_12e;
    other->u8_117 = self->u8_12f;
    other->u8_11b = self->u8_130;
    return;
}
