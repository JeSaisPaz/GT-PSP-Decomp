/* GT PSP EBOOT 0x000cb4f8 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000cb4f8_op(float value, R2LeafOpObjA *self)
{
  float amount;
  amount = 0.0f;
  if (0.0f < self->float_150)
  {
    value = gt_fpu_div(value, self->float_150);
    amount = 1.0f;
    if ((value <= 1.2f) && ((amount = 0.0f, 0.0f <= value)))
    {
      amount = gt_fpu_div(value, 1.2f);
    }
  }
  return amount;
}

