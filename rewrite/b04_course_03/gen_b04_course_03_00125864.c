/* GT PSP EBOOT 0x00125864 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00125864(Arg0Object_1db263 *value, Arg1Object_c76783 *object2)
{
  Frame_00125864 frame;
  FUN_001239b4(value->u32_8, &frame.slot_20);
  object2->f32_4 = GenBitsF32((u32) frame.slot_1c);
  object2->f32_0 = GenBitsF32((u32) frame.slot_20);
  object2->f32_8 = GenBitsF32((u32) frame.slot_18);
  return;
}
