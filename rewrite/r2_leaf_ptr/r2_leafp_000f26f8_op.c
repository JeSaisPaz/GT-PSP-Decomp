/* GT PSP EBOOT 0x000f26f8 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000f26f8_op(R2LeafPObjB *self, R2LeafPObjB *other)
{
  float amount;
  amount = ((r2_bits_f32((u32) other->u32_0) * r2_bits_f32((u32) self->u32_0)) + (r2_bits_f32((u32) other->u32_4) * r2_bits_f32((u32) self->u32_4))) + (r2_bits_f32((u32) other->u32_8) * r2_bits_f32((u32) self->u32_8));
  amount = gt_fpu_add(amount, amount);
  other->u32_0 = r2_f32_bits(gt_fpu_sub((float) gt_fpu_mul(r2_bits_f32((u32) self->u32_0), amount), r2_bits_f32((u32) other->u32_0)));
  other->u32_4 = r2_f32_bits(gt_fpu_sub((float) gt_fpu_mul(amount, r2_bits_f32((u32) self->u32_4)), r2_bits_f32((u32) other->u32_4)));
  other->u32_8 = r2_f32_bits(gt_fpu_sub((float) gt_fpu_mul(amount, r2_bits_f32((u32) self->u32_8)), r2_bits_f32((u32) other->u32_8)));
  return;
}

