/* GT PSP EBOOT 0x002dd86c - leaf helper */
#include "gen_bulk2_2c_d.h"

s32 fn_str_getfadelevel_002dd86c(u32 value)
{
  GenObj_2c_d_002dd86c_tmp *entry;
  s32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d2fc);
  word = 0;
  if (entry != 0)
  {
    word = ((s32) entry->f_2a) >> 5;
  }
  return word;
}
