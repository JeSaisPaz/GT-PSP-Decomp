/* GT PSP EBOOT 0x000f24d4 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000f24d4_op(float value, R2LeafPObjB *self)
{
    if (value < r2_bits_f32((u32)self->u32_0)) {
        self->u32_0 = r2_f32_bits((float)value);
    }
    if (value < r2_bits_f32((u32)self->u32_4)) {
        self->u32_4 = r2_f32_bits((float)value);
    }
    if (value < r2_bits_f32((u32)self->u32_8)) {
        self->u32_8 = r2_f32_bits((float)value);
    }
    return;
}
