/* GT PSP EBOOT 0x002dcc68 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 fn_str_setmarkercallback_002dcc68(u32 value, u32 value2)
{
  GenObj_2c_d_002dcc68_tmp *entry;
  u32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d228);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_d0;
    entry->f_d0 = value2;
  }
  return word;
}
