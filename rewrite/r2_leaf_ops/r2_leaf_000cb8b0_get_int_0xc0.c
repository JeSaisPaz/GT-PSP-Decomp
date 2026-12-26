/* GT PSP EBOOT 0x000cb8b0 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000cb8b0_get_int_0xc0(R2LeafOpObjI *self)
{
  s32 value;
  s32 value_b;
  s32 value_c;
  value_b = (s32) self->u32_c0;
  if (self->s16_4e <= value_b)
  {
    return self->float_58;
  }
  value_c = (s32) self->s16_4c;
  if (value_c <= value_b)
  {
    return gt_fpu_add(self->float_54, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(self->float_58, self->float_54), gt_fpu_cvt_s_w(value_b - value_c)), (float) (self->s16_4e - value_c)));
  }
  value = (s32) self->s16_4a;
  if (value < value_b)
  {
    return gt_fpu_add(self->float_50, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(self->float_54, self->float_50), gt_fpu_cvt_s_w(value_b - value)), gt_fpu_cvt_s_w(value_c - value)));
  }
  return gt_fpu_add(gt_fpu_div(gt_fpu_mul(gt_fpu_sub(self->float_50, 1.0f), gt_fpu_cvt_s_w(value_b)), gt_fpu_cvt_s_w(value)), 1.0f);
}

