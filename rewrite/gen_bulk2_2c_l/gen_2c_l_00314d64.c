/* GT PSP EBOOT 0x00314d64 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00314d64(GenObj_2c_l_arg0_2013ff *object)
{
  GenObj_2c_l_00314d64_tmp *entry;
  s32 offset;
  object->f_4 = 0;
  offset = 0;
  entry = GT_LOAD_P(GenObj_2c_l_00314d64_tmp, object->f_0);
  while (1)
  {
    offset = offset + entry->f_14;
    object->f_4 = offset;
    if (GT_LOAD_P(GenObj_2c_l_00314d64_tmp, entry->f_30) == 0)
      break;
    entry = GT_LOAD_P(GenObj_2c_l_00314d64_tmp, entry->f_30);
  }

  if (offset == 0)
  {
    GT_STORE_P(object->f_8 , 0);
    return;
  }
  GT_STORE_P(object->f_8 , entry);
  offset = entry->f_c;
  object->f_10 = 0;
  object->f_c = offset;
  entry = GT_LOAD_P(GenObj_2c_l_00314d64_tmp, entry->f_10);
  object->f_14 = 0;
  GT_STORE_P(object->f_18 , entry);
  return;
}
