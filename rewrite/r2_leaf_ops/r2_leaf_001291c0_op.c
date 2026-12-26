/* GT PSP EBOOT 0x001291c0 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_001291c0_op(u32 value, R2LeafOpObjAE *self, R2LeafOpObjAI *other)
{
    (void)value;
    self->u8_c0 = (s8)self->u8_c0 + (s8)other->u8_9;
    self->u8_c1 = (s8)self->u8_c1 + (s8)other->u8_9;
    self->u8_c2 = (s8)self->u8_c2 + (s8)other->u8_9;
    self->u8_c3 = (s8)self->u8_c3 + (s8)other->u8_9;
    self->u8_c4 = (s8)self->u8_c4 + (s8)other->u8_9;
    self->u8_c5 = (s8)self->u8_c5 + (s8)other->u8_9;
    self->u8_c6 = (s8)self->u8_c6 + (s8)other->u8_9;
    self->u8_c7 = (s8)self->u8_c7 + (s8)other->u8_9;
    self->u8_c8 = (s8)self->u8_c8 + (s8)other->u8_9;
    self->u8_c9 = (s8)self->u8_c9 + (s8)other->u8_9;
    self->u8_ca = (s8)self->u8_ca + (s8)other->u8_9;
    self->u8_cb = (s8)self->u8_cb + (s8)other->u8_9;
    self->u8_cc = (s8)self->u8_cc + (s8)other->u8_9;
    self->u8_cd = (s8)self->u8_cd + (s8)other->u8_9;
    self->u8_ce = (s8)self->u8_ce + (s8)other->u8_9;
    self->u8_cf = (s8)self->u8_cf + (s8)other->u8_9;
    self->u8_bd = (s8)self->u8_bd + other->s8_a;
    self->u16_10a = (s16)((s32)((u32)self->u16_10a * (u32)other->u16_4) / 100);
    self->u16_10c = (s16)((s32)((u32)self->u16_10c * (u32)other->u16_6) / 100);
    return;
}
