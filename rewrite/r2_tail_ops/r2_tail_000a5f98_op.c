/* GT PSP EBOOT 0x000a5f98 - adapted tail operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"
void r2_tail_000a5f98_op(R2TailObjC *self, R2TailObjA *other)
{
  R2TailObjC *object;
  float amount;
  float amount_b;
  u32 value;
  float amount_c;
  float amount_d;
  float amount_e;
  float amount_f;
  float amount_g;
  if (GT_LOAD_P(R2TailObjC, self->ptr_c) != 0)
  {
    object = GT_LOAD_P(R2TailObjC, GT_LOAD_P(R2TailObjC, self->ptr_c)->ptr_8);
    value = object->u32_700;
    amount = object->float_6f8;
    amount_b = object->float_6f0;
    amount_c = object->float_6f4;
    r2_ext_00363c24(gt_fpu_from_bits(object->u32_6fc), &amount_e, &amount_d);
    r2_ext_00363c24(gt_fpu_from_bits(value), &amount_g, &amount_f);
    other->u32_8 = r2_f32_bits(gt_fpu_sub((float) gt_fpu_neg(amount_c), gt_fpu_mul(amount, amount_e)));
    /* amount * (d * f), as the EBOOT: the other order rounds differently and the drift reaches the physics. */
    other->u32_4 = r2_f32_bits(gt_fpu_add((float) gt_fpu_mul(amount_b, amount_g), gt_fpu_mul(amount, gt_fpu_mul(amount_d, amount_f))));
    other->u32_0 = r2_f32_bits(gt_fpu_sub((float) gt_fpu_mul(amount_b, amount_f), gt_fpu_mul(amount, gt_fpu_mul(amount_d, amount_g))));
  }
  return;
}

