/* GT PSP EBOOT 0x00344848 - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_00344848(GenObj_33_b_arg0_eb104c *value, s8 *object2)
{
  GenObj_33_b_00344848_tmp *entry;
  u32 word;
  if ((object2 == 0) || ((*object2) == '\0'))
  {
    word = 0;
  }
  else
  {
    entry = gen_callee2_00373c14(object2, value->f_8, value->f_4, 8, gen_code_00344840);
    if (entry == 0)
    {
      word = 0;
    }
    else
    {
      word = entry->f_4;
    }
  }
  return word;
}
