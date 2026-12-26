/* GT PSP EBOOT 0x001018d8 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001018d8(Arg0Object_95db47 *value, Arg1Object_dcc0bc *object2, Arg2Object_49bf41 *object3)
{
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  scale_f = GenDivF(object2->f32_8, gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_28)));
  value_f = GenDivF(object2->f32_c, gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_2c)));
  object3->f32_0 = GenMulF(scale_f, value->f32_4);
  object3->f32_c = GenMulF(scale_f, value->f32_10);
  object3->f32_18 = GenAddF(value->f32_1c, object2->f32_0);
  object3->f32_4 = GenMulF(value_f, value->f32_8);
  object3->f32_10 = GenMulF(value_f, value->f32_14);
  ratio_f = value->f32_20;
  factor_f = object2->f32_4;
  object3->f32_20 = 1.0f;
  object3->f32_8 = 1.0f;
  object3->f32_1c = GenAddF(ratio_f, factor_f);
  object3->f32_14 = 1.0f;
  return;
}
