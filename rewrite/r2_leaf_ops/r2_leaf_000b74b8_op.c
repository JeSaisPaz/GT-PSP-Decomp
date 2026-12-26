/* GT PSP EBOOT 0x000b74b8 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000b74b8_op(float value, s32 value_b, R2LeafOpObjE *self, s32 value_c)
{
  float amount;
  float amount_b;
  float amount_c;
  amount = 1.0f;
  if (value_c != 0)
  {
    if ((value_c == 2) && (value_b == 5))
    {
      value_b = 0xf;
    }
    if ((value_b == 5) || (value_b == 3))
    {
      amount = self->float_198;
    }
    else
    {
      if (value_b != 0xf)
      {
        return 1.0f;
      }
      amount = self->float_19c;
    }
    amount_c = self->float_1a4;
    amount_b = self->float_1a0;
    if (amount_c <= amount_b)
    {
      return amount;
    }
    if (value <= amount_b)
    {
      amount = 1.0f;
    }
    else
      if (value < amount_c)
    {
      return gt_fpu_add(gt_fpu_div(gt_fpu_mul(gt_fpu_sub(amount, 1.0f), gt_fpu_sub(value, amount_b)), gt_fpu_sub(amount_c, amount_b)), 1.0f);
    }
  }
  return amount;
}

