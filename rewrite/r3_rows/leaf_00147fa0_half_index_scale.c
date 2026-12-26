/* GT PSP EBOOT 0x00147FA0 - halfword-indexed phase scale with global bypass. */
#include "r3_rows.h"

float leaf_00147fa0_half_index_scale(R3HalfBaseObject *object, float x)
{
  float value;
  float squared;
  float term;
  if (r3_rows_data_004da690 == 0u)
    return gt_fpu_mul(object->scale_D0, x);
  value = object->values_08[object->base_00];
  squared = gt_fpu_mul(value, value);
  term = gt_fpu_mul(squared, r3b_bitsf(0x3DE38E3Au));
  return gt_fpu_div(gt_fpu_mul(object->scale_D0, gt_fpu_add(gt_fpu_mul(x, x), term)), squared);
}

