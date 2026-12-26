/* GT PSP EBOOT 0x000a8fd8 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

float r2_rem_000a8fd8_op(GenObj_rem_arg0_3fb5b4 *value, GenObj_rem_arg1_0e669a *object2, u32 value3, u32 value4, GenObj_rem_arg4_798c95 *value5)
{
  GenFrame_000a8fd8 frame;
  float fvalue;
  float fvalue2;
  void *handle;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  float fvalue11;
  float fvalue12;
  fvalue = gen_data_004d910c;
  handle = ((void *) value) + 0x3f0;
  fvalue9 = 1.0f;
  fvalue7 = -1.0f;
  gen_callee_00349080(frame.f_68, value4);
  gen_callee_00346d90(&frame.f_b0,gt_ptr_from_u32(value3), ((void *) (((void *) value) + (value->f_3cc * 0x28))) + 0x294);
  gen_callee_000a7868(&frame.f_a0, value3, handle);
  frame.f_c0 = frame.f_a0;
  frame.f_bc = frame.f_9c;
  gen_callee_00346560(value->f_48, &frame.f_c0);
  frame.f_b4 = value->f_40;
  frame.f_b8 = value->f_3c;
  gen_callee4_00346c30(&frame.f_b8, &frame.f_b8, &frame.f_c0);
  fvalue2 = frame.f_b8;
  fvalue8 = frame.f_b4;
  gen_callee_000a7868(&frame.f_98, value4, ((void *) (((void *) value5) + (value->f_3d0 * 0x28))) + 0x284);
  frame.f_d0 = frame.f_98;
  frame.f_cc = frame.f_94;
  gen_callee_00346560(value5->f_48, &frame.f_d0);
  frame.f_c8 = value5->f_3c;
  frame.f_c4 = value5->f_40;
  gen_callee4_00346c30(&frame.f_c8, &frame.f_c8, &frame.f_d0);
  frame.f_a4 = frame.f_c4;
  frame.f_a8 = frame.f_c8;
  fvalue5 = (float) gen_callee_00346bec(handle, ((void *) (((void *) value) + (value->f_3cc * 0x28))) + 0x294);
  fvalue3 = fvalue7 / value->f_430;
  gen_callee_000a7868(&frame.f_90, value3, handle);
  gen_callee2_00346d90(frame.f_88, frame.f_68, &frame.f_b0);
  fvalue6 = (float) gen_callee2_00346bec(((void *) (((void *) value5) + (value->f_3d0 * 0x28))) + 0x284, frame.f_88);
  fvalue4 = value5->f_430;
  gen_callee_000a7868(&frame.f_80, value4, ((void *) (((void *) value5) + (value->f_3d0 * 0x28))) + 0x284);
  frame.f_e0 = frame.f_90;
  frame.f_dc = frame.f_8c;
  gen_callee_00346560(fvalue5 * fvalue3, &frame.f_e0);
  frame.f_e8 = frame.f_80;
  frame.f_e4 = frame.f_7c;
  gen_callee_00346560(fvalue6 * (fvalue7 / fvalue4), &frame.f_e8);
  frame.f_d8 = frame.f_e0;
  frame.f_d4 = frame.f_dc;
  gen_callee2_00346c0c(&frame.f_d8, &frame.f_d8, &frame.f_e8);
  fvalue10 = fvalue9 / value->f_42c;
  fvalue4 = fvalue9 / value5->f_42c;
  frame.f_74 = frame.f_d4;
  frame.f_78 = frame.f_d8;
  fvalue11 = (float) gen_callee_00346bcc(&frame.f_78, &frame.f_b0);
  fvalue12 = (fvalue10 + fvalue4) + fvalue11;
  fvalue4 = 0.0f;
  frame.f_70 = fvalue2;
  frame.f_6c = fvalue8;
  gen_callee4_00346c30(&frame.f_70, &frame.f_70, &frame.f_a8);
  if (fvalue12 != 0.0f)
  {
    fvalue4 = (float) gen_callee2_00346bcc(&frame.f_70, &frame.f_b0);
    fvalue4 = ((-(fvalue + fvalue9)) * fvalue4) / fvalue12;
  }
  frame.f_f0 = frame.f_b0;
  frame.f_ec = frame.f_ac;
  gen_callee_00346560(fvalue4, &frame.f_f0);
  object2->f_4 = gt_fpu_from_bits(frame.f_ec);
  object2->f_0 = gt_fpu_from_bits(frame.f_f0);
  return fvalue4;
}
