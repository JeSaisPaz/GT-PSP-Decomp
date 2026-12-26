/* GT PSP EBOOT 0x002db880 - leaf helper */
#include "gen_bulk2_2c_c.h"
#include "../include/gt_fpu.h"

void gen_2c_c_002db880(float value_f, u32 value2, u32 value3)
{
  GenFrame_002db880 frame;
  s32 offset;
  u32 result;
  gen_callee_002e7808();
  offset = (s32) ((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) frame.f_30);
  result = gen_callee_002da328(frame.f_30 + offset, value2, 1);
  gen_callee_002e782c();
  gen_callee_002db794(value_f, frame.f_30 + offset, result, value3);
  return;
}
