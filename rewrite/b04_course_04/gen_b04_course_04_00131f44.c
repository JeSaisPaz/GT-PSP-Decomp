/* GT PSP EBOOT 0x00131f44 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00131f44(u32 value, u32 value2)
{
  Frame_00131f44 frame;
  FUN_00131d44(value, value2, frame.slot_30);
  return frame.slot_1c;
}
