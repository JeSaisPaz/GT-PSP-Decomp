/* GT PSP EBOOT 0x0011ddac - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011ddac(Arg0Object_1bcf0b *value, u32 value2)
{
  Frame_0011ddac frame;
  FUN_0011daf0(&frame.slot_30, value, value2);
  value->f32_200 = GenBitsF32((u32) frame.slot_30);
  value->f32_204 = GenBitsF32((u32) frame.slot_2c);
  value->f32_208 = GenBitsF32((u32) frame.slot_28);
  value->f32_20c = GenBitsF32((u32) frame.slot_24);
  value->f32_214 = GenBitsF32((u32) frame.slot_1c);
  value->f32_210 = GenBitsF32((u32) frame.slot_20);
  value->u32_21c = frame.slot_14;
  value->f32_218 = GenBitsF32((u32) frame.slot_18);
  return;
}
