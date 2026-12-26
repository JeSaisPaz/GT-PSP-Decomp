/* GT PSP EBOOT 0x0012ed40 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ed40(Arg0Object_6eb0f9 *value, u32 value2)
{
  (void) value2;
  Frame_0012ed40 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_58 != (-1)) || (value->s32_5c != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_5c) << 32) | (u32) (value->u32_58), frame.slot_50);
    word = (u32) frame.slot_16;
  }
  return word;
}
