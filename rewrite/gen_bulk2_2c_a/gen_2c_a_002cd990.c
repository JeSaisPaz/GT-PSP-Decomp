/* GT PSP EBOOT 0x002cd990 - leaf helper */
#include "gen_bulk2_2c_a.h"
#include "../include/gt_fpu.h"

void gen_2c_a_002cd990(float value_f, float value2_f, float value3_f, GenObj_2c_a_arg3_eb6779 *value4)
{
  u32 value = gt_fpu_bits(value_f);
  u32 value2 = gt_fpu_bits(value2_f);
  u32 value3 = gt_fpu_bits(value3_f);
  GenFrame_002cd990 frame;
  frame.f_14 = 0x3f800000;
  frame.f_50 = 0x3f800000;
  frame.f_3c = 0x3f800000;
  frame.f_28 = 0x3f800000;
  frame.f_40 = 0;
  frame.f_30 = 0;
  frame.f_4c = 0;
  frame.f_2c = 0;
  frame.f_48 = 0;
  frame.f_38 = 0;
  frame.f_44 = 0;
  frame.f_34 = 0;
  frame.f_24 = 0;
  frame.f_20 = value;
  frame.f_1c = value2;
  frame.f_18 = value3;
  gen_callee_0034a9d4((((void *) value4) + (value4->f_1c0 * 0x50)) + 0x80, &frame.f_50);
  gen_callee_0034a994(value4, ((void *) value4) + 0x40, (((void *) value4) + (value4->f_1c0 * 0x50)) + 0x80);
  return;
}
