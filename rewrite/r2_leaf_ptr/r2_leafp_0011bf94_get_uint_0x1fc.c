/* GT PSP EBOOT 0x0011bf94 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u32 r2_leafp_0011bf94_get_uint_0x1fc(R2LeafPObjM *self)
{
    u32 value;
    value = 0;
    if ((0x11 < self->u32_1fc) || (((1 << (self->u32_1fc & 0x1f)) & 0x3c198U) == 0)) {
        value = 1;
    }
    return value;
}
