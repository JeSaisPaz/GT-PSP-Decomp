/* GT PSP EBOOT 0x0011764c - leaf helper */
#include "b04_course_02.h"
Arg0Object_c76783 *gen_b04_course_02_0011764c(Arg0Object_c76783 *object, Arg1Object_a12185 *value2, Arg2Object_0e669a *object3)
{
  Frame_0011764c frame;
  FUN_d154_fix482d2a_000cf90c(object3->f32_4, 0, GT_LOAD_P(LocalView_b04_course_02_NestedView_0011764c_1, value2->ptr_8)->u32_61c, &frame.slot_f0, &frame.slot_e4, 6);
  FUN_1eba_0034a648(frame.slot_b0);
  frame.slot_40 = GenBitsF32((u32) frame.slot_f0);
  frame.slot_3c = frame.slot_ec;
  frame.slot_38 = frame.slot_e8;
  frame.slot_70 = 0x3f800000;
  frame.slot_5c = 0x3f800000;
  frame.slot_48 = 0x3f800000;
  frame.slot_34 = 0x3f800000;
  frame.slot_60 = 0;
  frame.slot_50 = 0;
  frame.slot_6c = 0;
  frame.slot_4c = 0;
  frame.slot_68 = 0;
  frame.slot_58 = 0;
  frame.slot_64 = 0;
  frame.slot_54 = 0;
  frame.slot_44 = 0;
  FUN_0034a9d4(frame.slot_b0, &frame.slot_70);
  FUN_650c_0034b3b0(gt_fpu_from_bits(frame.slot_e0), frame.slot_b0);
  FUN_650c_0034b2e4(gt_fpu_from_bits(frame.slot_e4), frame.slot_b0);
  FUN_650c_0034b47c(gt_fpu_from_bits(frame.slot_dc), frame.slot_b0);
  frame.slot_40 = object3->f32_0;
  frame.slot_70 = 0x3f800000;
  frame.slot_5c = 0x3f800000;
  frame.slot_48 = 0x3f800000;
  frame.slot_34 = 0x3f800000;
  frame.slot_60 = 0;
  frame.slot_50 = 0;
  frame.slot_6c = 0;
  frame.slot_4c = 0;
  frame.slot_3c = 0;
  frame.slot_68 = 0;
  frame.slot_58 = 0;
  frame.slot_38 = 0;
  frame.slot_64 = 0;
  frame.slot_54 = 0;
  frame.slot_44 = 0;
  FUN_0034a9d4(frame.slot_b0, &frame.slot_70);
  frame.slot_cc = 0x3f800000;
  frame.slot_d8 = 0;
  frame.slot_d4 = 0;
  frame.slot_d0 = 0;
  FUN_00346774(&frame.slot_c8, frame.slot_b0, &frame.slot_d8);
  object->f32_8 = GenBitsF32((u32) frame.slot_c0);
  object->f32_4 = GenBitsF32((u32) frame.slot_c4);
  object->f32_0 = GenBitsF32((u32) frame.slot_c8);
  return object;
}
