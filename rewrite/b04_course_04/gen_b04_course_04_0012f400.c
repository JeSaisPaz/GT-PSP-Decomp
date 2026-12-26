/* GT PSP EBOOT 0x0012f400 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012f400(Arg0Object_b8c4fa *value, u32 value2)
{
  (void) value2;
  Frame_0012f400 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_b8 != (-1)) || (value->s32_bc != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_bc) << 32) | (u32) (value->u32_b8), frame.slot_20);
    word = (u32) frame.slot_1e;
  }
  return word;
}
