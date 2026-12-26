/* GT PSP EBOOT 0x0012f0a0 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012f0a0(Arg0Object_7458d9 *value, u32 value2)
{
  (void) value2;
  Frame_0012f0a0 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_e0 != (-1)) || (value->s32_e4 != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_e4) << 32) | (u32) (value->u32_e0), frame.slot_20);
    word = (u32) frame.slot_1e;
  }
  return word;
}
