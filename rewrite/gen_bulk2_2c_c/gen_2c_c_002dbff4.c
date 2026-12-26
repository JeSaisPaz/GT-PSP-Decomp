/* GT PSP EBOOT 0x002dbff4 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002dbff4(u32 value)
{
  GenFrame_002dbff4 frame;
  s32 offset;
  u32 result;
  gen_callee_002e7808();
  offset = (s32) ((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) frame.f_20);
  result = gen_callee_002da2b4(frame.f_20 + offset, 0);
  gen_callee_002e782c();
  gen_callee_002dbd8c(frame.f_20 + offset, result, value);
  return;
}
