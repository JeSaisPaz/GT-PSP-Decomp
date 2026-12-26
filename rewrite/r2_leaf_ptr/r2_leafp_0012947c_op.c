/* GT PSP EBOOT 0x0012947c - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_0012947c_op(u32 value, R2LeafPObjJ *self, R2LeafPObjU *other)
{
    (void)value;
    self->u16_ba = (s16)((u64)((s64)(s32)((u32)self->u16_ba * (u32)other->u8_4) * 0x51eb851f) >> 0x25);
    self->u16_b8 = (s16)((u64)((s64)(s32)((u32)self->u16_b8 * (u32)other->u8_3) * 0x51eb851f) >> 0x25);
    self->s16_174 = (s16)((s32)((s32)self->s16_174 * (u32)other->u8_5) / 100);
    self->s16_176 = (s16)((s32)((s32)self->s16_176 * (u32)other->u8_6) / 100);
    self->u8_161 = other->u8_7;
    return;
}
