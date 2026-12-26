/* GT PSP EBOOT 0x0012f580 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012f580(Arg0Object_6d28f6 *value, u32 value2)
{
  (void) value2;
  Frame_0012f580 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_100 != (-1)) || (value->s32_104 != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_104) << 32) | (u32) (value->u32_100), frame.slot_20);
    word = (u32) frame.slot_1a;
  }
  return word;
}
