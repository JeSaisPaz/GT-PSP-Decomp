/* GT PSP EBOOT 0x002e9b60 - leaf helper */
#include "gen_bulk2_2c_e.h"

void fn_str_setvolume_002e9b60(u32 value, s32 value2, s32 value3)
{
  u8 word;
  u8 word2;
  GenObj_2c_e_002e9b60_tmp *entry;
  u16 word3;
  u16 word4;
  entry = gen_callee_002e9a20(value, gen_str_0048e358);
  if (entry != 0)
  {
    if ((entry->f_c & 0x80) != 0)
    {
      value3 = (value3 * 0x16a2) >> 0xc;
      value2 = (value2 * 0x16a2) >> 0xc;
    }
    word = value2 < (-0x1000);
    word2 = value3 < (-0x1000);
    if (0x1000 < value2)
    {
      value2 = 0x1000;
    }
    word3 = (u16) value2;
    if (0x1000 < value3)
    {
      value3 = 0x1000;
    }
    word4 = (u16) value3;
    if (word)
    {
      word3 = 0xf000;
    }
    if (word2)
    {
      word4 = 0xf000;
    }
    entry->f_42 = word4;
    entry->f_40 = word3;
  }
  return;
}
