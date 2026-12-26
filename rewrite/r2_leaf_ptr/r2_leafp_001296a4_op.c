/* GT PSP EBOOT 0x001296a4 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_001296a4_op(u32 value, R2LeafPObjJ *self, R2LeafPObjW *other)
{
    (void)value;
    self->u16_10a = (s16)((s32)((u32)self->u16_10a * (u32)other->u16_0) / 100);
    self->u16_10c = (s16)((s32)((u32)self->u16_10c * (u32)other->u16_2) / 100);
    return;
}
