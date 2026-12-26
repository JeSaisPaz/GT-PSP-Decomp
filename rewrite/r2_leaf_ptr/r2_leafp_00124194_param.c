/* GT PSP EBOOT 0x00124194 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
R2LeafPObjO * r2_leafp_00124194_param(R2LeafPObjO *self, R2LeafPObjO *other)
{
    u32 value;
    u32 value_b;
    value_b = other->u32_20ec;
    value = other->u32_20e4;
    self->u32_4 = other->u32_20e8;
    self->u32_0 = value;
    self->u32_8 = value_b;
    return (self);
}
