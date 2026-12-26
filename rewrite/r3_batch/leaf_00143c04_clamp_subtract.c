/* GT PSP EBOOT 0x00143C04 - move the car value down by the requested amount, returning the applied part. */
#include "r3_batch.h"

float leaf_00143c04_clamp_subtract(R3CarHolder *self, float x)
{
  float first = r3_fn_00143b98(self);
  float result = x;
  float stored = 0.0f;
  batch_00143b50_update_byte_77d(r3b_neg(x), self);
  if (first < x)
    result = gt_fpu_sub(x, gt_fpu_sub(x, first));
  else
    stored = gt_fpu_sub(first, x);
  r3_fn_00143b44(self, stored);
  return result;
}

