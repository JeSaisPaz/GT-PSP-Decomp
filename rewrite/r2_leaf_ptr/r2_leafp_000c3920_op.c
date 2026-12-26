/* GT PSP EBOOT 0x000c3920 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000c3920_op(R2LeafPObjB *self, R2LeafPObjB *other)
{
    u32 value;
    u32 value_b;
    u32 value_c;
    value = self->u32_0;
    value_c = self->u32_4;
    value_b = self->u32_8;
    other->u32_c = 0x3f800000;
    other->u32_0 = value;
    other->u32_4 = value_c;
    other->u32_8 = value_b;
    return;
}
