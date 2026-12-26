/* GT PSP EBOOT 0x0012f220 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012f220(Arg0Object_98f740 *value, u32 value2)
{
  (void) value2;
  Frame_0012f220 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_90 != (-1)) || (value->s32_94 != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_94) << 32) | (u32) (value->u32_90), frame.slot_20);
    word = (u32) frame.slot_1a;
  }
  return word;
}
