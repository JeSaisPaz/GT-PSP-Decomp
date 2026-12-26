/* GT PSP EBOOT 0x002d8d54 - leaf helper */
#include "gen_bulk2_2c_c.h"

s32 fn_str_getcategory_002d8d54(u32 value)
{
  GenObj_2c_c_002d8d54_tmp *entry;
  s32 word;
  entry = gen_callee_002d7278(value, gen_str_0048cf9c);
  word = -1;
  if (entry != 0)
  {
    word = (s32) entry->f_12;
  }
  return word;
}
