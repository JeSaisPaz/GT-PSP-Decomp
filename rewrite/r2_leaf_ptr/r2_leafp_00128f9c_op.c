/* GT PSP EBOOT 0x00128f9c - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00128f9c_op(u32 value, R2LeafPObjJ *self, R2LeafPObjW *other)
{
    (void)value;
    self->s8_c0 = self->s8_c0 + other->s8_7;
    self->s8_c1 = self->s8_c1 + other->s8_7;
    self->s8_c2 = self->s8_c2 + other->s8_7;
    self->s8_c3 = self->s8_c3 + other->s8_7;
    self->s8_c4 = self->s8_c4 + other->s8_7;
    self->s8_c5 = self->s8_c5 + other->s8_7;
    self->s8_c6 = self->s8_c6 + other->s8_7;
    self->s8_c7 = self->s8_c7 + other->s8_7;
    self->s8_c8 = self->s8_c8 + other->s8_7;
    self->s8_c9 = self->s8_c9 + other->s8_7;
    self->s8_ca = self->s8_ca + other->s8_7;
    self->s8_cb = self->s8_cb + other->s8_7;
    self->s8_cc = self->s8_cc + other->s8_7;
    self->s8_cd = self->s8_cd + other->s8_7;
    self->s8_ce = self->s8_ce + other->s8_7;
    self->s8_cf = self->s8_cf + other->s8_7;
    self->s8_bd = self->s8_bd + (s8)other->u16_8;
    self->u16_10a = (s16)((s32)((u32)self->u16_10a * (u32)other->u16_0) / 100);
    self->u16_10c = (s16)((s32)((u32)self->u16_10c * (u32)other->u16_2) / 100);
    return;
}
