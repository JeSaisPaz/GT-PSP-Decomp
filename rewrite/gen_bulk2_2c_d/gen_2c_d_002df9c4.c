/* GT PSP EBOOT 0x002df9c4 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002df9c4(GenObj_2c_d_arg0_22ef22 *value, GenObj_2c_d_arg1_a0a6e3 *value2)
{
  GenFrame_002df9c4 frame;
  GenObj_2c_d_002df9c4_tmp *entry;
  s32 state;
  u32 word;
  word = value2->f_8;
  entry = 0;
  if ((-1) < GT_LOAD_P(GenObj_2c_d_002df9c4_tmp, value->f_18)->f_8)
  {
    entry = GT_LOAD_P(GenObj_2c_d_002df9c4_tmp, value->f_18);
  }
  state = value2->f_4;
  while (entry != 0)
  {
    if (entry->f_8 == state)
    {
      frame.f_60 = 8;
      frame.f_5c = word;
      gen_callee_002e45e8((s32) entry->f_1a, &frame.f_60);
      entry->f_55 = 1;
    }
    entry = GT_LOAD_P(GenObj_2c_d_002df9c4_tmp, entry->f_4);
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
  }

  return;
}
