/* GT PSP EBOOT 0x0011dca0 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011dca0(Arg0Object_33a9a7 *value, u32 value2)
{
  Frame_0011dca0 frame;
  FUN_0011daf0(&frame.slot_30, value, value2);
  value->f32_220 = GenBitsF32((u32) frame.slot_30);
  value->f32_224 = GenBitsF32((u32) frame.slot_2c);
  value->f32_228 = GenBitsF32((u32) frame.slot_28);
  value->f32_22c = GenBitsF32((u32) frame.slot_24);
  value->f32_234 = GenBitsF32((u32) frame.slot_1c);
  value->f32_230 = GenBitsF32((u32) frame.slot_20);
  value->u32_23c = frame.slot_14;
  value->f32_238 = GenBitsF32((u32) frame.slot_18);
  return;
}
