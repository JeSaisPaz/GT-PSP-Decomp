/* GT PSP EBOOT 0x0012ebfc - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ebfc(Arg0Object_4bbf5c *value, u32 value2)
{
  (void) value2;
  Frame_0012ebfc frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_c8 != (-1)) || (value->s32_cc != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_cc) << 32) | (u32) (value->u32_c8), frame.slot_20);
    word = (u32) frame.slot_1a;
  }
  return word;
}
