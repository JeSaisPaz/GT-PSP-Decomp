/* GT PSP EBOOT 0x002d7b4c - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 gen_2c_c_002d7b4c(u32 value, u32 *object2)
{
  GenObj_2c_c_002d7b4c_tmp *entry;
  u32 word;
  entry = gen_callee_002d7278(value, gen_str_0048ce00);
  word = 0;
  if (entry != 0)
  {
    if (object2 == 0)
    {
      word = entry->f_94;
    }
    else
    {
      *object2 = (u32) (entry->f_8c == 2);
      word = entry->f_94;
    }
  }
  return word;
}
