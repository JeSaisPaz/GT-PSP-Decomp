/* GT PSP EBOOT 0x000cb2e0 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000cb2e0_op(float value, R2LeafOpObjA *self)
{
  self->u32_cc = r2_f32_bits(gt_fpu_add((float) r2_bits_f32((u32) self->u32_cc), self->float_154));
  self->u32_d4 = r2_f32_bits(gt_fpu_add((float) r2_bits_f32((u32) self->u32_d4), gt_fpu_mul(self->float_154, gt_fpu_div(gt_fpu_div(value, 1000.0f), 0.016683333f))));
  return;
}

