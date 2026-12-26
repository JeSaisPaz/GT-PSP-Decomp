/* GT PSP EBOOT 0x00122ab8 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00122ab8_get_undefined4_0x1e4(R2LeafPObjN *self, R2LeafPObjN *other)
{
    other->u32_0 = self->u32_1e4;
    other->u32_4 = self->u32_1e8;
    other->u32_8 = self->u32_1ec;
    other->u32_c = self->u32_1f0;
    return;
}
