/* GT PSP EBOOT 0x00125774 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00125774(Arg0Object_1db263 *value, Arg1Object_dcc0bc *object2)
{
  Frame_00125774 frame;
  FUN_00123a0c(value->u32_8, frame.slot_50);
  FUN_0034b5e0(&frame.slot_60, frame.slot_50);
  object2->f32_4 = GenBitsF32((u32) frame.slot_5c);
  object2->f32_0 = GenBitsF32((u32) frame.slot_60);
  object2->f32_c = GenBitsF32((u32) frame.slot_54);
  object2->f32_8 = GenBitsF32((u32) frame.slot_58);
  return;
}
