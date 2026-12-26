/* GT PSP EBOOT 0x002cdf9c - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002cdf9c(GenObj_2c_a_arg0_5102d8 *value, GenObj_2c_a_arg1_e29070 *value2, u32 value3, u8 value4)
{
  GenObj_2c_a_002cdf9c_tmp *entry;
  u32 word;
  entry = gen_callee_002d1ed8(value->f_29c, GT_LOAD_P(GenObj_2c_a_002cdf9c_tmp, value2->f_1c), value3);
  word = 1;
  if (entry == 0)
  {
    if (GT_LOAD_P(GenObj_2c_a_002cdf9c_tmp, value2->f_1c) != 0)
    {
      gen_callee_002d2398(value->f_29c, GT_LOAD_P(GenObj_2c_a_002cdf9c_tmp, value2->f_1c));
    }
    entry = gen_callee_002d2d8c(value->f_29c, value3);
    GT_STORE_P(value2->f_1c , entry);
    word = 0;
    if (entry != 0)
    {
      entry->f_23 = value4;
      word = 1;
      GT_STORE_P(entry->f_4 , value2);
    }
  }
  return word;
}
