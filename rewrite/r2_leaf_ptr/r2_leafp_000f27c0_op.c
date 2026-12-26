/* GT PSP EBOOT 0x000f27c0 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
float r2_leafp_000f27c0_op(float value, float value_b, R2LeafPObjB *self)
{
  float amount;
  amount = 0.0f;
  if (r2_bits_f32((u32) self->u32_4) != 0.0f)
  {
    amount = gt_fpu_div(gt_fpu_neg(gt_fpu_add(gt_fpu_add(gt_fpu_mul(r2_bits_f32((u32) self->u32_0), value), gt_fpu_mul(r2_bits_f32((u32) self->u32_8), value_b)), r2_bits_f32((u32) self->u32_c))), r2_bits_f32((u32) self->u32_4));
  }
  return amount;
}

