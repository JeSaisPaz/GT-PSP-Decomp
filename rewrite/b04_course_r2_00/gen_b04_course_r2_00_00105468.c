/* GT PSP EBOOT 0x00105468 - leaf helper */
#include "b04_course_r2_00.h"
#include "../include/gt_fpu.h"
u64 gen_b04_course_r2_00_00105468(Arg0Object_bf0bda *value, void *value2)
{
  s32 offset;
  s32 delta;
  float value_f;
  if (value->s32_10 < 1)
  {
    label_1:
    offset = 0;

    value_f = -1.0f;
  }
  else
  {
    delta = 0;
    offset = value->s32_14;
    while (1)
    {
      offset = offset + (delta * 0x40);
      value_f = (float) FUN_00105348(offset, value2);
      delta = delta + 1;
      if (0.0f <= value_f)
        break;
      if (value->s32_10 <= delta)
        goto label_1;
      offset = value->s32_14;
    }

  }
  return (((u64) gt_fpu_bits(value_f)) << 32) | ((u32) offset);
}
