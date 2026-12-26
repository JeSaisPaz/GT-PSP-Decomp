/* GT PSP EBOOT 0x0012c458 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012c458(u32 value, u32 value2)
{
  Frame_0012c458 frame;
  s32 state;
  u32 result;
  thunk_FUN_0012e2cc(frame.slot_190);
  state = FUN_00131b10(frame.slot_190, 0, value, value2);
  result = 0;
  if (state != 0)
  {
    result = FUN_0012e73c(frame.slot_190);
  }
  FUN_0012e448(frame.slot_190);
  return result;
}
