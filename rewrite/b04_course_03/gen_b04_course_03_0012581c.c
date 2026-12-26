/* GT PSP EBOOT 0x0012581c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_0012581c(Arg0Object_1db263 *value, Arg1Object_c76783 *object2)
{
  Frame_0012581c frame;
  FUN_0e62_00124194(&frame.slot_20, value->u32_8);
  object2->f32_4 = GenBitsF32((u32) frame.slot_1c);
  object2->f32_0 = GenBitsF32((u32) frame.slot_20);
  object2->f32_8 = GenBitsF32((u32) frame.slot_18);
  return;
}
