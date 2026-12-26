/* GT PSP EBOOT 0x000f3878 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000f3878_param(float value, float value_b)
{
  value = gt_fpu_sub(value, value_b);
  if (180.0f < value)
  {
    value = gt_fpu_sub(value, 360.0f);
  }
  if (value < (-180.0f))
  {
    value = gt_fpu_add(value, 360.0f);
  }
  return value;
}

