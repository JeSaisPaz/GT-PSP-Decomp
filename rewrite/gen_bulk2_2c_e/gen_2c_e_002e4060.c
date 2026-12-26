/* GT PSP EBOOT 0x002e4060 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e4060(GenObj_2c_e_arg0_69365e *value, GenObj_2c_e_arg1_fdba3c *value2)
{
  GenObj_2c_e_002e4060_tmp *entry;
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  result4 = value2->f_14;
  state = value2->f_4;
  result3 = value2->f_8;
  result2 = value2->f_c;
  entry = 0;
  if ((-1) < GT_LOAD_P(GenObj_2c_e_002e4060_tmp, value->f_1c)->f_8)
  {
    entry = GT_LOAD_P(GenObj_2c_e_002e4060_tmp, value->f_1c);
  }
  result = value2->f_10;
  while (entry != 0)
  {
    if (entry->f_8 == state)
    {
      gen_callee_002e2bcc(((void *) entry) + 0x14, ((void *) entry) + 0x5c, result3, result2, result, result4);
      entry = GT_LOAD_P(GenObj_2c_e_002e4060_tmp, entry->f_4);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_2c_e_002e4060_tmp, entry->f_4);
    }
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
  }

  return;
}
