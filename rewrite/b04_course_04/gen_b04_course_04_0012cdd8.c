/* GT PSP EBOOT 0x0012cdd8 - leaf helper */
#include "b04_course_04.h"
s32 gen_b04_course_04_0012cdd8(u32 value, u32 value2)
{
  Frame_0012cdd8 frame;
  FUN_0012cd20(value, value2, frame.slot_30);
  if (frame.slot_28 < 0)
  {
    frame.slot_28 = frame.slot_28 + 3;
  }
  return frame.slot_28 >> 2;
}
