/* GT PSP EBOOT 0x000b89a8 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000b89a8_op(R2TailObjG *self)
{
  R2TailObjG *object;
  u32 value;
  float amount;
  float amount_b;
  float amount_c;
  float amount_d;
  object = GT_LOAD_P(R2TailObjG, self->ptr_4);
  amount_c = object->float_6cc;
  amount_b = object->float_6d0;
  amount_d = object->float_6d4;
  amount = (float) r2_ext_00345d7c(gt_fpu_add(gt_fpu_add(gt_fpu_mul(object->float_6f8, object->float_6f8), gt_fpu_mul(object->float_6f4, object->float_6f4)), gt_fpu_mul(object->float_6f0, object->float_6f0)));
  value = 1;
  if ((0.0048225312f <= gt_fpu_add(gt_fpu_add(gt_fpu_mul(amount_c, amount_c), gt_fpu_mul(amount_b, amount_b)), gt_fpu_mul(amount_d, amount_d))) || (0.05235988f <= amount))
  {
    value = 0;
  }
  return value;
}

