/* GT PSP EBOOT 0x000f37f4 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u32 r2_leafp_000f37f4_op(float value, float value_b, float value_c, R2LeafPObjB *self)
{
    u32 value_d;
    float amount;
    float amount_b;
    float sum;
    float diff;
    amount_b = r2_bits_f32((u32)self->u32_4);
    amount = -0.0f;
    self->u32_0 = r2_f32_bits(GenMulF(GenNegF(r2_bits_f32((u32)self->u32_0)), value));
    self->u32_8 = r2_f32_bits(GenMulF(value, GenNegF(r2_bits_f32((u32)self->u32_8))));
    if (amount_b < 0.0f) {
        value_d = 1;
        sum = GenAddF(amount_b, value_c);
        if (!(0.0f < sum)) {
            amount = GenNegF(sum);
            value_d = 0;
        }
    } else {
        amount = -0.0f;
        value_d = 1;
        diff = GenSubF(amount_b, value_c);
        if (!(diff < 0.0f)) {
            amount = GenNegF(diff);
            value_d = 0;
        }
    }
    self->u32_4 = r2_f32_bits(GenMulF(value_b, amount));
    return value_d;
}
