/* GT PSP EBOOT 0x0012ef80 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ef80(Arg0Object_21d47f *value, u32 value2)
{
  (void) value2;
  Frame_0012ef80 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_50 != (-1)) || (value->s32_54 != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_54) << 32) | (u32) (value->u32_50), frame.slot_30);
    word = (u32) frame.slot_2e;
  }
  return word;
}
