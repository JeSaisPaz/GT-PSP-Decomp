/* GT PSP EBOOT 0x000f3558 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f3558(float fvalue, u32 value2, Arg2Object_dcc0bc *object3, Arg3Object_ca01b5 *object4, Arg4Object_170b74 *value5)
{
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  (void) value2;
  value_f = 0.0f;
  if (0.1f <= object3->f32_4)
  {
    value_f = (float) fn_str_hbinaryreader_00363720(GenDivF(object3->f32_4, value5->f32_1c), gt_fpu_from_bits(value5->u32_14));
    value_f = GenMulF(value5->f32_18, value_f);
  }
  scale_f = GenMulF(value_f, value5->f32_28);
  value_f = GenMulF(value_f, value5->f32_24);
  ratio_f = object4->f32_4;
  object4->f32_4 = GenMulF(ratio_f, 0.15f);
  factor_f = GenAddF(scale_f, GenMulF(GenSubF(object4->f32_8, scale_f), 0.15f));
  value_f = GenAddF(value_f, GenMulF(GenSubF(object4->f32_0, value_f), 0.15f));
  object4->f32_8 = factor_f;
  object4->f32_0 = value_f;
  object3->f32_c = 1.0f;
  object3->f32_0 = GenAddF(object3->f32_0, GenMulF(value_f, fvalue));
  object3->f32_4 = GenAddF(object3->f32_4, GenMulF(GenMulF(ratio_f, 0.15f), fvalue));
  object3->f32_8 = GenAddF(object3->f32_8, GenMulF(factor_f, fvalue));
  return;
}
