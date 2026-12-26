/* GT PSP EBOOT 0x002dba70 - leaf helper */
#include "gen_bulk2_2c_c.h"
#include "../include/gt_fpu.h"

void gen_2c_c_002dba70(float value_f, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8, u32 value9)
{
  u32 value = gt_fpu_bits(value_f);
  GenFrame_002dba70 frame;
  frame.f_1c = value3;
  frame.f_18 = value4;
  frame.f_14 = value5;
  frame.f_10 = value6;
  frame.f_c = value7;
  frame.f_8 = value8;
  frame.f_4 = value9;
  gen_callee_003333ec(frame.f_440, value2, &frame.f_1c);
  gen_callee_002db94c(gt_fpu_from_bits(value), frame.f_440, 0);
  return;
}
