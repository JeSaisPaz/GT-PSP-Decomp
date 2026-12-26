/* GT PSP EBOOT 0x002e4658 - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 gen_2c_e_002e4658(u32 value)
{
  GenObj_2c_e_002e4658_tmp *entry;
  u32 word;
  entry = gen_callee_002e255c(value, 0);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_c;
  }
  return word;
}
