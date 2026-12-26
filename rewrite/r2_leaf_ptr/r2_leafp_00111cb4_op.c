/* GT PSP EBOOT 0x00111cb4 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00111cb4_op(R2LeafPObjK *self, R2LeafPObjK *other)
{
  float amount;
  float amount_b;
  amount = r2_bits_f32((u32) other->u32_8);
  amount_b = r2_bits_f32((u32) other->u32_4);
  self->u32_0 = r2_f32_bits(gt_fpu_add((float) r2_bits_f32((u32) self->u32_0), r2_bits_f32((u32) other->u32_0)));
  self->u32_8 = r2_f32_bits(gt_fpu_add((float) r2_bits_f32((u32) self->u32_8), gt_fpu_sub(amount, 1.0f)));
  self->u32_4 = r2_f32_bits(gt_fpu_add((float) r2_bits_f32((u32) self->u32_4), amount_b));
  return;
}

