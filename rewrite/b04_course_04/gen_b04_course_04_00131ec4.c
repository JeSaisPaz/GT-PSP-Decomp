/* GT PSP EBOOT 0x00131ec4 - leaf helper */
#include "b04_course_04.h"
s32 gen_b04_course_04_00131ec4(u32 value, u32 value2)
{
  Frame_00131ec4 frame;
  s32 state;
  s32 offset;
  state = FUN_e041_0012e73c(value);
  if (0 < state)
  {
    offset = 0;
    do
    {
      FUN_00131d44(value, offset, frame.slot_40);
      if ((value2 & frame.slot_30) != 0)
      {
        return offset;
      }
      offset = offset + 1;
    }
    while (state != offset);
  }
  return -1;
}
