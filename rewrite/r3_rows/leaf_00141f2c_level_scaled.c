/* GT PSP EBOOT 0x00141F2C - weight balance from 0x141EF8, scaled by 0.625 while the level flag is 1. */
#include "r3_rows.h"

float leaf_00141f2c_level_scaled(R3CarHolder *self, s32 mode)
{
  float value = r3_fn_00141ef8(self, mode);
  if (r3_rows_global_0056550c == 1u)
    value = gt_fpu_mul(value, 0.625f);
  return value;
}

