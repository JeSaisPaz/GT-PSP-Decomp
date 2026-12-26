/* GT PSP EBOOT 0x0012eec0 - leaf helper */
#include "b04_course_04.h"
s32 gen_b04_course_04_0012eec0(Arg0Object_739aaf *value, u32 value2)
{
  (void) value2;
  Frame_0012eec0 frame;
  u32 result;
  s32 word;
  word = -1;
  if ((value->s32_48 != (-1)) || (value->s32_4c != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_4c) << 32) | (u32) (value->u32_48), frame.slot_b0);
    word = (s32) frame.slot_96;
  }
  return word;
}
