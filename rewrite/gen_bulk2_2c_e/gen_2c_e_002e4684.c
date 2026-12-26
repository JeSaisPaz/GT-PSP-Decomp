/* GT PSP EBOOT 0x002e4684 - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 gen_2c_e_002e4684(u32 value, s32 value2)
{
  GenObj_2c_e_002e4684_tmp *entry;
  u32 word;
  entry = gen_callee_002e255c(value, 0);
  word = 0xffffffff;
  if (entry != 0)
  {
    entry = GT_LOAD_P(GenObj_2c_e_002e4684_tmp, entry->f_1c);
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
    while (entry != 0)
    {
      if (entry->f_8 == value2)
      {
        return 3;
      }
      entry = GT_LOAD_P(GenObj_2c_e_002e4684_tmp, entry->f_4);
      if (entry->f_8 < 0)
      {
        entry = 0;
      }
    }

    word = 0;
  }
  return word;
}
