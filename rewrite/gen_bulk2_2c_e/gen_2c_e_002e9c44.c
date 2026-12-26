/* GT PSP EBOOT 0x002e9c44 - leaf helper */
#include "gen_bulk2_2c_e.h"

void *gen_2c_e_002e9c44(u32 value, u8 value2)
{
  GenObj_2c_e_002e9c44_tmp *entry;
  entry = gen_callee_002e9a20(value, gen_str_0048e370);
  if (entry != 0)
  {
    entry->f_3b = value2;
  }
  return entry;
}
