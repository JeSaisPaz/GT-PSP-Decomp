/* GT PSP EBOOT 0x000f4688 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000f4688_op(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third)
{
  self->u32_0 = r2_f32_bits(gt_fpu_add((float) gt_fpu_add(gt_fpu_add(gt_fpu_mul(r2_bits_f32((u32) other->u32_0), third->float_40), gt_fpu_mul(r2_bits_f32((u32) other->u32_4), third->float_50)), gt_fpu_mul(r2_bits_f32((u32) other->u32_8), third->float_60)), third->float_70));
  self->u32_4 = r2_f32_bits(gt_fpu_add((float) gt_fpu_add(gt_fpu_add(gt_fpu_mul(r2_bits_f32((u32) other->u32_0), third->float_44), gt_fpu_mul(r2_bits_f32((u32) other->u32_4), third->float_54)), gt_fpu_mul(r2_bits_f32((u32) other->u32_8), third->float_64)), third->float_74));
  self->u32_8 = r2_f32_bits(gt_fpu_add((float) gt_fpu_add(gt_fpu_add(gt_fpu_mul(r2_bits_f32((u32) other->u32_0), third->float_48), gt_fpu_mul(r2_bits_f32((u32) other->u32_4), third->float_58)), gt_fpu_mul(r2_bits_f32((u32) other->u32_8), third->float_68)), third->float_78));
  return;
}

