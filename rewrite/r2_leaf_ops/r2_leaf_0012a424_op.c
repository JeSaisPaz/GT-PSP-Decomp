/* GT PSP EBOOT 0x0012a424 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_0012a424_op(u32 value, R2LeafOpObjAH *self, R2LeafOpObjAA *other)
{
  u16 half;
  float amount;
  (void) value;
  amount = other->float_4;
  half = (u16) gt_fpu_trunc_w(amount);
  if (2.1474836e+09f <= amount)
  {
    half = (u16) gt_fpu_trunc_w(gt_fpu_sub(amount, 2.1474836e+09f));
  }
  self->u16_16 = half;
  amount = r2_bits_f32((u32) other->s32_8);
  half = (u16) gt_fpu_trunc_w(amount);
  if (2.1474836e+09f <= amount)
  {
    half = (u16) gt_fpu_trunc_w(gt_fpu_sub(amount, 2.1474836e+09f));
  }
  self->u16_18 = half;
  amount = r2_bits_f32((u32) other->s32_c);
  half = (u16) gt_fpu_trunc_w(amount);
  if (2.1474836e+09f <= amount)
  {
    half = (u16) gt_fpu_trunc_w(gt_fpu_sub(amount, 2.1474836e+09f));
  }
  self->u16_12 = half;
  amount = other->float_10;
  half = (u16) gt_fpu_trunc_w(amount);
  if (2.1474836e+09f <= amount)
  {
    half = (u16) gt_fpu_trunc_w(gt_fpu_sub(amount, 2.1474836e+09f));
  }
  self->u16_14 = half;
  self->u16_40 = (s16) gt_fpu_trunc_w(gt_fpu_mul(other->float_14, 10000.0f));
  self->u16_34 = other->u16_30;
  self->u16_36 = other->u16_32;
  return;
}

