/* GT PSP EBOOT 0x001169b4 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
R2LeafPObjL * r2_leafp_001169b4_param(R2LeafPObjL *self, R2LeafPObjL *other)
{
    self->u32_0 = other->u32_c4;
    self->u32_4 = other->u32_c8;
    self->u32_8 = other->u32_cc;
    self->u32_c = other->u32_d0;
    return (self);
}
