/* GT PSP EBOOT 0x0012ce28 - leaf helper */
#include "b04_course_04.h"
s32 gen_b04_course_04_0012ce28(u32 value, u32 value2)
{
  Frame_0012ce28 frame;
  FUN_0012cd20(value, value2, frame.slot_30);
  return (s32) frame.slot_24;
}
