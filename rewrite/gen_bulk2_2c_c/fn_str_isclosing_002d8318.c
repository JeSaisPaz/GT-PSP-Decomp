/* GT PSP EBOOT 0x002d8318 - leaf helper */
#include "gen_bulk2_2c_c.h"

s32 fn_str_isclosing_002d8318(u32 value)
{
  GenObj_2c_c_002d8318_tmp *entry;
  s32 word;
  entry = gen_callee_002d7278(value, gen_str_0048ceb8);
  word = 0;
  if (entry != 0)
  {
    word = (s32) entry->f_10;
  }
  return word;
}
