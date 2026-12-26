/* GT PSP EBOOT 0x0012ee00 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ee00(Arg0Object_71c0b7 *value, u32 value2)
{
  (void) value2;
  Frame_0012ee00 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_18 != (-1)) || (value->s32_1c != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_1c) << 32) | (u32) (value->u32_18), frame.slot_20);
    word = (u32) frame.slot_1e;
  }
  return word;
}
