/* GT PSP EBOOT 0x0010a41c - leaf helper */
#include "b04_course_r2_00.h"
u32 gen_b04_course_r2_00_0010a41c(Arg0Object_b1d14e *value, void *value2, Arg2Object_c76783 *object3)
{
  Frame_0010a41c frame;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float *data_ptr;
  void *work_ptr;
  s32 state;
  FUN_002f43ac();
  FUN_00352a00(1);
  FUN_003527f4(frame.slot_b0);
  state = FUN_002ee924(value2);
  if (state == 0)
  {
    ratio_f = value->f32_4;
    scale_f = (float) FUN_00380a2c(GenBitsF32((u32) 0x3e9c88bb), value->f32_8);
    value_f = (float) FUN_5a76_00380a2c(gt_fpu_from_bits(frame.slot_9c), value->f32_8);
    FUN_002f0b4c(GenMulF(GenMulF(ratio_f, scale_f), value_f), value->f32_c, frame.slot_b0);
    FUN_003528dc(frame.slot_b0);
  }
  else
  {
    FUN_002f0b4c(value->f32_4, value->f32_c, frame.slot_b0);
    FUN_003528dc(frame.slot_b0);
  }
  FUN_00352a00(0);
  FUN_002f3df4(value->f32_20, value->f32_24, value->f32_28);
  FUN_002f3e0c(GenBitsF32((u32) 0x3f800000), GenBitsF32((u32) 0x3f800000), GenBitsF32((u32) 0x3f800000));
  FUN_0010a3a4(value->f32_30, value->f32_34, value->f32_38, 0);
  scale_f = 0.5f;
  if (object3 != 0)
  {
    scale_f = GenMulF(object3->f32_0, 0.5f);
  }
  data_ptr = FUN_0010a370(scale_f, frame.slot_100, ((void *) value) + 0x4c);
  scale_f = 0.5f;
  if (object3 != 0)
  {
    scale_f = GenMulF(object3->f32_4, 0.5f);
  }
  call_ptr = FUN_0010a370(scale_f, frame.slot_f0, ((void *) value) + 0x5c);
  aux_ptr = ((void *) value) + 0x6c;
  if (object3 != 0)
  {
    aux_ptr = FUN_fc71_0010a370(object3->f32_8, frame.slot_e0, aux_ptr);
  }
  FUN_00353ab8(0x65, 0, data_ptr);
  FUN_7adf_00353ab8(0x65, 1, call_ptr);
  FUN_7adf_00353ab8(0x65, 4, aux_ptr);
  FUN_00353ab8(0x65, 0xd, ((void *) value) + 0x3c);
  FUN_00353968(GenBitsF32((u32) 0x43340000), 0x65, 7);
  FUN_00353ab8(0x66, 0, data_ptr);
  FUN_7adf_00353ab8(0x66, 1, call_ptr);
  FUN_00353820(0x66, 4, 0);
  FUN_00353ab8(0x66, 0xd, ((void *) value) + 0x3c);
  FUN_00353968(GenBitsF32((u32) 0x43340000), 0x66, 7);
  FUN_00352a00(0);
  FUN_003527f4(frame.slot_70);
  frame.slot_d0 = frame.slot_68;
  frame.slot_c8 = frame.slot_48;
  frame.slot_cc = frame.slot_58;
  frame.slot_c4 = 0;
  FUN_00353820(0x67, 0, 0);
  FUN_00353820(0x67, 1, 0);
  FUN_7adf_00353ab8(0x67, 4, aux_ptr);
  FUN_00353ab8(0x67, 0xd, &frame.slot_d0);
  FUN_00353968(GenBitsF32((u32) 0x43340000), 0x67, 7);
  FUN_0034f71c(1, 0, 1, 2);
  FUN_00354874(0x65);
  FUN_00350fb8(0x66);
  FUN_00350fb8(0x67);
  FUN_00350fb8(0x68);
  frame.slot_c0 = value->f32_3dc;
  frame.slot_b8 = value->f32_3e4;
  frame.slot_bc = value->f32_3e0;
  frame.slot_b4 = 0x3f800000;
  FUN_00353780(0, &frame.slot_c0);
  FUN_00354874(100);
  work_ptr = GT_LOAD_P(void, value->voidptr_10);
  return FUN_0034eddc(gt_fpu_from_bits(gt_u32_from_ptr(work_ptr)), gt_fpu_from_bits(gt_u32_from_ptr(work_ptr)), gt_fpu_from_bits(gt_u32_from_ptr(work_ptr)), 1.0f);
}
