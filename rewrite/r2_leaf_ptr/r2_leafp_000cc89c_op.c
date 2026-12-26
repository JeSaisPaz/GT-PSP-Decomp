/* GT PSP EBOOT 0x000cc89c - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000cc89c_op(R2LeafPObjB *self)
{
    self->u32_1c = self->u32_18;
    self->u32_20 = self->u32_0;
    return;
}
