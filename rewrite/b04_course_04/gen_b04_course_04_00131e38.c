/* GT PSP EBOOT 0x00131e38 - leaf helper */
#include "b04_course_04.h"
s32 gen_b04_course_04_00131e38(u32 value, u32 value2, u32 value3)
{
  Frame_00131e38 frame;
  s32 state;
  s32 offset;
  state = FUN_e041_0012e73c(value);
  if (0 < state)
  {
    offset = 0;
    do
    {
      FUN_00131d44(value, offset, frame.slot_40);
      if ((frame.slot_30 & value2) == value3)
      {
        return offset;
      }
      offset = offset + 1;
    }
    while (state != offset);
  }
  return -1;
}
