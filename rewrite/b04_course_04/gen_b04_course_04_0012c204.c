/* GT PSP EBOOT 0x0012c204 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012c204(u32 value, u32 value2)
{
  Frame_0012c204 frame;
  s32 state;
  u32 result;
  state = FUN_0012bfe0(value, value2, frame.slot_90, 0x80);
  result = 0xffffffff;
  if (state != 0)
  {
    result = FUN_0012c0cc(0x22, frame.slot_90);
  }
  return result;
}
