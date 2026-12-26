/* GT PSP EBOOT 0x0014E400 - classify the three float thresholds into a route code. */
#include "r3_batch.h"

u32 batch_0014e400_route_code(float x, float y, float z, s32 flag)
{
  u32 flag_byte = ((u32) flag) & 0xFFu;
  u32 positive = (flag_byte != 0u) && (0.0f < gt_fpu_mul(x, z));
  if ((y == 0.0f) || ((0.0f < gt_fpu_mul(y, x)) && (gt_fpu_mul(x, gt_fpu_sub(y, x)) < 0.0f)))
    return (positive) ? (4u) : (1u);
  if (0.0f < x)
  {
    if (y < x)
    {
      if (flag_byte == 0u)
        return 3u;
      return (0.0f < gt_fpu_mul(y, z)) ? (2u) : (3u);
    }
  }
  else
    if (x < 0.0f)
  {
    if (x < y)
    {
      if (flag_byte == 0u)
        return 3u;
      return (0.0f < gt_fpu_mul(y, z)) ? (2u) : (3u);
    }
    if (x <= y)
      return 0u;
    return (z < x) ? (2u) : (0u);
  }
  if (x < y)
  {
    if (x < z)
      return 2u;
    return 0u;
  }
  if (x <= y)
    return 0u;
  if (z < x)
    return 2u;
  return 0u;
}

