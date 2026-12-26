/* GT PSP EBOOT 0x002cd740 - leaf helper */
#include "gen_bulk2_2c_a.h"
#include "../include/gt_fpu.h"

void gen_2c_a_002cd740(float value_f, float value2_f, float value3_f, GenObj_2c_a_arg3_eb6779 *value4)
{
  u32 value = gt_fpu_bits(value_f);
  u32 value2 = gt_fpu_bits(value2_f);
  u32 value3 = gt_fpu_bits(value3_f);
  GenFrame_002cd740 frame;
  void *handle;
  value4 = (((void *) value4) + (value4->f_1c0 * 0x50)) + 0x80;
  handle = ((void *) value4) + 0x40;
  frame.f_18 = 0;
  frame.f_24 = value;
  frame.f_20 = value2;
  frame.f_1c = value3;
  gen_callee2_00346774(&frame.f_24, value4, &frame.f_24);
  frame.f_30 = frame.f_24;
  frame.f_2c = frame.f_20;
  frame.f_28 = frame.f_1c;
  gen_callee_00346a34(handle, handle, &frame.f_30);
  return;
}
