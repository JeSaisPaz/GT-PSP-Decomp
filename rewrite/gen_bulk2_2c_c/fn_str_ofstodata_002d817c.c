/* GT PSP EBOOT 0x002d817c - leaf helper */
#include "gen_bulk2_2c_c.h"

s32 fn_str_ofstodata_002d817c(u32 value, s32 value2)
{
  GenObj_2c_c_002d817c_tmp *entry;
  s32 word;
  entry = gen_callee_002d7278(value, gen_str_0048ce98);
  if ((entry == 0) || ((word = entry->f_14 + value2, (entry->f_14 == 0) || (value2 == 0))))
  {
    word = 0;
  }
  return word;
}
