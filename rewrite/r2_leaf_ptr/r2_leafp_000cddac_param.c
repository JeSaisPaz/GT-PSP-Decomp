/* GT PSP EBOOT 0x000cddac - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
R2LeafPObjE * r2_leafp_000cddac_param(R2LeafPObjE *self, R2LeafPObjE *other)
{
    u32 value;
    u32 value_b;
    value_b = other->u32_8;
    value = other->u32_4;
    self->u32_0 = other->u32_0;
    self->u32_4 = value;
    self->u32_8 = value_b;
    return (self);
}
