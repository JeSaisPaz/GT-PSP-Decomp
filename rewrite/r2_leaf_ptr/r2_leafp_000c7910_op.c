/* GT PSP EBOOT 0x000c7910 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000c7910_op(u32 value, R2LeafPObjB *self, R2LeafPObjB *other)
{
    u32 value_b;
    u32 value_c;
    u32 value_d;
    (void)value;
    value_b = self->u32_0;
    value_d = self->u32_4;
    value_c = self->u32_8;
    other->u32_c = 0x3f800000;
    other->u32_0 = value_b;
    other->u32_4 = value_d;
    other->u32_8 = value_c;
    return;
}
