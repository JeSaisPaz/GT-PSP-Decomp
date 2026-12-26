/* GT PSP EBOOT 0x002dd418 - leaf helper */
#include "gen_bulk2_2c_d.h"
#include "../include/gt_fpu.h"

void gen_2c_d_002dd418(float value_f, u32 value2, s32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8, u32 value9)
{
  u32 value = gt_fpu_bits(value_f);
  GenFrame_002dd418 frame;
  u8 word;
  u32 result;
  frame.f_18 = value4;
  frame.f_14 = value5;
  frame.f_10 = value6;
  frame.f_c = value7;
  frame.f_8 = value8;
  frame.f_4 = value9;
  gen_callee_003333ec(frame.f_440, value2, &frame.f_18);
  word = value3 < (-0x80);
  if (0x80 < value3)
  {
    value3 = 0x80;
  }
  if (word)
  {
    value3 = -0x80;
  }
  result = gen_callee_002dbc5c(value3);
  gen_callee_002dd280(gt_fpu_from_bits(value), frame.f_440, result);
  return;
}
