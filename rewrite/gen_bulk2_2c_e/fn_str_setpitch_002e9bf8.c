/* GT PSP EBOOT 0x002e9bf8 - leaf helper */
#include "gen_bulk2_2c_e.h"

void fn_str_setpitch_002e9bf8(u32 value, s32 value2)
{
  u8 word;
  u16 word2;
  GenObj_2c_e_002e9bf8_tmp *entry;
  entry = gen_callee_002e9a20(value, gen_str_0048e364);
  if (entry != 0)
  {
    word = value2 < 1;
    if (0x4000 < value2)
    {
      value2 = 0x4000;
    }
    word2 = (u16) value2;
    if (word)
    {
      word2 = 1;
    }
    entry->f_60a4 = word2;
  }
  return;
}
