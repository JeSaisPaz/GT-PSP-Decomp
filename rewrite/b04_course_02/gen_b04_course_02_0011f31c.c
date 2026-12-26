/* GT PSP EBOOT 0x0011f31c - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011f31c(Arg0Object_e45825 *value, void *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  Frame_0011f31c frame;
  s32 offset;
  float *aux_ptr;
  s32 delta;
  LocalView_b04_course_02_0011f31c_ptr *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  delta = 0;
  time_f = 0.5f;
  weight_f = 0.0f;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_02_0011f31c_ptr, value->ptr_8)->voidptr_244);
  GT_STORE_P(frame.slot_60 , ((void *) value) + 0x48);
  GT_LOAD_FN(Vcall_0011f31c_1, GT_LOAD_P(Vtable_0011f31c_ptr, object_ptr->ptr_0)->ptr_24)(frame.slot_100, object_ptr, gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), value6, fvalue7);
  value_f = (float) GT_LOAD_FN(Vcall_0011f31c_2, GT_LOAD_P(Vtable_0011f31c_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr);
  ratio_f = gen_data_004ef690;
  frame.slot_b4 = gen_data_004d9d44;
  frame.slot_b0 = gen_data_004d9d48;
  frame.slot_ac = gen_data_004d9d4c;
  frame.slot_b8 = gt_fpu_bits(gen_data_004ef670);
  frame.slot_c0 = gt_fpu_bits(gen_data_004ef668);
  frame.slot_bc = gt_fpu_bits(gen_data_004ef66c);
  rate_f = gen_data_004ef680;
  FUN_ba9e_00122488(GT_LOAD_P(void, frame.slot_60), &frame.slot_c0, 0);
  frame.slot_120 = frame.slot_100[0];
  frame.slot_11c = frame.slot_100[1];
  frame.slot_118 = frame.slot_100[2];
  frame.slot_114 = frame.slot_100[3];
  FUN_50e3_003468d4(&frame.slot_120, &frame.slot_120, &value->f32_c);
  frame.slot_110 = frame.slot_120;
  frame.slot_10c = frame.slot_11c;
  frame.slot_108 = frame.slot_118;
  frame.slot_104 = frame.slot_114;
  FUN_003466d4(gen_fdata_004d9d68, &frame.slot_110);
  frame.slot_e0[0] = frame.slot_110;
  frame.slot_e0[1] = (float) frame.slot_10c;
  frame.slot_e0[2] = (float) frame.slot_108;
  frame.slot_e0[3] = (float) frame.slot_104;
  offset = 0;
  do
  {
    delta_f = *((float *) (((u8 *) frame.slot_100) + offset));
    aux_ptr = (float *) (((u8 *) frame.slot_f0) + offset);
    scale_f = GenDivF(delta_f, 9.81f);
    delta = delta + 1;
    *aux_ptr = scale_f;
    scale_f = (float) FUN_00363418(GenAddF(GenAbsF(scale_f), 1.0f));
    *aux_ptr = scale_f;
    if (delta_f < weight_f)
    {
      *aux_ptr = GenNegF(scale_f);
    }
    delta_f = *((float *) (((u8 *) frame.slot_e0) + offset));
    scale_f = (float) FUN_00363418(GenAddF(GenMulF(GenAbsF(delta_f), time_f), 1.0f));
    *((float *) (((u8 *) frame.slot_d0) + offset)) = scale_f;
    if (delta_f < weight_f)
    {
      *((float *) (((u8 *) frame.slot_d0) + offset)) = GenNegF(scale_f);
    }
    offset = delta * 4;
  }
  while (delta != 3);
  if (weight_f <= frame.slot_f0[2])
  {
    frame.slot_f0[2] = GenMulF(frame.slot_f0[2], 0.034906585f);
  }
  else
  {
    frame.slot_f0[2] = GenMulF(frame.slot_f0[2], 0.05235988f);
  }
  weight_f = (float) FUN_0012290c(frame.slot_f0[2], ((void *) value) + 0x1c);
  ratio_f = (float) FUN_0012290c(GenMulF(frame.slot_f0[0], GenMulF(ratio_f, 0.017453292f)), GT_LOAD_P(void, frame.slot_60));
  time_f = GenMulF(frame.slot_d0[0], -0.001f);
  scale_f = GenMulF(frame.slot_d0[1], 0.001f);
  if (100.0f < value_f)
  {
    delta_f = GenDivF(value_f, 100.0f);
    if (0.0f <= delta_f)
    {
      if (delta_f <= 4.0f)
      {
        scale_f = GenMulF(scale_f, delta_f);
        goto label_1;
      }
      delta_f = 4.0f;
    }
    else
    {
      delta_f = 0.0f;
    }
    scale_f = GenMulF(scale_f, delta_f);
  }
  label_1:
  delta_f = (float) FUN_0012290c(GenMulF(frame.slot_d0[2], 0.008726646f), ((void *) value) + 0x74);

  weight_f = GenAddF(weight_f, delta_f);
  if (value_f < 5.0f)
  {
    value_f = GenMulF(GenDivF(value_f, 5.0f), GenDivF(value_f, 5.0f));
    scale_f = GenMulF(scale_f, value_f);
    ratio_f = GenMulF(ratio_f, value_f);
    weight_f = GenMulF(weight_f, value_f);
    time_f = GenMulF(time_f, value_f);
  }
  GT_LOAD_FN(Vcall_0011f31c_1, GT_LOAD_P(Vtable_0011f31c_ptr, object_ptr->ptr_0)->ptr_24)(&frame.slot_130, object_ptr, 0, 0, 0, 0, 0.0f);
  value->f32_10 = GenBitsF32((u32) frame.slot_12c);
  value->f32_14 = GenBitsF32((u32) frame.slot_128);
  value->f32_18 = GenBitsF32((u32) frame.slot_124);
  value->f32_c = GenBitsF32((u32) frame.slot_130);
  factor_f = FUN_0012290c(time_f, ((void *) value) + 0xa0);
  frame.slot_6c = (float) FUN_0012290c(scale_f, ((void *) value) + 0xcc);
  frame.slot_a0 = 0x3f800000;
  frame.slot_8c = 0x3f800000;
  frame.slot_78 = 0x3f800000;
  frame.slot_64 = 0x3f800000;
  frame.slot_90 = 0;
  frame.slot_80 = 0;
  frame.slot_9c = 0;
  frame.slot_7c = 0;
  frame.slot_98 = 0;
  frame.slot_88 = 0;
  frame.slot_68 = 0;
  frame.slot_94 = 0;
  frame.slot_84 = 0;
  frame.slot_74 = 0;
  frame.slot_70 = factor_f;
  FUN_0034a9d4(value2, &frame.slot_a0);
  frame.slot_6c = GenNegF(rate_f);
  frame.slot_68 = 0x3d75c28f;
  frame.slot_a0 = 0x3f800000;
  frame.slot_8c = 0x3f800000;
  frame.slot_78 = 0x3f800000;
  frame.slot_64 = 0x3f800000;
  frame.slot_90 = 0;
  frame.slot_80 = 0;
  frame.slot_70 = GenBitsF32((u32) 0);
  frame.slot_9c = 0;
  frame.slot_7c = 0;
  frame.slot_98 = 0;
  frame.slot_88 = 0;
  frame.slot_94 = 0;
  frame.slot_84 = 0;
  frame.slot_74 = 0;
  FUN_0034a9d4(value2, &frame.slot_a0);
  FUN_3dfe_0034b47c(ratio_f, value2);
  FUN_0034b2e4(weight_f, value2);
  frame.slot_64 = 0x3f800000;
  frame.slot_a0 = 0x3f800000;
  frame.slot_8c = 0x3f800000;
  frame.slot_78 = 0x3f800000;
  frame.slot_68 = 0xbd75c28f;
  frame.slot_90 = 0;
  frame.slot_80 = 0;
  frame.slot_70 = GenBitsF32((u32) 0);
  frame.slot_9c = 0;
  frame.slot_7c = 0;
  frame.slot_98 = 0;
  frame.slot_88 = 0;
  frame.slot_94 = 0;
  frame.slot_84 = 0;
  frame.slot_74 = 0;
  frame.slot_6c = rate_f;
  FUN_0034a9d4(value2, &frame.slot_a0);
  return;
}
