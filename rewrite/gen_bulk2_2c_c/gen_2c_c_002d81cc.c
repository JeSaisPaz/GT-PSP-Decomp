/* GT PSP EBOOT 0x002d81cc - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 gen_2c_c_002d81cc(u32 value)
{
  GenObj_2c_c_002d81cc_tmp *entry;
  u32 word;
  gen_callee_002e7808();
  entry = gen_callee3_002d7278(value, 0);
  word = 0;
  if ((entry != 0) && (entry->f_10 == '\0'))
  {
    word = 1;
    entry->f_198 = entry->f_198 + 1;
  }
  gen_callee_002e782c();
  return word;
}
