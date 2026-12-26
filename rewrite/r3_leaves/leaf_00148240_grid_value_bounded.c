/* GT PSP EBOOT 0x00148240 - grid value for signed half coordinates, capped at the object's +0xFC limit + 1. */
#include "r3_leaves.h"

float leaf_00148240_grid_value_bounded(R3GridObject *self, u32 x_in, u32 y_in, float *out)
{
  u32 x = (u32) ((s32) ((s16) x_in));
  u32 y = (u32) ((s32) ((s16) y_in));
  float value = r3_fn_00148178(self, x, y, out);
  float limit = gt_fpu_add(self->limit_FC, 1.0f);
  if (limit < value)
    value = limit;
  return value;
}

