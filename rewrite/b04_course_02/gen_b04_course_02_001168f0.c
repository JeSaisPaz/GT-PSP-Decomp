/* GT PSP EBOOT 0x001168f0 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_001168f0(Arg0Object_80d1cd *value, Arg1Object_e8bc05 *value2, Arg2Object_f59df0 *value3)
{
  Frame_001168f0 frame;
  float value_f;
  FUN_000cf90c(value->f32_c, 0, GT_LOAD_P(u32, value3->ptr_61c), &frame.slot_30, &frame.slot_24, 6);
  value2->f32_40 = GenBitsF32((u32) frame.slot_30);
  value2->f32_48 = GenBitsF32((u32) frame.slot_28);
  value2->f32_44 = GenBitsF32((u32) frame.slot_2c);
  value2->f32_50 = GenBitsF32((u32) frame.slot_24);
  value2->f32_58 = GenBitsF32((u32) frame.slot_1c);
  value2->f32_54 = GenBitsF32((u32) frame.slot_20);
  value_f = FUN_4636_000cebc8(value->f32_c, GT_LOAD_P(u32, value3->ptr_61c));
  value->f32_c = value_f;
  return;
}
