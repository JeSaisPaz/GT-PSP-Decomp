/* GT PSP EBOOT 0x002dbc64 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002dbc64(u32 value)
{
  GenObj_2c_c_002dbc64_tmp *entry;
  entry = gen_callee_002d9cd4(value, gen_str_0048d13c);
  if (entry != 0)
  {
    if ((entry->f_8b & 8) == 0)
    {
      gen_callee_002e7808();
      entry->f_8a = entry->f_8a | 8;
      entry->f_8b = entry->f_8b | 8;
      gen_callee_002e782c();
    }
    gen_callee_002e7808();
    entry->f_c = entry->f_c | 8;
    gen_callee_002e782c();
  }
  return;
}
