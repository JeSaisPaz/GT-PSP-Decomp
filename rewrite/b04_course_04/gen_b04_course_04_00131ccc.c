/* GT PSP EBOOT 0x00131ccc - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00131ccc(Arg0Object_4bbf5c *value, u32 value2)
{
  (void) value2;
  Frame_00131ccc frame;
  u32 result;
  s32 state;
  u32 offset;
  offset = 0;
  if ((value->s32_c8 != (-1)) || (value->s32_cc != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_cc) << 32) | (u32) (value->u32_c8), frame.slot_20);
    offset = (u32) frame.slot_1a;
  }
  state = FUN_00131c68(value);
  if (state != 0)
  {
    offset = offset + 4;
  }
  return offset;
}
