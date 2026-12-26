/* GT PSP EBOOT 0x002dcb7c - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 gen_2c_d_002dcb7c(u32 value)
{
  GenObj_2c_d_002dcb7c_tmp *entry;
  u32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d214);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_94;
  }
  return word;
}
