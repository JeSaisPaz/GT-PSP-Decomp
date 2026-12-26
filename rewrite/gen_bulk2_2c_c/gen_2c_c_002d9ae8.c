/* GT PSP EBOOT 0x002d9ae8 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 gen_2c_c_002d9ae8(void *object1)
{
  GenObj_2c_c_002d9ae8_tmp *entry;
  u32 word;
  entry = gen_callee_002d7314(object1);
  word = 0xffffffff;
  if (entry != 0)
  {
    word = entry->f_c & 0x7fffffff;
  }
  return word;
}
