/* GT PSP EBOOT 0x001241b8 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
R2LeafPObjO * r2_leafp_001241b8_param(R2LeafPObjO *self, R2LeafPObjO *other)
{
    self->u32_0 = other->u32_20f4;
    self->u32_4 = other->u32_20f8;
    self->u32_8 = other->u32_20fc;
    self->u32_c = other->u32_2100;
    return (self);
}
