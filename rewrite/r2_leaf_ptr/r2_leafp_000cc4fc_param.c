/* GT PSP EBOOT 0x000cc4fc - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
R2LeafPObjB * r2_leafp_000cc4fc_param(R2LeafPObjB *self, R2LeafPObjB *other)
{
    u32 value;
    value = other->u32_0;
    self->u32_4 = other->u32_4;
    self->u32_0 = value;
    return (self);
}
