/* GT PSP EBOOT 0x000f37ac - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000f37ac_param(float value, float value_b)
{
  if (gt_fpu_neg(value_b) <= value)
  {
    if (value < 0.0f)
    {
      value = gt_fpu_neg(value_b);
    }
    else
      if (value < value_b)
    {
      value = value_b;
    }
  }
  return value;
}

