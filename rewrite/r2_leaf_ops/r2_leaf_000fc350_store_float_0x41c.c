/* GT PSP EBOOT 0x000fc350 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000fc350_store_float_0x41c(R2LeafOpObjY *self)
{
    float amount;
    if (r2_bits_f32((u32)self->u32_41c) < 0.0f) {
        self->u32_41c = self->u32_414;
        self->u32_420 = self->u32_418;
        amount = r2_bits_f32((u32)self->u32_4);
    } else {
        amount = r2_bits_f32((u32)self->u32_4);
    }
    if (amount == 1.0f) {
        self->u32_4 = 0x3fa66666;
        amount = r2_bits_f32((u32)self->u32_49c);
    } else {
        amount = r2_bits_f32((u32)self->u32_49c);
    }
    if (((amount == 100.0f) && (r2_bits_f32((u32)self->u32_4a0) == 1000.0f)) && (r2_bits_f32((u32)self->u32_4a4) == 0.0f)) {
        self->u32_4a0 = self->u32_c;
        self->u32_49c = self->u32_30;
        self->u32_4a4 = self->u32_38;
        self->u32_34 = self->u32_c;
    }
    return;
}
