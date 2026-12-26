/* GT PSP EBOOT 0x00127410 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00127410_op(R2LeafPObjO *self, u32 value)
{
    u32 value_b;
    value_b = self->u32_0;
    self->u32_0 = value;
    self->u32_4 = ~value_b & value;
    return;
}
