/* GT PSP EBOOT 0x002dd280 - leaf helper */
#include "gen_bulk2_2c_d.h"
#include "../include/gt_fpu.h"

void gen_2c_d_002dd280(float value_f, u32 value2, s32 value3)
{
  u32 value = gt_fpu_bits(value_f);
  GenFrame_002dd280 frame;
  u8 word;
  s32 offset;
  u32 result;
  u32 result2;
  gen_callee_002e7808();
  offset = (s32) ((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) frame.f_40);
  result = gen_callee_002da3a8(frame.f_40 + offset, value2, 0);
  gen_callee_002e782c();
  word = value3 < (-0x80);
  if (0x80 < value3)
  {
    value3 = 0x80;
  }
  if (word)
  {
    value3 = -0x80;
  }
  result2 = gen_callee_002dbc5c(value3);
  gen_callee_002dcf64(gt_fpu_from_bits(value), frame.f_40 + offset, result, result2);
  return;
}
