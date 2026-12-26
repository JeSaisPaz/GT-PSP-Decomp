/* GT PSP EBOOT 0x00111db4 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00111db4_op(R2LeafPObjK *self, s32 value)
{
    R2LeafPObjK  *object;
    s32 value_b;
    value_b = 0;
    if (0 < (s32)self->u32_0) {
        object = self;
        do {
            value_b = value_b + 1;
            object->u32_4 = value + (s32)object->u32_4;
            object = ((void *) object) + 4;
        } while (value_b < (s32)self->u32_0);
    }
    return;
}
