/* GT PSP EBOOT 0x003517b0 - leaf helper */
#include "gen_bulk2_33_d.h"
#include "../include/gt_fpu.h"

void gen_33_d_003517b0(float value_f, float value2_f, float value3_f, float value4_f)
{
  u32 value = gt_fpu_bits(value_f);
  u32 value2 = gt_fpu_bits(value2_f);
  u32 value3 = gt_fpu_bits(value3_f);
  u32 value4 = gt_fpu_bits(value4_f);
  GenFrame_003517b0 frame;
  frame.f_20 = value;
  frame.f_1c = value2;
  frame.f_18 = value3;
  frame.f_14 = value4;
  gen_callee_00356878(&frame.f_20, &frame.f_18);
  return;
}
