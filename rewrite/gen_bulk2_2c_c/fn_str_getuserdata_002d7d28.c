/* GT PSP EBOOT 0x002d7d28 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_str_getuserdata_002d7d28(u32 value)
{
  GenObj_2c_c_002d7d28_tmp *entry;
  u32 word;
  entry = gen_callee_002d7278(value, gen_str_0048ce4c);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_1a4;
  }
  return word;
}
