/* GT PSP EBOOT 0x001123c4 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001123c4(u32 value, Arg1Object_dcc0bc *object2)
{
  Frame_001123c4 frame;
  (void) value;
  frame.slot_14 = object2->f32_c;
  frame.slot_20 = object2->f32_0;
  frame.slot_1c = object2->f32_4;
  frame.slot_18 = object2->f32_8;
  FUN_fixa0436c_0011235c(gen_arru8_004ee05c, &frame.slot_20);
  return;
}
