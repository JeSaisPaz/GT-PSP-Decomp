/* GT PSP EBOOT 0x001671f0 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001671f0(Arg0Object_6adaee *value, Arg1Object_0e669a *object2)
{
  Frame_001671f0 frame;
  float value_f;
  FUN_b940_0016635c(value, 0, 0, &frame.slot_20, frame.slot_1c);
  value->f32_bc = GenMulF(object2->f32_0, frame.slot_20);
  value_f = object2->f32_4;
  value->u32_e0 = value->u32_e0 | 0x100000;
  value->f32_c0 = GenMulF(value_f, frame.slot_1c[0]);
  return;
}
