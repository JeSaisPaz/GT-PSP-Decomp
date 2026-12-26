/* GT PSP EBOOT 0x00106f20 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00106f20_op(u32 value, R2LeafPObjB *self)
{
    (void)value;
    self->u32_8 = 0x3f800000;
    self->u32_0 = 0x3f800000;
    self->u32_4 = 0x3f800000;
    return;
}
