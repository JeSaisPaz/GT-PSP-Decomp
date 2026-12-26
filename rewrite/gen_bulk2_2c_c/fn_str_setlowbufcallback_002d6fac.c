/* GT PSP EBOOT 0x002d6fac - leaf helper */
#include "gen_bulk2_2c_c.h"

void fn_str_setlowbufcallback_002d6fac(u32 value, u32 value2, u32 value3, s32 value4, u32 value5)
{
  GenObj_2c_c_002d6fac_tmp *entry;
  s32 state;
  entry = gen_callee_002d5e74(value, gen_str_0048cd1c);
  if (entry != 0)
  {
    state = entry->f_2c;
    if (value4 < state)
    {
      state = value4;
    }
    if (state < 0)
    {
      state = 0;
    }
    gen_callee_002e7808();
    entry->f_48 = value2;
    entry->f_50 = value3;
    entry->f_4c = value5;
    entry->f_54 = state;
    gen_callee_002e782c();
    gen_callee_002d703c(entry);
  }
  return;
}
