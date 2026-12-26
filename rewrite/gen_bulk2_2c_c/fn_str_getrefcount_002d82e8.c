/* GT PSP EBOOT 0x002d82e8 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_str_getrefcount_002d82e8(u32 value)
{
  GenObj_2c_c_002d82e8_tmp *entry;
  u32 word;
  entry = gen_callee_002d7278(value, gen_str_0048ceac);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_198;
  }
  return word;
}
