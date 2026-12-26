/* GT PSP EBOOT 0x0011bf58 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_0011bf58_store_undefined4_0xac(R2LeafPObjM *self)
{
    self->u32_ac = 0;
    if ((self->u32_1fc < 0x1e) && (((1 << (self->u32_1fc & 0x1f)) & 0x3003c198U) != 0)) {
        self->u32_ac = 0x500;
    }
    return;
}
