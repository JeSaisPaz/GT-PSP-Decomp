/* GT PSP EBOOT 0x001c0990 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c0990(u32 value, Arg2Object_dcc0bc *object2, Arg2Object_dcc0bc *object3)
{
  Frame_001c0990 frame;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  (void) value;
  FUN_fix91937c_003511d0(0, 0, &frame.slot_60, &frame.slot_5c);
  FUN_00352a00(1);
  FUN_003527f4(frame.slot_58);
  FUN_00352a00(0);
  delta_f = object3->f32_4;
  scale_f = object3->f32_c;
  factor_f = object3->f32_0;
  ratio_f = object3->f32_8;
  weight_f = GenMulF(GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)), 0.5f), GenAddF(GenAddF(GenMulF(factor_f, frame.slot_58[0]), frame.slot_28), 1.0f));
  value_f = GenMulF(GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_5c)), 0.5f), GenSubF(1.0f, GenAddF(GenMulF(delta_f, frame.slot_44), frame.slot_24)));
  object2->f32_0 = weight_f;
  object2->f32_4 = value_f;
  object2->f32_c = GenSubF(GenMulF(GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_5c)), 0.5f), GenSubF(1.0f, GenAddF(frame.slot_24, GenMulF(GenAddF(delta_f, scale_f), frame.slot_44)))), value_f);
  object2->f32_8 = GenSubF(GenMulF(GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)), 0.5f), GenAddF(GenAddF(frame.slot_28, GenMulF(GenAddF(factor_f, ratio_f), frame.slot_58[0])), 1.0f)), weight_f);
  return;
}
