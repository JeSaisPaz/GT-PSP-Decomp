/* GT PSP EBOOT 0x002de8e0 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002de8e0(GenObj_2c_d_arg0_67f463 *value)
{
  u32 result;
  u32 word;
  u32 word2;
  s32 state;
  state = value->f_98;
  if ((-1) < state)
  {
    gen_callee_002e7808();
    word = value->f_c;
    result = gen_callee_002e4658(state);
    word2 = ((word & 0xfffffe9f) | (result & 0x160)) | 2;
    if ((result & 0x40) == 0)
    {
      word2 = (word & 0xfffffe9d) | (result & 0x160);
    }
    if ((result & 4) != 0)
    {
      word2 = word2 & 0xffffffbd;
    }
    if ((result & 2) == 0)
    {
      word2 = (word2 & 0xfffffffd) | 0x10;
    }
    value->f_c = word2;
    gen_callee_002e782c();
  }
  return;
}
