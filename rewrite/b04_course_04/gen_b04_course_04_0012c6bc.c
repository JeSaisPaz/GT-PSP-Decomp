/* GT PSP EBOOT 0x0012c6bc - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012c6bc(u32 value, u32 value2)
{
  Frame_0012c6bc frame;
  FUN_0af3_0012c5cc(value, value2, frame.slot_30);
  return frame.slot_30[0];
}
