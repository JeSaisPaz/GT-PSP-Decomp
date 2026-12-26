/* GT PSP EBOOT 0x002d8230 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002d8230(u32 value)
{
  GenObj_2c_c_002d8230_tmp *entry;
  gen_callee_002e7808();
  entry = gen_callee3_002d7278(value, 0);
  if (entry != 0)
  {
    entry->f_198 = entry->f_198 + (-1);
  }
  gen_callee_002e782c();
  return;
}
