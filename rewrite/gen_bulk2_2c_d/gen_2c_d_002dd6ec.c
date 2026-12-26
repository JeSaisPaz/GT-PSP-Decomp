/* GT PSP EBOOT 0x002dd6ec - leaf helper */
#include "gen_bulk2_2c_d.h"
#include "../include/gt_fpu.h"

void gen_2c_d_002dd6ec(float value_f, s32 value2)
{
  u32 value = gt_fpu_bits(value_f);
  GenFrame_002dd6ec frame;
  u8 word;
  s32 offset;
  u32 result;
  u32 result2;
  gen_callee_002e7808();
  offset = (s32) ((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) frame.f_30);
  result = gen_callee_002da2b4(frame.f_30 + offset, 0);
  gen_callee_002e782c();
  word = value2 < (-0x80);
  if (0x80 < value2)
  {
    value2 = 0x80;
  }
  if (word)
  {
    value2 = -0x80;
  }
  result2 = gen_callee_002dbc5c(value2);
  gen_callee_002dcf64(gt_fpu_from_bits(value), frame.f_30 + offset, result, result2);
  return;
}
