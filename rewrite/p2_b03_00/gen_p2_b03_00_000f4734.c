/* GT PSP EBOOT 0x000f4734 - leaf helper */
#include "p2_b03_00.h"
float gen_p2_b03_00_000f4734(u32 value, Arg1Object_dcc0bc *object2, Arg2Object_e7cf23 *value3)
{
  Frame_000f4734 frame;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  FUN_70d5_003567a8(&frame.slot_20, value);
  scale_f = (float) FUN_000f37ac(gt_fpu_from_bits(frame.slot_18), GenBitsF32((u32) 0x3a83126f));
  delta_f = GenNegF(scale_f);
  object2->f32_0 = GenDivF(GenNegF(GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_20, value3->f32_c0), GenMulF(frame.slot_1c, value3->f32_c4)), GenMulF(scale_f, value3->f32_c8)), GenMulF(delta_f, value3->f32_cc))), scale_f);
  ratio_f = value3->f32_d0;
  weight_f = value3->f32_d4;
  value_f = value3->f32_d8;
  factor_f = value3->f32_dc;
  object2->f32_c = delta_f;
  object2->f32_8 = scale_f;
  object2->f32_4 = GenDivF(GenNegF(GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_20, ratio_f), GenMulF(frame.slot_1c, weight_f)), GenMulF(scale_f, value_f)), GenMulF(delta_f, factor_f))), scale_f);
  return scale_f;
}
