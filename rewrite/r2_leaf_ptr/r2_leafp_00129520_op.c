/* GT PSP EBOOT 0x00129520 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00129520_op(u32 value, R2LeafPObjJ *self, R2LeafPObjU *other)
{
    (void)value;
    self->u16_ba = (s16)((u64)((s64)(s32)((u32)self->u16_ba * (u32)other->u8_3) * 0x51eb851f) >> 0x25);
    self->s16_174 = (s16)((s32)((s32)self->s16_174 * (u32)other->u8_4) / 100);
    self->s16_176 = (s16)((s32)((s32)self->s16_176 * (u32)other->u8_5) / 100);
    self->s16_164 = (s16)((s32)((s32)self->s16_164 * (u32)other->u8_6) / 100);
    self->s16_166 = (s16)((s32)((s32)self->s16_166 * (u32)other->u8_7) / 100);
    return;
}
