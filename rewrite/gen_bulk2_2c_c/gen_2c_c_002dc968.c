/* GT PSP EBOOT 0x002dc968 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 gen_2c_c_002dc968(u32 value)
{
  GenObj_2c_c_002dc968_tmp *entry;
  u32 word;
  entry = gen_callee3_002d9cd4(value, 0);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_c;
  }
  return word;
}
