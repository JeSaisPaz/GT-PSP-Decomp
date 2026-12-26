/* GT PSP EBOOT 0x003303d0 - leaf helper */
#include "gen_bulk2_2c_s.h"

u64 gen_2c_s_003303d0(void)
{
  GenFrame_003303d0 frame;
  s64 word;
  s32 state;
  u32 word2;
  s32 word3;
  state = gen_callee_0033033c(frame.f_20);
  word2 = 0xffffffff;
  word3 = -1;
  if ((-1) < state)
  {
    word = ((((u64) frame.f_18) * ((u64) frame.f_14)) & 0xffffffff) * ((u64) frame.f_1c);
    word2 = (u32) word;
    word3 = ((s32) (((u64) word) >> 0x20)) + (frame.f_1c * ((s32) ((((u64) frame.f_18) * ((u64) frame.f_14)) >> 0x20)));
  }
  return (((u64) word3) << 32) | ((u32) word2);
}
