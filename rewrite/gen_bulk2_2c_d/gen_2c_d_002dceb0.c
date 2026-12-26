/* GT PSP EBOOT 0x002dceb0 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002dceb0(float fvalue, GenObj_2c_d_arg1_bf0335 *value2, s32 value3, s32 value4)
{
  u8 word;
  u16 word2;
  word = value3 < (-0x1000);
  if (0x1000 < value3)
  {
    value3 = 0x1000;
  }
  word2 = (u16) value3;
  if (word)
  {
    word2 = 0xf000;
  }
  gen_callee_002e7808();
  if (0.0f < fvalue)
  {
    value2->f_30 = 0;
    value2->f_2c = word2;
    value2->f_34 = fvalue;
    value2->f_2e = value2->f_2a;
  }
  else
  {
    value2->f_2a = word2;
    value2->f_34_u32 = 0;
    value2->f_30 = 0;
    gen_callee_002d9f88(value2, 0);
  }
  if (value4 != 0)
  {
    value2->f_e9 = 1;
  }
  gen_callee_002e782c();
  return;
}
