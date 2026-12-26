/* GT PSP EBOOT 0x00131f88 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00131f88(Arg0Object_888e30 *value)
{
  Frame_00131f88 frame;
  s8 state;
  state = value->u8_10;
  if (state == (-1))
  {
    value->u8_10 = 0;
    state = '\0';
  }
  FUN_2cf3_00131d44(value, (s32) state, frame.slot_30);
  return frame.slot_30[0];
}
