/* GT PSP EBOOT 0x00101500 - leaf helper */
#include "b04_course_r2_00.h"
u32 gen_b04_course_r2_00_00101500(Arg0Object_064dd1 *value, u32 value2, void *value3, void *value4)
{
  Frame_00101500 frame;
  s32 state;
  u32 result;
  state = FUN_000f7728(((void *) value) + 0x20, frame.slot_40, frame.slot_34, value3, value4);
  result = 0;
  if (state != 0)
  {
    result = FUN_001001c8(value, value2, ((void *) value) + 0x20, frame.slot_40, frame.slot_34, 0, value->u16_4c - 1, 0);
  }
  return result;
}
