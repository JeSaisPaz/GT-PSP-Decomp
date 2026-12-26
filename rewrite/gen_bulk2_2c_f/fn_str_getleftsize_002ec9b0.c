/* GT PSP EBOOT 0x002ec9b0 - leaf helper */
#include "gen_bulk2_2c_f.h"

u32 fn_str_getleftsize_002ec9b0(u32 value)
{
  GenObj_2c_f_002ec9b0_tmp *entry;
  u32 word;
  entry = gen_callee_002ebd90(value, gen_str_0048e6b8);
  word = 0xffffffff;
  if (entry != 0)
  {
    word = entry->f_24;
  }
  return word;
}
