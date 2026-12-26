/* GT PSP EBOOT 0x0011f00c - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011f00c(u32 value, void *value2)
{
  Frame_0011f00c frame;
  (void) value;
  frame.slot_1c = 0x40800000;
  frame.slot_18 = 0x41200000;
  frame.slot_14 = 0x3f800000;
  frame.slot_50 = 0x3f800000;
  frame.slot_3c = 0x3f800000;
  frame.slot_28 = 0x3f800000;
  frame.slot_40 = 0;
  frame.slot_30 = 0;
  frame.slot_20 = 0;
  frame.slot_4c = 0;
  frame.slot_2c = 0;
  frame.slot_48 = 0;
  frame.slot_38 = 0;
  frame.slot_44 = 0;
  frame.slot_34 = 0;
  frame.slot_24 = 0;
  FUN_0034a9d4(value2, &frame.slot_50);
  FUN_859a_0034b2e4(-0.3490658402442932f, value2);
  return;
}
