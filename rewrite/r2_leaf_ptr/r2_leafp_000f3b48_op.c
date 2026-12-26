/* GT PSP EBOOT 0x000f3b48 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u32 r2_leafp_000f3b48_op(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third)
{
    float amount;
    float amount_b;
    /* the EBOOT's order: c + (dot), but (dot) + c */
    amount = r2_bits_f32((u32)third->u32_c) + (((r2_bits_f32((u32)third->u32_0) * r2_bits_f32((u32)other->u32_0)) + (r2_bits_f32((u32)third->u32_4) * r2_bits_f32((u32)other->u32_4))) + (r2_bits_f32((u32)third->u32_8) * r2_bits_f32((u32)other->u32_8)));
    amount_b = (((r2_bits_f32((u32)self->u32_0) * r2_bits_f32((u32)third->u32_0)) + (r2_bits_f32((u32)self->u32_4) * r2_bits_f32((u32)third->u32_4))) + (r2_bits_f32((u32)self->u32_8) * r2_bits_f32((u32)third->u32_8))) + r2_bits_f32((u32)third->u32_c);
    return (amount < 0.0f && amount_b < amount) || (0.0f < amount && amount_b <= 0.0f);
}
