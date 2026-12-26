/* GT PSP EBOOT 0x002e9c78 - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 gen_2c_e_002e9c78(u32 value)
{
  GenObj_2c_e_002e9c78_tmp *entry;
  u32 word;
  entry = gen_callee3_002e9a20(value, 0);
  word = 0;
  if ((entry != 0) && ((word = 0, entry->f_38 != '\0')))
  {
    if (((u8) entry->f_3a) != '\0')
    {
      return 0;
    }
    word = 1;
    if (entry->f_39 != '\0')
    {
      word = 3;
    }
    if (entry->f_3b != '\0')
    {
      word = word | 4;
    }
    if ((entry->f_3c != '\0') && (entry->f_39 == '\0'))
    {
      word = word | 0x10;
    }
    if (entry->f_3d != '\0')
    {
      word = word | 0x20;
    }
  }
  return word;
}
