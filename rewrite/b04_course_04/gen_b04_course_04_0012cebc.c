/* GT PSP EBOOT 0x0012cebc - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012cebc(u32 value, u32 value2, u32 *object3, u32 *object4)
{
  Frame_0012cebc frame;
  s32 state;
  state = FUN_0012cb60(value, value2, frame.slot_30);
  if (state != 0)
  {
    *object3 = (u32) frame.slot_1d;
    *object4 = (u32) frame.slot_1c;
  }
  return (u8) (state != 0);
}
