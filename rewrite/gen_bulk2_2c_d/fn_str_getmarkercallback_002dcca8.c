/* GT PSP EBOOT 0x002dcca8 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 fn_str_getmarkercallback_002dcca8(u32 value)
{
  GenObj_2c_d_002dcca8_tmp *entry;
  u32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d23c);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_d0;
  }
  return word;
}
