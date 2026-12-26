/* GT PSP EBOOT 0x0012ce68 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ce68(u32 value, u32 *object2, u32 *object3)
{
  Frame_0012ce68 frame;
  s32 state;
  state = FUN_0012cc0c(value, frame.slot_30);
  if (state != 0)
  {
    *object2 = (u32) frame.slot_1d;
    *object3 = (u32) frame.slot_1c;
  }
  return (u8) (state != 0);
}
