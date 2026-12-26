/* GT PSP EBOOT 0x002ec978 - leaf helper */
#include "gen_bulk2_2c_f.h"

s32 fn_str_getfreesize_002ec978(u32 value)
{
  GenObj_2c_f_002ec978_tmp *entry;
  s32 word;
  entry = gen_callee_002ebd90(value, gen_str_0048e6ac);
  word = -1;
  if (entry != 0)
  {
    word = entry->f_20 - entry->f_24;
  }
  return word;
}
