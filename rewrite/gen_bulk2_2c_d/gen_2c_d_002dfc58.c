/* GT PSP EBOOT 0x002dfc58 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 gen_2c_d_002dfc58(u32 value)
{
  GenObj_2c_d_002dfc58_tmp *entry;
  u32 word;
  entry = gen_callee_002dec98(value, 0);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_c;
  }
  return word;
}
