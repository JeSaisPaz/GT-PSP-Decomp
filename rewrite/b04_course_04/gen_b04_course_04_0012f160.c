/* GT PSP EBOOT 0x0012f160 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012f160(Arg0Object_3bdf98 *value, u32 value2)
{
  (void) value2;
  Frame_0012f160 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_80 != (-1)) || (value->s32_84 != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_84) << 32) | (u32) (value->u32_80), frame.slot_20);
    word = (u32) frame.slot_1a;
  }
  return word;
}
