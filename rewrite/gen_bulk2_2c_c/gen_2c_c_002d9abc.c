/* GT PSP EBOOT 0x002d9abc - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 gen_2c_c_002d9abc(void *object1)
{
  GenObj_2c_c_002d9abc_tmp *entry;
  u32 word;
  entry = gen_callee_002d7314(object1);
  word = 0xffffffff;
  if (entry != 0)
  {
    word = entry->f_8;
  }
  return word;
}
