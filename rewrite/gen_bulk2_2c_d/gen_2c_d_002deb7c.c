/* GT PSP EBOOT 0x002deb7c - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002deb7c(GenObj_2c_d_arg0_67f463 *value)
{
  u32 result;
  u32 word;
  u32 word2;
  u32 word3;
  s32 state;
  state = value->f_98;
  if ((-1) < state)
  {
    gen_callee_002e7808();
    word2 = value->f_c;
    result = gen_callee_002dfc58(state);
    word2 = word2 & 0xfffffebd;
    word = result & 0x142;
    if ((result & 4) != 0)
    {
      word = result & 0x100;
    }
    word3 = (word2 | word) | 0x20;
    if ((result & 2) == 0)
    {
      word3 = (word2 | (word & 0xfffffffd)) | 0x30;
    }
    value->f_c = word3;
    gen_callee_002e782c();
  }
  return;
}
