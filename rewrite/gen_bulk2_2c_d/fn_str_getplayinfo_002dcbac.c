/* GT PSP EBOOT 0x002dcbac - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 fn_str_getplayinfo_002dcbac(u32 value, s32 *object2, s32 *object3, u32 *object4, u32 *object5, u32 *object6)
{
  GenObj_2c_d_002dcbac_tmp *entry;
  u32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d21c);
  word = 0;
  if (entry != 0)
  {
    if (object2 != 0)
    {
      *object2 = (s32) entry->f_10;
    }
    if (object3 != 0)
    {
      *object3 = (s32) entry->f_12;
    }
    if (object4 != 0)
    {
      *object4 = entry->f_14;
    }
    if (object5 != 0)
    {
      *object5 = entry->f_18;
    }
    word = 1;
    if (object6 != 0)
    {
      *object6 = (u32) entry->f_11;
      word = 1;
    }
  }
  return word;
}
