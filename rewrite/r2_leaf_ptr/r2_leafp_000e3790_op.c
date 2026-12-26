/* GT PSP EBOOT 0x000e3790 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000e3790_op(R2LeafPObjB *self, u32 value, u32 value_b, u32 value_c, u32 value_d)
{
    self->u32_c = value_d;
    self->u32_0 = value;
    self->u32_4 = value_b;
    self->u32_8 = value_c;
    return;
}
