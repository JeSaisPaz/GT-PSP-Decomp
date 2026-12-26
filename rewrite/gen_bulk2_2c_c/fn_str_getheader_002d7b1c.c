/* GT PSP EBOOT 0x002d7b1c - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_str_getheader_002d7b1c(u32 value)
{
  GenObj_2c_c_002d7b1c_tmp *entry;
  u32 word;
  entry = gen_callee_002d7278(value, gen_str_0048cdf4);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_14;
  }
  return word;
}
