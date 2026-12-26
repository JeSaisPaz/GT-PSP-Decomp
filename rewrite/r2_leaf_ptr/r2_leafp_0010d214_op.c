/* GT PSP EBOOT 0x0010d214 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_0010d214_op(R2LeafPObjB *self)
{
    self->u32_c = 0x3f800000;
    self->u32_0 = 7;
    self->u32_4 = 0;
    self->u32_8 = 0;
    self->u32_18 = 0;
    self->u32_10 = 0;
    self->u32_14 = 0;
    return;
}
