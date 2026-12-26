/* GT PSP EBOOT 0x002d89d0 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_str_getwavecount_002d89d0(u32 value)
{
  GenObj_2c_c_002d89d0_tmp *entry;
  u32 word;
  entry = gen_callee_002d7278(value, gen_str_0048cf34);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_30;
  }
  return word;
}
