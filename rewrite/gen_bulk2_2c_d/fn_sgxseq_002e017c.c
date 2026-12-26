/* GT PSP EBOOT 0x002e017c - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 fn_sgxseq_002e017c(GenObj_2c_d_arg0_68aedb *value, s32 value2, u32 value3)
{
  u32 word;
  if (value2 == (-1))
  {
    word = 1;
    value->f_55 = 1;
  }
  else
  {
    word = 1;
    if (value2 == (-2))
    {
      value->f_48_u32 = value3;
      value->f_4c = 0;
    }
    else
      if ((value2 < 0) || ((value->f_44 + (-1)) < value2))
    {
      if ((gen_data_004dbb3c & 1) == 0)
      {
        word = 1;
      }
      else
      {
        gen_callee_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d45c, 0x484, gen_str_0048d538, value2);
        word = 1;
      }
    }
    else
    {
      word = 0;
      value->f_48 = value->f_40 + value2;
    }
  }
  return word;
}
