/* GT PSP EBOOT 0x002d9f88 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002d9f88(GenObj_2c_c_arg0_c2d4cd *value, s32 value2)
{
  s16 word;
  u16 word2;
  s32 word3;
  s32 state;
  s32 state2;
  word3 = (((s32) value->f_2a) * ((s32) value->f_28)) >> 7;
  state = (((((value->f_26 * gen_data_0053c6a4) >> 0xc) * gen_arru8_0053c6ac[value->f_20 * 2]) >> 0xc) * word3) >> 0xc;
  state2 = (((((value->f_24 * gen_data_0053c6a0) >> 0xc) * gen_arru8_0053c6a8[value->f_20 * 2]) >> 0xc) * word3) >> 0xc;
  if (value2 != 0)
  {
    gen_callee_002d4cb0(&value->f_3c, 2, state2);
    gen_callee_002d4cb0(&value->f_3c, 3, state);
    return;
  }
  if ((((s32) value->f_3e) << 0x1d) < 0)
  {
    if (value->f_40 == state2)
    {
      word = value->f_3e;
      goto label_1;
    }
    word2 = ((s16) value->f_3c);
  }
  else
  {
    word2 = ((s16) value->f_3c);
  }
  value->f_40 = (s16) state2;
  value->f_3c = word2 | 4;
  value->f_3e_u16 = value->f_3e_u16 | 4;
  word = value->f_3e;
  label_1:
  if ((((s32) word) << 0x1c) < 0)
  {
    if (value->f_42 == state)
    {
      return;
    }
    word2 = ((s16) value->f_3c);
  }
  else
  {
    word2 = ((s16) value->f_3c);
  }

  value->f_42 = (s16) state;
  value->f_3c = word2 | 8;
  value->f_3e_u16 = value->f_3e_u16 | 8;
  return;
}
