/* GT PSP EBOOT 0x00104f70 - leaf helper */
#include "b04_course_r2_00.h"
#include "../include/gt_fpu.h"
u64 gen_b04_course_r2_00_00104f70(Arg0Object_074216 *value, void *value2)
{
  s32 offset;
  s32 delta;
  s32 word;
  float value_f;
  float scale_f;
  word = 0;
  scale_f = 3.4028235e+38f;
  if (value->u16_4 != 0)
  {
    delta = 0;
    offset = value->s32_24;
    while (1)
    {
      offset = offset + (delta * 0x10);
      value_f = (float) FUN_00104dd0(offset, value2);
      delta = delta + 1;
      if (value_f < scale_f)
      {
        word = offset;
        scale_f = value_f;
      }
      if (((s32) ((u32) value->u16_4)) <= delta)
        break;
      offset = value->s32_24;
    }

  }
  return (((u64) gt_fpu_bits(scale_f)) << 32) | ((u32) word);
}
