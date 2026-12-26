/* GT PSP EBOOT 0x0007ee34 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007ee34(GenObj_front_06_arg0_55b4bb *object, u32 value2, GenObj_front_06_arg2_dcc0bc *object3)
{
  GenFrame_0007ee34 frame;
  u32 word;
  float fvalue;
  u32 word2;
  u32 word3;
  float fvalue2;
  float fvalue3;
  (void) value2;
  frame.f_4c = object3->f_4;
  frame.f_70 = 0x3f800000;
  frame.f_3c = GenDivF(GenNegF(object3->f_c), frame.f_4c);
  frame.f_6c = GenDivF(GenNegF(object3->f_0), frame.f_4c);
  frame.f_4c = GenDivF(GenNegF(object3->f_8), frame.f_4c);
  frame.f_48 = 0x3f800000;
  frame.f_34 = 0x3f800000;
  frame.f_60 = 0;
  frame.f_50 = 0;
  frame.f_40 = 0;
  frame.f_5c = 0;
  frame.f_68 = 0;
  frame.f_58 = 0;
  frame.f_38 = 0;
  frame.f_64 = 0;
  frame.f_54 = 0;
  frame.f_44 = 0;
  gen_callee_44eb06_0034a9d4(&frame.f_70, gt_ptr_from_u32(value2));
  word3 = frame.f_34;
  word2 = frame.f_38;
  fvalue = frame.f_3c;
  word = frame.f_40;
  frame.f_b0 = object3->f_0;
  frame.f_ac = object3->f_4;
  frame.f_a8 = object3->f_8;
  frame.f_a4 = 0;
  fvalue2 = (float) gen_callee_8143cb_00346744(&frame.f_b0);
  gen_callee_43ea9b_003466a0(GenDivF(1.0f, GenSqrtF(fvalue2)), &frame.f_b0);
  frame.f_a0 = frame.f_50;
  frame.f_9c = frame.f_4c;
  frame.f_98 = frame.f_48;
  frame.f_94 = frame.f_44;
  fvalue3 = (float) gen_callee_a7fe58_00346744(&frame.f_a0);
  gen_callee_35b771_003466a0(GenDivF(1.0f, GenSqrtF(fvalue3)), &frame.f_a0);
  gen_callee_74b29b_0034682c(&frame.f_80, &frame.f_b0, &frame.f_a0);
  object->f_4 = GenBitsF32((u32) frame.f_7c);
  object->f_0 = GenBitsF32((u32) frame.f_80);
  object->f_3c = GenBitsF32((u32) word3);
  object->f_8 = GenBitsF32((u32) frame.f_78);
  object->f_10 = frame.f_b0;
  object->f_14 = frame.f_ac;
  object->f_18 = frame.f_a8;
  object->f_1c = GenBitsF32((u32) frame.f_a4);
  object->f_20 = GenBitsF32((u32) frame.f_a0);
  object->f_24 = frame.f_9c;
  object->f_28 = GenBitsF32((u32) frame.f_98);
  object->f_2c = GenBitsF32((u32) frame.f_94);
  object->f_30 = GenBitsF32((u32) word);
  object->f_34 = fvalue;
  object->f_38 = GenBitsF32((u32) word2);
  object->f_c = 0;
  return;
}
