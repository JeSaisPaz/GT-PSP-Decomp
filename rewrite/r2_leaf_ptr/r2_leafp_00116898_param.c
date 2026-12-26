/* GT PSP EBOOT 0x00116898 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
R2LeafPObjL * r2_leafp_00116898_param(R2LeafPObjL *self, R2LeafPObjL *other)
{
    self->u32_0 = other->u32_d4;
    self->u32_4 = other->u32_d8;
    self->u32_8 = other->u32_dc;
    self->u32_c = other->u32_e0;
    return (self);
}
