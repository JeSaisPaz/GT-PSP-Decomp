/* GT PSP EBOOT 0x0012eda0 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012eda0(Arg0Object_b5649f *value, u32 value2)
{
  (void) value2;
  Frame_0012eda0 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_60 != (-1)) || (value->s32_64 != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_64) << 32) | (u32) (value->u32_60), frame.slot_50);
    word = (u32) frame.slot_18;
  }
  return word;
}
