/* GT PSP EBOOT 0x0012f100 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012f100(Arg0Object_566a11 *value, u32 value2)
{
  (void) value2;
  Frame_0012f100 frame;
  u32 result;
  u32 word;
  word = 0xffffffff;
  if ((value->s32_70 != (-1)) || (value->s32_74 != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_74) << 32) | (u32) (value->u32_70), frame.slot_20);
    word = (u32) frame.slot_1c;
  }
  return word;
}
