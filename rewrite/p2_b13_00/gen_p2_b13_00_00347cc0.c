/* GT PSP EBOOT 0x00347cc0 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_00347cc0(float fvalue, Arg1Object_dcc0bc *object2, Arg2Object_c76783 *object3)
{
  Frame_00347cc0 frame;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  FUN_003458ac(GenMulF(fvalue, 0.5f), &frame.slot_30, &frame.slot_2c);
  time_f = object3->f32_0;
  weight_f = object3->f32_8;
  factor_f = GenNegF(object2->f32_0);
  delta_f = object3->f32_4;
  ratio_f = object2->f32_c;
  scale_f = object2->f32_4;
  value_f = object2->f32_8;
  frame.slot_20 = GenAddF(GenAddF(GenMulF(factor_f, delta_f), GenMulF(scale_f, time_f)), GenMulF(ratio_f, weight_f));
  frame.slot_28 = GenAddF(GenSubF(GenMulF(ratio_f, time_f), GenMulF(scale_f, weight_f)), GenMulF(value_f, delta_f));
  frame.slot_1c = GenSubF(GenSubF(GenMulF(factor_f, time_f), GenMulF(scale_f, delta_f)), GenMulF(value_f, weight_f));
  frame.slot_24 = GenSubF(GenAddF(GenMulF(ratio_f, delta_f), GenMulF(object2->f32_0, weight_f)), GenMulF(value_f, time_f));
  FUN_003466a0(gt_fpu_from_bits(frame.slot_30), &frame.slot_28);
  FUN_650c_003466a0(gt_fpu_from_bits(frame.slot_2c), object2);
  FUN_00346890(object2, object2, &frame.slot_28);
  return;
}
