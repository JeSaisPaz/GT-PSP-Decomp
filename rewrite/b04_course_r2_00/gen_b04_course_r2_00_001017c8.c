/* GT PSP EBOOT 0x001017c8 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001017c8(Arg0Object_8b3d66 *value, Arg1Object_1c782a *value2)
{
  Frame_001017c8 frame;
  s32 word;
  s32 data_word;
  float value_f;
  float scale_f;
  float ratio_f;
  s32 result;
  float factor_f;
  word = value2->s32_10;
  value->s32_28 = word;
  data_word = value2->s32_14;
  value->s32_2c = data_word;
  result = word / 2;
  value_f = value2->f32_20;
  ratio_f = value2->f32_1c;
  scale_f = value2->f32_18;
  FUN_00363c24(GenMulF(value2->f32_24, 0.017453292f), &frame.slot_30, frame.slot_2c);
  frame.slot_2c[0] = GenMulF(value_f, frame.slot_2c[0]);
  factor_f = GenMulF(value_f, frame.slot_30);
  value->f32_4 = frame.slot_2c[0];
  value->f32_10 = GenNegF(factor_f);
  value->f32_1c = GenAddF(GenAddF(GenMulF(frame.slot_2c[0], GenNegF(scale_f)), GenMulF(ratio_f, factor_f)), gt_fpu_cvt_s_w(result));
  value->f32_20 = GenAddF(GenSubF(GenMulF(factor_f, GenNegF(scale_f)), GenMulF(ratio_f, frame.slot_2c[0])), (float) (data_word / 2));
  value->u32_24 = 0;
  value->f32_8 = factor_f;
  value->f32_14 = frame.slot_2c[0];
  value->u32_c = 0;
  value->u32_18 = 0;
  return;
}
