/* GT PSP EBOOT 0x00127558 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00127558(Arg0Object_04280f *value, u32 value2, u32 value3)
{
  Frame_00127558 frame;
  frame.slot_1a = 0;
  frame.slot_16 = 0;
  frame.slot_12 = 0;
  frame.slot_11 = 0;
  frame.slot_2d = 0;
  FUN_00144b54(frame.slot_30, value2, value3);
  value->u32_16 = frame.slot_1a;
  value->u32_1a = frame.slot_16;
  value->u8_3 = frame.slot_2d;
  value->u8_1f = frame.slot_11;
  value->u8_1e = frame.slot_12;
  return;
}
