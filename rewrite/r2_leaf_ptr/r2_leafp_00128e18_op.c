/* GT PSP EBOOT 0x00128e18 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00128e18_op(u32 value, R2LeafPObjV *self, R2LeafPObjJ *other)
{
    (void)value;
    self->s16_20 = (s16)((s32)((s32)self->s16_20 * (u32)other->u16_0) / 1000);
    self->u8_24 = (s8)((u64)((s64)(s32)((u32)self->u8_24 * (u32)other->u8_5) * 0x51eb851f) >> 0x25);
    return;
}
