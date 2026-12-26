/* GT PSP EBOOT 0x000a4be4 - adapted tail operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"
s32 r2_tail_000a4be4_op(R2TailObjA *self, R2TailObjA *other)
{
  s32 value;
  u32 value_b;
  float amount;
  float amount_b;
  float amount_c;
  float amount_d;
  float amount_e;
  float amount_f;
  float amount_g;
  float amount_h;
  float amount_i;
  float amount_j;
  float amount_k;
  float amount_l[3];
  value = (s32) self->u32_c;
  if (value != 0)
  {
    value_b = gt_fpu_bits(r2_ext_00152338(r2_bits_f32(self->u32_34), gt_ptr_from_u32(value)));
    r2_ext_00363c24(gt_fpu_from_bits(value_b), &amount_h, &amount_g);
    value_b = gt_fpu_bits(r2_ext_001523a0(r2_bits_f32(self->u32_34), gt_ptr_from_u32(self->u32_c)));
    r2_ext_00363c24(gt_fpu_from_bits(value_b), &amount_j, &amount_i);
    value_b = gt_fpu_bits(r2_ext_00152408(r2_bits_f32(self->u32_34), gt_ptr_from_u32(self->u32_c)));
    r2_ext_00363c24(gt_fpu_from_bits(value_b), amount_l, &amount_k);
    amount_e = gt_fpu_add(gt_fpu_mul(gt_fpu_mul(amount_i, amount_h), amount_l[0]), gt_fpu_mul(amount_j, amount_k));
    other->u32_8 = r2_f32_bits(gt_fpu_sub((float) gt_fpu_mul(gt_fpu_mul(amount_i, amount_h), amount_k), gt_fpu_mul(amount_j, amount_l[0])));
    other->u32_4 = r2_f32_bits(gt_fpu_mul((float) amount_i, amount_g));
    other->u32_0 = r2_f32_bits((float) amount_e);
    amount = (float) r2_ext_00151fb0(r2_bits_f32(self->u32_34), gt_ptr_from_u32(self->u32_c));
    amount_f = r2_bits_f32((u32) other->u32_4);
    amount_b = (float) r2_ext_00151f44(r2_bits_f32(self->u32_34), gt_ptr_from_u32(self->u32_c));
    amount_d = r2_bits_f32((u32) other->u32_8);
    amount_c = (float) r2_ext_00151ed8(r2_bits_f32(self->u32_34), gt_ptr_from_u32(self->u32_c));
    other->u32_c = r2_f32_bits((float) gt_fpu_neg(gt_fpu_add(gt_fpu_add(gt_fpu_mul(amount_e, amount), gt_fpu_mul(amount_f, amount_b)), gt_fpu_mul(amount_d, amount_c))));
  }
  return value != 0;
}

