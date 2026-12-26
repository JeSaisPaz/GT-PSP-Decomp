/* GT PSP EBOOT 0x00100970 - leaf helper */
#include "b04_course_r2_00.h"
u32 gen_b04_course_r2_00_00100970(Arg0Object_064dd1 *value, u32 value2, u32 value3, u32 value4)
{
  Frame_00100970 frame;
  s32 state;
  u32 result;
  state = FUN_000f78f8(((void *) value) + 0x20, frame.slot_40, frame.slot_34, value3, value4);
  result = 0;
  if (state != 0)
  {
    result = FUN_001001c8(value, value2, ((void *) value) + 0x20, frame.slot_40, frame.slot_34, 0, value->u16_4c - 1, 0);
  }
  return result;
}
