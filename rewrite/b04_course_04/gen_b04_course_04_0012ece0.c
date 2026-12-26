/* GT PSP EBOOT 0x0012ece0 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ece0(Arg0Object_f5990e *value, u32 value2)
{
  (void) value2;
  Frame_0012ece0 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_40 != (-1)) || (value->s32_44 != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_44) << 32) | (u32) (value->u32_40), frame.slot_40);
    word = (u32) frame.slot_1e;
  }
  return word;
}
