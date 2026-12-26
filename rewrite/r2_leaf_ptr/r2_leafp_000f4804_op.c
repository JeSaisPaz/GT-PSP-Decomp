/* GT PSP EBOOT 0x000f4804 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000f4804_op(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third)
{
  float amount;
  self->u32_0 = r2_f32_bits(gt_fpu_div((float) gt_fpu_sub(gt_fpu_mul(r2_bits_f32((u32) other->u32_0) * r2_bits_f32((u32) other->u32_c), third->float_110), gt_fpu_mul(r2_bits_f32((u32) other->u32_8), third->float_114)), gt_fpu_add(third->float_130, third->float_130)));
  self->u32_4 = r2_f32_bits(gt_fpu_div((float) gt_fpu_sub(gt_fpu_mul(r2_bits_f32((u32) other->u32_4) * r2_bits_f32((u32) other->u32_c), third->float_118), gt_fpu_mul(r2_bits_f32((u32) other->u32_8), third->float_11c)), gt_fpu_add(third->float_130, third->float_130)));
  amount = r2_bits_f32((u32) other->u32_8);
  self->u32_c = r2_f32_bits((float) 1.0f);
  self->u32_8 = r2_f32_bits((float) amount);
  return;
}

