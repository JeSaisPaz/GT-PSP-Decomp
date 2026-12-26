/* GT PSP EBOOT 0x002dc06c - leaf helper */
#include "gen_bulk2_2c_c.h"

void fn_str_setvolume_002dc06c(u32 value, s32 value2, s32 value3)
{
  u8 word;
  u8 word2;
  GenObj_2c_c_002dc06c_tmp *entry;
  entry = gen_callee_002d9cd4(value, gen_str_0048d14c);
  word = value2 < (-0x1000);
  word2 = value3 < (-0x1000);
  if (0x1000 < value2)
  {
    value2 = 0x1000;
  }
  if (0x1000 < value3)
  {
    value3 = 0x1000;
  }
  if (entry != 0)
  {
    if (word)
    {
      value2 = -0x1000;
    }
    if (word2)
    {
      value3 = -0x1000;
    }
    if (entry->f_24 == value2)
    {
      if (entry->f_26 == value3)
      {
        return;
      }
      entry->f_24 = (s16) value2;
    }
    else
    {
      entry->f_24 = (s16) value2;
    }
    entry->f_26 = (s16) value3;
    gen_callee_002d9f88(entry, 1);
  }
  return;
}
