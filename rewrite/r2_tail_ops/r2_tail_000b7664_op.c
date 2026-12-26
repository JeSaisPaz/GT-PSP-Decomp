/* GT PSP EBOOT 0x000b7664 - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000b7664_op(float value, R2TailObjE *self, R2TailObjE *other)
{
  s32 value_b;
  float amount;
  float amount_b;
  float root;
  amount_b = other->float_48;
  if (self->s8_28 == '\x01')
  {
    amount = 1.0f;
    amount_b = 0.0f;
  }
  else
  {
    amount = gt_fpu_add(amount_b, 1.0f);
  }
  value_b = 3;
  do
  {
    value_b = value_b + (-1);
    root = (float) r2_ext_00345d7c(gt_fpu_mul(value, amount));
    amount = gt_fpu_add(amount_b, gt_fpu_add(gt_fpu_mul(gt_fpu_mul(root, other->float_44), root), 1.0f));
  }
  while (value_b != 0);
  return root;
}

