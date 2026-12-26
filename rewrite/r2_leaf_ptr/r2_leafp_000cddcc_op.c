/* GT PSP EBOOT 0x000cddcc - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u32 r2_leafp_000cddcc_op(R2LeafPObjE *self, u32 value, u32 value_b, s32 value_c)
{
    u32 value_d;
    value_d = 0;
    if ((s32)self->u32_8 < value_c) {
        self->u32_8 = value_c;
        self->u32_0 = value;
        self->u32_4 = value_b;
    } else {
        value_d = 1;
        if ((s32)self->u32_8 != value_c) {
            value_d = 0xffffffff;
        }
    }
    return value_d;
}
