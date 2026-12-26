/* GT PSP EBOOT 0x001059b8 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_001059b8_op(R2LeafPObjB *self, s32 value)
{
    if ((s32)self->u32_0 != value) {
        self->u32_4 = 0x7f7fffff;
        self->u32_0 = value;
        self->u32_10 = 0;
        self->u32_c = 0x7f7fffff;
        self->u32_8 = 0x7f7fffff;
    }
    return;
}
