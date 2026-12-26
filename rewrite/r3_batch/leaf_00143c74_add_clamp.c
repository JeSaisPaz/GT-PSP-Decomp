/* GT PSP EBOOT 0x00143C74 - add x to the car value, clamped by the global limit, returning the unused part. */
#include "r3_batch.h"

float leaf_00143c74_add_clamp(R3CarHolder *self, float x)
{
  float first = r3_fn_00143b98(self);
  float sum;
  float rest = x;
  float limit = r3_hot_data_004eeec4;
  batch_00143b50_update_byte_77d(x, self);
  sum = gt_fpu_add(first, x);
  if (limit < sum)
  {
    rest = gt_fpu_sub(x, gt_fpu_sub(sum, limit));
    sum = limit;
  }
  r3_fn_00143b44(self, sum);
  return rest;
}

