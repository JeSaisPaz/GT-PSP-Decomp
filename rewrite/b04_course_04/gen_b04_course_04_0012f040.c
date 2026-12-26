/* GT PSP EBOOT 0x0012f040 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012f040(Arg0Object_a3e6c3 *value, u32 value2)
{
  (void) value2;
  Frame_0012f040 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_d8 != (-1)) || (value->s32_dc != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_dc) << 32) | (u32) (value->u32_d8), frame.slot_30);
    word = (u32) frame.slot_2e;
  }
  return word;
}
