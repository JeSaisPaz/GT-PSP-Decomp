/* GT PSP EBOOT 0x002d6f7c - leaf helper */
#include "gen_bulk2_2c_c.h"

s32 fn_str_iswrotedata_002d6f7c(u32 value)
{
  GenObj_2c_c_002d6f7c_tmp *entry;
  s32 word;
  entry = gen_callee_002d5e74(value, gen_str_0048cd10);
  word = 0;
  if (entry != 0)
  {
    word = (s32) entry->f_15;
  }
  return word;
}
