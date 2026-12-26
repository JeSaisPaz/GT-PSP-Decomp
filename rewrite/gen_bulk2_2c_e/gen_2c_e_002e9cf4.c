/* GT PSP EBOOT 0x002e9cf4 - leaf helper */
#include "gen_bulk2_2c_e.h"

u64 gen_2c_e_002e9cf4(u32 value)
{
  GenObj_2c_e_002e9cf4_tmp *entry;
  u32 word;
  u32 word2;
  entry = gen_callee3_002e9a20(value, 0);
  word = 0;
  word2 = 0;
  if (entry != 0)
  {
    word = entry->f_60a8;
    word2 = entry->f_60ac;
  }
  return (((u64) word2) << 32) | ((u32) word);
}
