/* GT PSP EBOOT 0x0006e6b8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006e6b8(float fvalue, s32 value2, GenObj_front_06_arg2_c76783 *object3, GenObj_front_06_arg3_5f8e73 *object4)
{
  GenFrame_0006e6b8 frame;
  frame.f_c8 = GenNegF(fvalue);
  value2 = value2 + 0xc;
  frame.f_c4 = 0x3f800000;
  frame.f_bc = 0x3f800000;
  frame.f_d0 = 0;
  frame.f_cc = 0;
  frame.f_c0 = 0;
  frame.f_b8 = 0;
  frame.f_b4 = 0;
  gen_callee_ca6122_0034a648(frame.f_b0);
  frame.f_40 = object3->f_0;
  frame.f_3c = object3->f_4;
  frame.f_38 = object3->f_8;
  frame.f_34 = 0x3f800000;
  frame.f_70 = 0x3f800000;
  frame.f_5c = 0x3f800000;
  frame.f_48 = 0x3f800000;
  frame.f_60 = 0;
  frame.f_50 = 0;
  frame.f_6c = 0;
  frame.f_4c = 0;
  frame.f_68 = 0;
  frame.f_58 = 0;
  frame.f_64 = 0;
  frame.f_54 = 0;
  frame.f_44 = 0;
  gen_callee_a134fa_0034a9d4(frame.f_b0, &frame.f_70);
  gen_callee_8ddfad_0034b3b0(gt_fpu_from_bits(object4->f_4), frame.f_b0);
  gen_callee_a2c7af_0034b2e4(gt_fpu_from_bits(object4->f_0), frame.f_b0);
  gen_callee_67d054_0034b47c(gt_fpu_from_bits(object4->f_8), frame.f_b0);
  gen_callee_75c719_00346774(&frame.f_d0, frame.f_b0, &frame.f_d0);
  gen_callee_ca6122_0034a648(frame.f_b0);
  gen_callee_8ddfad_0034b3b0(gt_fpu_from_bits(object4->f_4), frame.f_b0);
  gen_callee_a2c7af_0034b2e4(gt_fpu_from_bits(object4->f_0), frame.f_b0);
  gen_callee_67d054_0034b47c(gt_fpu_from_bits(object4->f_8), frame.f_b0);
  gen_callee_75c719_00346774(&frame.f_c0, frame.f_b0, &frame.f_c0);
  gen_callee_733287_002f03b4(value2, object3);
  gen_callee_46f288_002f03d0(value2, &frame.f_d0);
  gen_callee_a7dbdc_002f03ec(value2, &frame.f_c0);
  return;
}
