/* GT PSP EBOOT 0x002ddd20 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 fn_str_getsyncsignalcount_002ddd20(u32 value)
{
  GenObj_2c_d_002ddd20_tmp *entry;
  u32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d3cc);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_ec;
  }
  return word;
}
